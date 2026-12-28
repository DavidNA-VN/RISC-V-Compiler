/* V3. Machine IR for the compiler's own RV32IM body instructions.
   Frame setup, teardown and the I/O runtime stay outside the IR. */
#include "optimizer.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int optimize = 1;
typedef uint64_t Set;
#define BIT(r) (UINT64_C(1) << (r))
enum { Z, FP, SP, T0, T6=T0+6, A0, A7=A0+7, S1, S11=S1+10, V=32, END=64 };
static const char *reg[] = {"zero","s0","sp","t0","t1","t2","t3","t4","t5","t6",
  "a0","a1","a2","a3","a4","a5","a6","a7",
  "s1","s2","s3","s4","s5","s6","s7","s8","s9","s10","s11"};
enum { NOP, LI, MV, NEG, ADD, SUB, MUL, DIV, ADDI, SLLI, LW, SW,
       BEQ, BNE, BGE, BLT, JMP, CALL, IO, LABEL };
static const char *op[] = {"","li","mv","neg","add","sub","mul","div","addi",
  "slli","lw","sw","beq","bne","bge","blt","j","jal","ecall","label"};
enum { TRAP=-1, READI=-2, READC=-3 };
typedef struct {
  int op,d,x,y,k; /* sw x,k(y); branches compare x,y with target k */
  int target, reachable;
  Set in;
} Ins;
typedef struct Routine {
  char name[MAX_IDENT_LEN+1];
  int id,main,fn,bytes,n,cap,leaf,link,small,used,argc,exposed;
  Ins *a;
  struct Routine *next;
} Routine;
static Routine *all;
static void invalid(void) {
  fprintf(stderr,"kplc: invalid internal RV32 instruction or out of memory\n");
  exit(1);
}
static Routine *find(int id) {
  for (Routine *p=all;p;p=p->next) if (p->id==id) return p;
  return NULL;
}
static int number(const char *s) {
  for (int i=0;i<=S11;i++) if (!strcmp(s,reg[i])) return i;
  invalid(); return 0;
}
static int labelId(const char *s) {
  if (!strcmp(s,"div_zero")) return TRAP;
  if (!strcmp(s,"read_int")) return READI;
  if (!strcmp(s,"read_char")) return READC;
  if (*s!='L') invalid();
  return atoi(s+1);
}
static Ins decode(char *line) {
  Ins i={0};
  char m[32]="",a[32]="",b[32]="",c[32]="";
  for (char *s=line;*s;s++) if (strchr(",():",*s)) *s=' ';
  int n=sscanf(line,"%31s%31s%31s%31s",m,a,b,c);
  if (n<1) return i;
  if (*m=='L') return (Ins){.op=LABEL,.k=labelId(m)};
  for (int j=LI;j<=IO;j++) if (!strcmp(m,op[j])) i.op=j;
  if (!i.op) invalid();
  if (i.op==IO) return i;
  if (i.op==CALL || i.op==JMP) i.k=labelId(i.op==CALL?b:a);
  else if (i.op>=BEQ) {
    i.x=number(a); i.y=number(b); i.k=labelId(c);
  } else if (i.op==SW || i.op==LW) {
    if (i.op==LW) i.d=number(a); else i.x=number(a);
    i.y=number(c); i.k=atoi(b);
  } else {
    i.d=number(a);
    if (i.op==LI) i.k=atoi(b);
    else {
      i.x=number(b);
      if (i.op==ADDI || i.op==SLLI) i.k=atoi(c);
      else if (n==4) i.y=number(c);
    }
  }
  return i;
}
static void append(Routine *p, Ins i) {
  if (p->n==p->cap) {
    p->cap=p->cap?2*p->cap:32;
    p->a=realloc(p->a,sizeof(Ins)*p->cap);
    if (!p->a) invalid();
  }
  i.in=0; i.reachable=0; i.target=-1;
  p->a[p->n++]=i;
}
static Set range(int a,int b) { return BIT(b+1)-BIT(a); }
static Set defs(Ins i) {
  if (i.op==CALL) return range(A0,A7) | (i.k>0 ? range(T0,T6):0);
  return i.d?BIT(i.d):0;
}
static Set uses(Ins i) {
  if (i.op==CALL) {
    Routine *q=find(i.k);
    if (i.k<0) return 0;
    int n=q && q->argc<7 ? q->argc:7;
    return range(A0,A0+n);
  }
  if (i.op==IO) return BIT(A0)|BIT(A7);
  return (BIT(i.x)|BIT(i.y)) & ~BIT(Z);
}
static int branch(Ins i) { return i.op>=BEQ && i.op<=BLT; }
static void edges(Routine *p) {
  for (int j=0;j<p->n;j++) {
    Ins *i=&p->a[j];
    i->target=-1;
    if ((branch(*i)||i->op==JMP) && i->k>0) {
      int k=0;
      while (k<p->n && !(p->a[k].op==LABEL && p->a[k].k==i->k)) k++;
      if (k==p->n) invalid();
      i->target=k;
    }
  }
}
static Set liveOut(Routine *p,int j) {
  Ins i=p->a[j];
  Set out=i.target<0?0:p->a[i.target].in;
  if (i.op!=JMP) out |= j+1<p->n?p->a[j+1].in:(p->fn?BIT(A0):0);
  return out;
}
static void liveness(Routine *p) {
  int changed;
  for (int j=0;j<p->n;j++) p->a[j].in=0;
  do {
    changed=0;
    for (int j=p->n-1;j>=0;j--) {
      Ins *i=&p->a[j];
      Set in=uses(*i)|(liveOut(p,j)&~defs(*i));
      if (i->in!=in) { i->in=in; changed=1; }
    }
  } while (changed);
}
/* Convert private frame words to virtual registers. Include back edges
   in intervals and reserve every physical register used across an interval. */
static void allocate(Routine *p,Scope *scope,int peak) {
  int off[END]={0},n=V;
  if (p->fn && !scope->owner->exposed) off[n++]=-16;
  for (ObjectNode *node=scope->objList;node;node=node->next) {
    Object *o=node->object;
    if (o->exposed) { p->exposed=1; continue; }
    if (n==END) continue;
    if (o->kind==OBJ_VARIABLE && o->varAttrs->type->typeClass!=TP_ARRAY)
      off[n++]=o->varAttrs->localOffset;
    if (o->kind==OBJ_PARAMETER) off[n++]=o->paramAttrs->localOffset;
  }
  for (int i=1;i<=peak && n<END;i++) off[n++]=-scope->frameSize-4*i;
  /* Recognize V2's li/add expansion of a large displacement. Leave
     the address calculation in place until we know allocation succeeded. */
  for (int j=0;j<p->n;j++) {
    Ins *i=&p->a[j];
    if ((i->op==LW || i->op==SW) && j>=2 && i->y==T6 && !i->k &&
        i[-1].op==ADD && i[-1].d==T6 && i[-1].x==FP && i[-1].y==T6 &&
        i[-2].op==LI && i[-2].d==T6) {
      for (int r=V;r<n;r++) if (off[r]==i[-2].k) {
        *i=(Ins){.op=MV,.d=i->op==LW?i->d:r,.x=i->op==LW?r:i->x,.k=1};
        break;
      }
    }
    if ((i->op!=LW && i->op!=SW)||i->y!=FP) continue;
    for (int r=V;r<n;r++) if (off[r]==i->k) {
      *i=(Ins){.op=MV,.d=i->op==LW?i->d:r,.x=i->op==LW?r:i->x};
      break;
    }
  }
  liveness(p);
  int first[END],last[END],map[END]={0};
  for (int r=V;r<n;r++) { first[r]=p->n; last[r]=-1; }
  for (int j=0;j<p->n;j++) {
    Set touched=p->a[j].in|defs(p->a[j])|liveOut(p,j);
    for (int r=V;r<n;r++) if (touched&BIT(r)) {
      if (j<first[r]) first[r]=j;
      last[r]=j;
    }
  }
  for (int j=0;j<p->n;j++) for (int r=V;r<n;r++) if (first[r]==j) {
    Set freeRegs=p->main?range(S1,S11):range(T0,T6-1);
    for (int k=j;k<=last[r];k++)
      freeRegs &= ~(p->a[k].in|defs(p->a[k])|liveOut(p,k));
    for (int v=V;v<n;v++) if (map[v] && last[v]>=j) freeRegs &= ~BIT(map[v]);
    for (int t=T0;t<=S11;t++) if (freeRegs&BIT(t)) { map[r]=t; break; }
  }
  for (int j=0;j<p->n;j++) {
    Ins *i=&p->a[j];
    if (i->d>=V) {
      int r=i->d;
      if (map[r]) i->d=map[r];
      else *i=(Ins){.op=SW,.x=i->x,.y=i->k?T6:FP,.k=i->k?0:off[r]};
    } else if (i->x>=V) {
      int r=i->x;
      if (map[r]) i->x=map[r];
      else *i=(Ins){.op=LW,.d=i->d,.y=i->k?T6:FP,.k=i->k?0:off[r]};
    }
  }
}
/* Forward must analysis. At a join keep only identical incoming constants.
   Copy facts are deliberately confined to straight-line regions. */
typedef struct { Set known; int32_t val[V]; } Facts;
static int meet(Facts *dst,Facts src,Ins *i) {
  if (!i->reachable) { i->reachable=1; *dst=src; return 1; }
  Set keep=dst->known & src.known;
  for (int r=1;r<V;r++) if ((keep&BIT(r)) && dst->val[r]!=src.val[r])
    keep &= ~BIT(r);
  if (keep==dst->known) return 0;
  dst->known=keep;
  return 1;
}
static Ins fold(Ins i,const Facts *f) {
  int x=f->val[i.x],y=f->val[i.y],k=i.k;
  uint32_t a=x,b=y;
  int left=!!(f->known&BIT(i.x)),right=!!(f->known&BIT(i.y));
  if (branch(i) && ((left&&right)||i.x==i.y)) {
    int take=i.op==BEQ?x==y:i.op==BNE?x!=y:i.op==BLT?x<y:x>=y;
    return (Ins){.op=take?JMP:NOP,.k=k,.target=take?i.target:-1};
  }
  if (i.op<MV || i.op>SLLI) return i;
  if (left && right) {
    switch(i.op) {
    case MV: k=x; break;
    case NEG: k=(int32_t)(0u-a); break;
    case ADD: k=(int32_t)(a+b); break;
    case SUB: k=(int32_t)(a-b); break;
    case MUL: k=(int32_t)(a*b); break;
    case DIV: if (!y) return i; k=(int32_t)((int64_t)x/y); break;
    case ADDI: k=(int32_t)(a+(uint32_t)k); break;
    case SLLI: k=(int32_t)(a<<k); break;
    }
    return (Ins){.op=LI,.d=i.d,.k=k};
  }
  if ((i.op==ADD || i.op==MUL) && left) {
    int t=i.x; i.x=i.y; i.y=t;
    y=x; right=1;
  }
  if (right && (i.op==ADD || i.op==SUB)) {
    int z=i.op==ADD?y:(int32_t)(0u-(uint32_t)y);
    if (z>=-2048 && z<=2047)
      return (Ins){.op=z?ADDI:MV,.d=i.d,.x=i.x,.k=z};
  }
  if (right && i.op==MUL && y==0) return (Ins){.op=LI,.d=i.d};
  if (right && (i.op==DIV || i.op==MUL) && y==1)
    return (Ins){.op=MV,.d=i.d,.x=i.x};
  if (right && i.op==MUL && y>1 && !(y&(y-1))) {
    int shift=0;
    while (y>1) { y>>=1; shift++; }
    return (Ins){.op=SLLI,.d=i.d,.x=i.x,.k=shift};
  }
  return i;
}
static void propagate(Routine *p) {
  if (!p->n) return;
  Facts *f=calloc(p->n,sizeof *f);
  if (!f) invalid();
  for (int j=0;j<p->n;j++) p->a[j].reachable=0;
  p->a[0].reachable=1; f[0].known=BIT(Z);
  int changed;
  do {
    changed=0;
    for (int j=0;j<p->n;j++) if (p->a[j].reachable) {
      Facts out=f[j];
      Ins i=fold(p->a[j],&out);
      out.known &= ~defs(i);
      if (i.op==LI) { out.known|=BIT(i.d); out.val[i.d]=i.k; }
      if (i.target>=0) changed |= meet(&f[i.target],out,&p->a[i.target]);
      if (i.op!=JMP && j+1<p->n) changed |= meet(&f[j+1],out,&p->a[j+1]);
    }
  } while (changed);
  int copy[V]={0};
  for (int j=0;j<p->n;j++) {
    Ins *i=&p->a[j];
    if (!i->reachable) { *i=(Ins){0}; continue; }
    *i=fold(*i,&f[j]);
    if (i->op==LABEL) memset(copy,0,sizeof copy);
    if (copy[i->x]) i->x=copy[i->x];
    if (copy[i->y]) i->y=copy[i->y];
    if (i->op==MV && i->x==i->d) *i=(Ins){0};
    Set kill=defs(*i);
    for (int r=1;r<V;r++) if (kill&(BIT(r)|BIT(copy[r]))) copy[r]=0;
    if (i->op==MV) copy[i->d]=i->x;
  }
  free(f);
}
/* Local common subexpressions. Never reuse memory reads, and forget
   expressions when their source registers are overwritten. */
static void common(Routine *p) {
  Ins saved[V]={{0}};
  for (int j=0;j<p->n;j++) {
    Ins *i=&p->a[j];
    if (i->op==LABEL || i->op==CALL) memset(saved,0,sizeof saved);
    Ins value=*i;
    if (i->op>=NEG && i->op<=SLLI) {
      for (int r=1;r<V;r++) {
        Ins a=saved[r];
        if (a.op==i->op && a.x==i->x && a.y==i->y && a.k==i->k) {
          *i=(Ins){.op=MV,.d=i->d,.x=r};
          break;
        }
      }
    } else if (i->op==MV) value=saved[i->x];
    else value=(Ins){0};
    if (i->d) {
      for (int r=1;r<V;r++)
        if (uses(saved[r])&BIT(i->d)) saved[r]=(Ins){0};
      if (uses(value)&BIT(i->d)) value=(Ins){0};
      saved[i->d]=value;
    }
  }
}
static void simplify(Routine *p) {
  edges(p);
  propagate(p);
  common(p);
  int change;
  do {
    change=0;
    edges(p);
    liveness(p);
    for (int j=0;j<p->n;j++) {
      Ins *i=&p->a[j];
      /* Let a producer write the final destination directly. */
      if (i->op==MV && j && i->x && i[-1].d==i->x &&
          !(liveOut(p,j)&BIT(i->x))) {
        i[-1].d=i->d;
        *i=(Ins){0}; change=1;
      }
      if (i->d && !(liveOut(p,j)&BIT(i->d))) {
        *i=(Ins){0}; change=1;
      }
      if (i->op==JMP && i->target>j) {
        int k=j+1;
        while (k<i->target && (!p->a[k].op || p->a[k].op==LABEL)) k++;
        if (k==i->target) { *i=(Ins){0}; change=1; }
      }
    }
  } while (change);
  int n=0;
  for (int j=0;j<p->n;j++) {
    if (p->a[j].op==LABEL) {
      int k=0;
      while (k<p->n && p->a[k].target!=j) k++;
      if (k==p->n) continue;
    }
    if (p->a[j].op) p->a[n++]=p->a[j];
  }
  p->n=n;
}
void optimizeBody(Scope *s,int peak,int bytes,char *text) {
  Routine *p=calloc(1,sizeof *p);
  if (!p) invalid();
  Object *o=s->owner;
  strcpy(p->name,o->name); p->id=s->label;
  p->main=o->kind==OBJ_PROGRAM;
  p->fn=o->kind==OBJ_FUNCTION;
  p->argc=p->main?0:p->fn?o->funcAttrs->paramCount:o->procAttrs->paramCount;
  p->next=all; all=p;
  /* Previously compiled straight-line leaves have no branches, frame
     dependencies or nested calls. V2 already protects live caller temps. */
  for (char *line=strtok(text,"\n");line;line=strtok(NULL,"\n")) {
    Ins i=decode(line);
    Routine *q=i.op==CALL?find(i.k):NULL;
    if (q && q->small) {
      for (int j=0;j<q->n;j++) append(p,q->a[j]);
    } else append(p,i);
  }
  edges(p);
  allocate(p,s,peak);
  simplify(p);
  simplify(p);
  p->leaf=1;
  p->small=p->n<=12 && p->argc<=7 && !p->main;
  int frame=p->exposed || o->exposed;
  for (int j=0;j<p->n;j++) {
    Ins i=p->a[j];
    if (i.op==CALL) {
      p->leaf=0;
      if (i.k>0) { frame=1; p->link=1; }
    }
    if (uses(i)&(BIT(FP)|BIT(SP))) frame=1;
    if (i.op==LW && i.y==FP && i.k==-12) p->link=1;
    if (i.op>=BEQ) p->small=0;
  }
  p->bytes=frame||(!p->main && !p->leaf)?bytes:0;
  if (frame || p->bytes) p->small=0;
}
static void printIns(FILE *out, Ins i) {
  const char *m=op[i.op],*d=reg[i.d],*x=reg[i.x],*y=reg[i.y];
  char target[32];
  if (i.k>0) snprintf(target,sizeof target,"L%d",i.k);
  else strcpy(target,i.k==READI?"read_int":i.k==READC?"read_char":"div_zero");
  switch(i.op) {
  case LABEL: fprintf(out,"%s:\n",target); break;
  case LI: fprintf(out,"  li %s, %d\n",d,i.k); break;
  case MV: case NEG: fprintf(out,"  %s %s, %s\n",m,d,x); break;
  case ADDI: case SLLI: fprintf(out,"  %s %s, %s, %d\n",m,d,x,i.k); break;
  case LW: case SW: fprintf(out,"  %s %s, %d(%s)\n",m,i.op==LW?d:x,i.k,y); break;
  case JMP: fprintf(out,"  j %s\n",target); break;
  case CALL: fprintf(out,"  jal ra, %s\n",target); break;
  case IO: fprintf(out,"  ecall\n"); break;
  default:
    if (branch(i)) fprintf(out,"  %s %s, %s, %s\n",m,x,y,target);
    else fprintf(out,"  %s %s, %s, %s\n",m,d,x,y);
  }
}
static void mark(Routine *p) {
  if (!p) invalid();
  if (p->used) return;
  p->used=1;
  for (int j=0;j<p->n;j++) {
    Ins i=p->a[j];
    if (i.op==CALL && i.k>0) mark(find(i.k));
  }
}
void writeProgram(FILE *out,int *divzero,int *read,int *integer) {
  *divzero=*read=*integer=0;
  mark(all); /* main is emitted last by the parser and first here */
  for (Routine *p=all;p;p=p->next) if (p->used) {
    fprintf(out,"\n# %s, frame %d bytes\n",p->name,p->bytes);
    if (p->main) {
      fprintf(out,"main:\n  andi sp, sp, -16\n");
      if (p->bytes || !p->leaf) fprintf(out,"  mv s0, sp\n");
    } else {
      fprintf(out,"L%d:\n",p->id);
      if (p->bytes) fprintf(out,"  mv t0, s0\n  mv s0, sp\n");
    }
    if (p->bytes) {
      if (p->bytes<=2048) fprintf(out,"  addi sp, sp, -%d\n",p->bytes);
      else fprintf(out,"  li t6, -%d\n  add sp, sp, t6\n",p->bytes);
      if (!p->main) {
        if (!p->leaf) fprintf(out,"  sw ra, -4(s0)\n");
        fprintf(out,"  sw t0, -8(s0)\n");
        if (p->link) fprintf(out,"  sw a0, -12(s0)\n");
      }
    }
    for (int j=0;j<p->n;j++) {
      Ins i=p->a[j];
      if ((branch(i)||i.op==JMP) && i.k==TRAP) *divzero=1;
      if (i.op==CALL && i.k==READI) *integer=*read=1;
      if (i.op==CALL && i.k==READC) *read=1;
      printIns(out,i);
    }
    if (p->main) fprintf(out,"  li a7, 10\n  ecall\n");
    else {
      if (p->bytes) {
        if (!p->leaf) fprintf(out,"  lw ra, -4(s0)\n");
        fprintf(out,"  mv sp, s0\n  lw s0, -8(s0)\n");
      }
      fprintf(out,"  ret\n");
    }
  }
  while (all) {
    Routine *p=all;
    all=p->next; free(p->a); free(p);
  }
}
