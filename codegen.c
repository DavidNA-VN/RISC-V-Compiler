#define _POSIX_C_SOURCE 200809L
#include "codegen.h"
#include "optimizer.h"
#include "reader.h"
#include <limits.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

extern SymTab *symtab;
extern Type *intType, *charType;
extern Object *readiFunction, *readcFunction, *writeiProcedure,
    *writecProcedure, *writelnProcedure;
enum { SAVED_RA = -4, SAVED_FP = -8, LINK = -12, RESULT = -16, NREG = 6 };
static const char *names[] = {"t0", "t1", "t2", "t3", "t4", "t5"};
static Value *owner[NREG];
static int firstBody = 1, nextId, peak, needDiv, needRead, needInt;
static unsigned char *busy;
static FILE *unit, *body, *out;
static char *assembly, *lines;
static size_t length, nlines;

static void fail(const char *msg) {
  fprintf(stderr, "kplc: %s\n", msg);
  exit(1);
}
static void emit(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vfprintf(out, fmt, ap);
  va_end(ap);
  fputc('\n', out);
}
int newLabel(void) { return ++nextId; }
void label(int id) { emit("L%d:", id); }
void jump(int id) { emit("  j L%d", id); }
static int fits(int n) { return n >= -2048 && n <= 2047; }
/* t6 is reserved for a displacement that does not fit a signed 12-bit field. */
static void plus(const char *d, const char *b, int n) {
  if (fits(n))
    emit("  addi %s, %s, %d", d, b, n);
  else {
    emit("  li t6, %d", n);
    emit("  add %s, %s, t6", d, b);
  }
}
static void mem(const char *op, const char *r, const char *b, int n) {
  if (!fits(n)) {
    plus("t6", b, n);
    b = "t6";
    n = 0;
  }
  emit("  %s %s, %d(%s)", op, r, n, b);
}
static int slot(void) {
  int i = 0;
  while (i < peak && busy[i])
    i++;
  if (i == peak) {
    busy = realloc(busy, ++peak);
    if (!busy)
      fail("spill storage");
  }
  busy[i] = 1;
  return -symtab->currentScope->frameSize - 4 * (i + 1);
}
static void unSlot(int off) {
  busy[(-off - symtab->currentScope->frameSize) / 4 - 1] = 0;
}
static void spill(Value *v) {
  v->slot = slot();
  mem("sw", names[v->reg], "s0", v->slot);
  owner[v->reg] = NULL;
  v->reg = -1;
}
static int constant(Value *v) { return v->reg < 0 && !v->slot; }
Value *literal(Type *type, int n) {
  Value *v = malloc(sizeof *v);
  if (!v)
    fail("value storage");
  *v = (Value){type, -1, 0, n};
  return v;
}
static const char *allocReg(Value *v, Value *avoid) {
  int i = 0;
  while (i < NREG && owner[i])
    i++;
  if (i == NREG) {
    i = owner[0] == avoid ? 1 : 0;
    spill(owner[i]);
  }
  owner[i] = v;
  v->reg = i;
  return names[i];
}
static const char *reg(Value *v, Value *avoid) {
  if (v->reg >= 0)
    return names[v->reg];
  const char *r = allocReg(v, avoid);
  if (v->slot) {
    mem("lw", r, "s0", v->slot);
    unSlot(v->slot);
    v->slot = 0;
  } else
    emit("  li %s, %d", r, v->imm);
  return r;
}
static void drop(Value *v) {
  if (!v)
    return;
  if (v->reg >= 0)
    owner[v->reg] = NULL;
  if (v->slot)
    unSlot(v->slot);
  free(v);
}
Value *negative(Value *v) {
  if (constant(v))
    v->imm = (int32_t)(0u - (uint32_t)v->imm);
  else {
    const char *r = reg(v, NULL);
    emit("  neg %s, %s", r, r);
  }
  return v;
}
Value *binary(TokenType op, Value *x, Value *y) {
  if (constant(x) && constant(y) && !(op == SB_SLASH && !y->imm)) {
    uint32_t a = x->imm, b = y->imm;
    x->imm = (int32_t)(op == SB_PLUS    ? a + b
                       : op == SB_MINUS ? a - b
                       : op == SB_TIMES ? a * b
                                        : (uint32_t)((int64_t)x->imm / y->imm));
    drop(y);
    return x;
  }
  if ((op == SB_PLUS || op == SB_TIMES) && constant(x)) {
    Value *t = x;
    x = y;
    y = t;
  }
  const char *r = reg(x, y);
  int k = op == SB_MINUS 
              ? (int32_t)(0u - (uint32_t)y->imm) 
              : y->imm;
  if (constant(y) && (op == SB_PLUS || op == SB_MINUS) && fits(k)) {
    if (k)
      plus(r, r, k);
  } else if (op == SB_TIMES && constant(y) && k > 0 && !(k & (k - 1))) {
    int shift = 0;
    while (k > 1) {
      shift++;
      k >>= 1;
    }
    if (shift)
      emit("  slli %s, %s, %d", r, r, shift);
  } else {
    int guard = op == SB_SLASH && !(constant(y) && y->imm);
    const char *s = reg(y, x);
    if (guard) {
      needDiv = 1;
      emit("  beq %s, zero, div_zero", s);
    }
    emit("  %s %s, %s, %s",
         op == SB_PLUS    ? "add"
         : op == SB_MINUS ? "sub"
         : op == SB_TIMES ? "mul"
                          : "div",
         r, r, s);
  }
  drop(y);
  return x;
}
static Value *ancestor(Scope *target) {
  Scope *s = symtab->currentScope;
  if (s == target)
    return NULL;
  Value *v = literal(intType, 0);
  const char *r = allocReg(v, NULL), *b = "s0";
  while (s != target) {
    if (!s)
      fail("invalid static link");
    mem("lw", r, b, LINK);
    b = r;
    s = s->outer;
  }
  return v;
}
Place location(Object *o) {
  if (o->kind == OBJ_VARIABLE) {
    VariableAttributes *a = o->varAttrs;
    if (a->scope != symtab->currentScope) o->exposed = 1;
    return (Place){a->type, ancestor(a->scope), a->localOffset};
  }
  if (o->kind == OBJ_FUNCTION && o->funcAttrs->scope != symtab->currentScope) o->exposed = 1;
  if (o->kind == OBJ_FUNCTION)
    return (Place){o->funcAttrs->returnType, ancestor(o->funcAttrs->scope),
                   RESULT};
  ParameterAttributes *a = o->paramAttrs;
  if (a->scope != symtab->currentScope) o->exposed = 1;
  Place p = {a->type, ancestor(a->scope), a->localOffset};
  if (a->kind == PARAM_REFERENCE)
    p = (Place){a->type, load(p), 0};
  return p;
}
Value *address(Place p) {
  Value *v = p.base;
  if (!v) {
    v = literal(intType, 0);
    plus(allocReg(v, NULL), "s0", p.offset);
  } else if (p.offset) {
    const char *r = reg(v, NULL);
    plus(r, r, p.offset);
  }
  return v;
}
Place indexed(Place p, Value *i) {
  p.type = p.type->elementType;
  Value *delta = binary(SB_TIMES, i, literal(intType, sizeOfType(p.type)));
  if (constant(delta)) {
    p.offset = (int32_t)((uint32_t)p.offset + delta->imm);
    drop(delta);
  } else if (p.base)
    p.base = binary(SB_PLUS, p.base, delta);
  else {
    const char *r = reg(delta, NULL);
    emit("  add %s, s0, %s", r, r);
    p.base = delta;
  }
  return p;
}
Value *load(Place p) {
  Value *v = p.base ? p.base : literal(p.type, 0);
  const char *r = p.base ? reg(v, NULL) : allocReg(v, NULL);
  mem("lw", r, p.base ? r : "s0", p.offset);
  v->type = p.type;
  return v;
}
void store(Place p, Value *v) {
  const char *s = constant(v) && !v->imm ? "zero" : reg(v, p.base);
  const char *b = p.base ? reg(p.base, v) : "s0";
  mem("sw", s, b, p.offset);
  drop(p.base);
  drop(v);
}
/* Keep a computed FOR target stable across the loop back edge and calls. */
void preservePlace(Place *p) {
  if (p->base && p->base->reg >= 0)
    spill(p->base);
}
Place reusePlace(Place p) {
  if (p.base)
    p.base = load((Place){intType, NULL, p.base->slot});
  return p;
}
void releasePlace(Place p) { drop(p.base); }
void branchFalse(TokenType op, Value *x, Value *y, int dest) {
  const char *r = constant(x) && !x->imm ? "zero" : reg(x, y);
  const char *s = constant(y) && !y->imm ? "zero" : reg(y, x);
  const char *ins = op == SB_EQ                  ? "bne"
                    : op == SB_NEQ               ? "beq"
                    : op == SB_LT || op == SB_GT ? "bge"
                                                 : "blt";
  int swap = op == SB_GT || op == SB_LE;
  emit("  %s %s, %s, L%d", ins, swap ? s : r, swap ? r : s, dest);
  drop(x);
  drop(y);
}
int frameHeader(Object *o) {
  if (o->kind == OBJ_PROGRAM)
    return 0;
  return o->kind == OBJ_FUNCTION ? 16 : 12;
}
void startBody(void) {
  body = open_memstream(&lines, &nlines);
  if (!body)
    fail("body buffer");
  out = body;
}
void endBody(void) {
  fclose(body);
  out = unit;
  Scope *s = symtab->currentScope;
  Object *o = s->owner;
  if (peak > (INT_MAX - 15 - s->frameSize) / 4)
    fail("frame is too large");
  int bytes = (s->frameSize + 4 * peak + 15) & ~15;
  for (int i = 0; i < NREG; i++)
    if (owner[i])
      fail("unreleased register");
  for (int i = 0; i < peak; i++)
    if (busy[i])
      fail("unreleased spill");
  free(busy);
  busy = NULL;
  char *middle = NULL;
  size_t size = 0;
  if (optimize) {
    out = open_memstream(&middle, &size);
    if (!out) fail("optimizer buffer");
  } else {
    if (firstBody && o->kind != OBJ_PROGRAM)
      emit("  j main");
    firstBody = 0;
    emit("\n# %s, frame %d bytes", o->name, bytes);
    if (o->kind == OBJ_PROGRAM) {
      emit("main:");
      emit("  andi sp, sp, -16");
      emit("  mv s0, sp");
      if (bytes)
        plus("sp", "sp", -bytes);
    } else {
      label(s->label);
      emit("  mv t0, s0");
      emit("  mv s0, sp");
      plus("sp", "sp", -bytes);
      mem("sw", "ra", "s0", SAVED_RA);
      mem("sw", "t0", "s0", SAVED_FP);
      mem("sw", "a0", "s0", LINK);
    }
  }
  if (o->kind != OBJ_PROGRAM) {
    if (o->kind == OBJ_FUNCTION)
      mem("sw", "zero", "s0", RESULT);
    ObjectNode *p = o->kind == OBJ_FUNCTION ? o->funcAttrs->paramList
                                            : o->procAttrs->paramList;
    for (int i = 0; p; i++, p = p->next) {
      char a[] = "a1";
      if (i < 7)
        a[1] += i;
      else
        mem("lw", "t0", "s0", 4 * (i - 7));
      mem("sw", i < 7 ? a : "t0", "s0", p->object->paramAttrs->localOffset);
    }
  }
  fwrite(lines, 1, nlines, out);
  free(lines);
  lines = NULL;
  nlines = 0;
  if (optimize) {
    if (o->kind == OBJ_FUNCTION) mem("lw", "a0", "s0", RESULT);
    fclose(out);
    out = unit;
    optimizeBody(s, peak, bytes, middle);
    free(middle);
    peak = 0;
    return;
  }
  peak = 0;
  if (o->kind == OBJ_PROGRAM)
    emit("  li a7, 10\n  ecall");
  else {
    if (o->kind == OBJ_FUNCTION)
      mem("lw", "a0", "s0", RESULT);
    mem("lw", "ra", "s0", SAVED_RA);
    emit("  mv sp, s0");
    mem("lw", "s0", "s0", SAVED_FP);
    emit("  ret");
  }
}
static void moveArg(const char *dst, Value *v) {
  if (constant(v))
    emit("  li %s, %d", dst, v->imm);
  else if (v->slot)
    mem("lw", dst, "s0", v->slot);
  else
    emit("  mv %s, %s", dst, names[v->reg]);
  drop(v);
}
Value *invoke(Object *o, Value **args, int n) {
  if (o == writeiProcedure || o == writecProcedure || o == writelnProcedure) {
    if (o == writelnProcedure)
      emit("  li a0, 10");
    else
      moveArg("a0", args[0]);
    emit("  li a7, %d\n  ecall", o == writeiProcedure ? 1 : 11);
    return NULL;
  }
  if (o == readiFunction || o == readcFunction) {
    needRead = 1;
    if (o == readiFunction)
      needInt = 1;
    /* Private helpers touch only a0-a7 and ra. */
    emit("  jal ra, %s", o == readiFunction ? "read_int" : "read_char");
  } else {
    Scope *target =
        o->kind == OBJ_FUNCTION ? o->funcAttrs->scope : o->procAttrs->scope;
    int extra = n > 7 ? ((n - 7) * 4 + 15) & ~15 : 0;
    if (extra)
      plus("sp", "sp", -extra);
    for (int i = 0; i < n; i++) {
      if (i < 7) {
        char a[] = "a1";
        a[1] += i;
        moveArg(a, args[i]);
      } else {
        mem("sw", reg(args[i], NULL), "sp", 4 * (i - 7));
        drop(args[i]);
      }
    }
    for (int i = 0; i < NREG; i++)
      if (owner[i])
        spill(owner[i]);
    Value *link = ancestor(target->outer);
    if (link)
      moveArg("a0", link);
    else
      emit("  mv a0, s0");
    emit("  jal ra, L%d", target->label);
    if (extra)
      plus("sp", "sp", extra);
  }
  if (o->kind != OBJ_FUNCTION)
    return NULL;
  Value *result = literal(o->funcAttrs->returnType, 0);
  emit("  mv %s, a0", allocReg(result, NULL));
  return result;
}
void initCodeBuffer(void) {
  unit = open_memstream(&assembly, &length);
  if (!unit)
    fail("unit buffer");
  out = unit;
  emit(".text\n.globl main");
}
static void runtime(void);
int serialize(char *path) {
  if (optimize) writeProgram(unit, &needDiv, &needRead, &needInt);
  runtime();
  if (fclose(unit))
    return IO_ERROR;
  FILE *f = fopen(path, "wb");
  if (!f)
    return IO_ERROR;
  size_t written = fwrite(assembly, 1, length, f);
  return !fclose(f) && written == length ? IO_SUCCESS : IO_ERROR;
}
void printCodeBuffer(void) { fwrite(assembly, 1, length, stdout); }
void cleanCodeBuffer(void) { free(assembly); }
static void runtime(void) {
  if (needDiv)
    emit("div_zero:\n  la a0, div_text\n  li a7, 4\n  ecall\n  li a7, 10\n  "
         "ecall\n.data\ndiv_text: .asciz \"Runtime error: Divide by "
         "zero!\\n\"\n.text");
  /* RARS CLI: read one raw byte (fd 0). Retain the delimiter after READI
     so READC sees exactly what scanf("%c") would see. */
  if (!needRead)
    return;
  emit(".data\n.align 2\nlook: .word -1\ninput_byte: .space 1\n.text");
  emit("read_char:\n"
       "  la a1, look\n"
       "  lw a0, 0(a1)\n"
       "  blt a0, zero, fresh\n"
       "  li a2, -1\n"
       "  sw a2, 0(a1)\n"
       "  ret\n"
       "fresh:\n"
       "  li a0, 0\n"
       "  la a1, input_byte\n"
       "  li a2, 1\n"
       "  li a7, 63\n"
       "  ecall\n"
       "  bge zero, a0, eof_char\n"
       "  lbu a0, 0(a1)\n"
       "  ret\n"
       "eof_char:\n"
       "  li a0, -1\n"
       "  ret");
  if (!needInt)
    return;
  emit("read_int:\n"
       "  mv a6, ra\n"
       "  li a3, 0\n"
       "  li a4, 1\n"
       "skip_space:\n"
       "  jal ra, read_char\n"
       "  li a5, 32\n"
       "  beq a0, a5, skip_space\n"
       "  addi a5, a0, -9\n"
       "  sltiu a5, a5, 5\n"
       "  bne a5, zero, skip_space\n"
       "  li a5, 43\n"
       "  beq a0, a5, after_sign\n"
       "  li a5, 45\n"
       "  bne a0, a5, digits\n"
       "  li a4, -1\n"
       "after_sign:\n"
       "  jal ra, read_char\n"
       "digits:\n"
       "  addi a1, a0, -48\n"
       "  li a5, 10\n"
       "  bgeu a1, a5, int_done\n"
       "  mul a3, a3, a5\n"
       "  add a3, a3, a1\n"
       "  jal ra, read_char\n"
       "  j digits\n"
       "int_done:\n"
       "  la a1, look\n"
       "  sw a0, 0(a1)\n"
       "  mul a0, a3, a4\n"
       "  jr a6");
}
