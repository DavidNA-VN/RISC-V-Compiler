#ifndef RV_CODEGEN_H
#define RV_CODEGEN_H
#include "symtab.h"

/* A live value has a stable identity even when displaced from its register. */
typedef struct Value {
  Type *type;
  int reg, slot, imm; /* reg >= 0, or slot != 0, or an immediate */
} Value;
typedef struct {
  Type *type;
  Value *base; /* NULL means the current s0 */
  int offset;  /* signed byte displacement */
} Place;

void initCodeBuffer(void);
void cleanCodeBuffer(void);
void printCodeBuffer(void);
int serialize(char *path);
int frameHeader(Object *owner);
int newLabel(void);
void label(int id);
void jump(int id);
void startBody(void);
void endBody(void);
Value *literal(Type *type, int n);
Value *binary(TokenType op, Value *x, Value *y);
Value *negative(Value *x);
Place location(Object *obj);
Place indexed(Place p, Value *i);
Value *address(Place p);
Value *load(Place p);
void store(Place p, Value *v);
void preservePlace(Place *p);
Place reusePlace(Place p);
void releasePlace(Place p);
void branchFalse(TokenType op, Value *x, Value *y, int dest);
Value *invoke(Object *obj, Value **args, int count);
#endif
