/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "reader.h"
#include "scanner.h"
#include "parser.h"
#include "semantics.h"
#include "error.h"
#include "debug.h"
#include "codegen.h"

Token *currentToken;
Token *lookAhead;

extern Type* intType;
extern Type* charType;
extern SymTab* symtab;

void scan(void) {
  Token* tmp = currentToken;
  currentToken = lookAhead;
  lookAhead = getValidToken();
  free(tmp);
}

void eat(TokenType tokenType) {
  if (lookAhead->tokenType == tokenType) {
    //    printToken(lookAhead);
    scan();
  } else missingToken(tokenType, lookAhead->lineNo, lookAhead->colNo);
}

void compileProgram(void) {
  Object* program;

  eat(KW_PROGRAM);
  eat(TK_IDENT);

  program = createProgramObject(currentToken->string);
  enterBlock(program->progAttrs->scope);

  eat(SB_SEMICOLON);

  compileBlock();
  eat(SB_PERIOD);


  exitBlock();
}

void compileConstDecls(void) {
  Object* constObj;
  ConstantValue* constValue;

  if (lookAhead->tokenType == KW_CONST) {
    eat(KW_CONST);
    do {
      eat(TK_IDENT);
      checkFreshIdent(currentToken->string);
      constObj = createConstantObject(currentToken->string);
      declareObject(constObj);
      
      eat(SB_EQ);
      constValue = compileConstant();
      constObj->constAttrs->value = constValue;
      
      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  }
}

void compileTypeDecls(void) {
  Object* typeObj;
  Type* actualType;

  if (lookAhead->tokenType == KW_TYPE) {
    eat(KW_TYPE);
    do {
      eat(TK_IDENT);
      
      checkFreshIdent(currentToken->string);
      typeObj = createTypeObject(currentToken->string);
      declareObject(typeObj);
      
      eat(SB_EQ);
      actualType = compileType();
      typeObj->typeAttrs->actualType = actualType;
      
      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  } 
}

void compileVarDecls(void) {
  Object* varObj;
  Type* varType;

  if (lookAhead->tokenType == KW_VAR) {
    eat(KW_VAR);
    do {
      eat(TK_IDENT);
      checkFreshIdent(currentToken->string);
      varObj = createVariableObject(currentToken->string);
      eat(SB_COLON);
      varType = compileType();
      varObj->varAttrs->type = varType;
      declareObject(varObj);      
      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  } 
}

void compileBlock(void) {


  compileConstDecls();
  compileTypeDecls();
  compileVarDecls();
  compileSubDecls();

  startBody();

  eat(KW_BEGIN);
  compileStatements();
  eat(KW_END);
  endBody();
}

void compileSubDecls(void) {
  while ((lookAhead->tokenType == KW_FUNCTION) || (lookAhead->tokenType == KW_PROCEDURE)) {
    if (lookAhead->tokenType == KW_FUNCTION)
      compileFuncDecl();
    else compileProcDecl();
  }
}

void compileFuncDecl(void) {
  Object* funcObj;
  Type* returnType;

  eat(KW_FUNCTION);
  eat(TK_IDENT);

  checkFreshIdent(currentToken->string);
  funcObj = createFunctionObject(currentToken->string);
  declareObject(funcObj);

  enterBlock(funcObj->funcAttrs->scope);
  
  compileParams();

  eat(SB_COLON);
  returnType = compileBasicType();
  funcObj->funcAttrs->returnType = returnType;

  eat(SB_SEMICOLON);

  compileBlock();

  eat(SB_SEMICOLON);

  exitBlock();
}

void compileProcDecl(void) {
  Object* procObj;

  eat(KW_PROCEDURE);
  eat(TK_IDENT);

  checkFreshIdent(currentToken->string);
  procObj = createProcedureObject(currentToken->string);
  declareObject(procObj);

  enterBlock(procObj->procAttrs->scope);

  compileParams();

  eat(SB_SEMICOLON);
  compileBlock();

  eat(SB_SEMICOLON);

  exitBlock();
}

ConstantValue* compileUnsignedConstant(void) {
  ConstantValue* constValue = NULL;
  Object* obj;

  switch (lookAhead->tokenType) {
  case TK_NUMBER:
    eat(TK_NUMBER);
    constValue = makeIntConstant(currentToken->value);
    break;
  case TK_IDENT:
    eat(TK_IDENT);

    obj = checkDeclaredConstant(currentToken->string);
    constValue = duplicateConstantValue(obj->constAttrs->value);

    break;
  case TK_CHAR:
    eat(TK_CHAR);
    constValue = makeCharConstant(currentToken->string[0]);
    break;
  default:
    error(ERR_INVALID_CONSTANT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return constValue;
}

ConstantValue* compileConstant(void) {
  ConstantValue* constValue;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    constValue = compileConstant2();
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    constValue = compileConstant2();
    constValue->intValue = (int32_t)(0u - (uint32_t)constValue->intValue);
    break;
  case TK_CHAR:
    eat(TK_CHAR);
    constValue = makeCharConstant(currentToken->string[0]);
    break;
  default:
    constValue = compileConstant2();
    break;
  }
  return constValue;
}

ConstantValue* compileConstant2(void) {
  ConstantValue* constValue = NULL;
  Object* obj;

  switch (lookAhead->tokenType) {
  case TK_NUMBER:
    eat(TK_NUMBER);
    constValue = makeIntConstant(currentToken->value);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredConstant(currentToken->string);
    if (obj->constAttrs->value->type == TP_INT)
      constValue = duplicateConstantValue(obj->constAttrs->value);
    else
      error(ERR_UNDECLARED_INT_CONSTANT,currentToken->lineNo, currentToken->colNo);
    break;
  default:
    error(ERR_INVALID_CONSTANT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return constValue;
}

Type* compileType(void) {
  Type* type = NULL;
  Type* elementType;
  int arraySize;
  Object* obj;

  switch (lookAhead->tokenType) {
  case KW_INTEGER: 
    eat(KW_INTEGER);
    type =  makeIntType();
    break;
  case KW_CHAR: 
    eat(KW_CHAR); 
    type = makeCharType();
    break;
  case KW_ARRAY:
    eat(KW_ARRAY);
    eat(SB_LSEL);
    eat(TK_NUMBER);

    arraySize = currentToken->value;

    eat(SB_RSEL);
    eat(KW_OF);
    elementType = compileType();
    type = makeArrayType(arraySize, elementType);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredType(currentToken->string);
    type = duplicateType(obj->typeAttrs->actualType);
    break;
  default:
    error(ERR_INVALID_TYPE, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return type;
}

Type* compileBasicType(void) {
  Type* type = NULL;

  switch (lookAhead->tokenType) {
  case KW_INTEGER: 
    eat(KW_INTEGER); 
    type = makeIntType();
    break;
  case KW_CHAR: 
    eat(KW_CHAR); 
    type = makeCharType();
    break;
  default:
    error(ERR_INVALID_BASICTYPE, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return type;
}

void compileParams(void) {
  if (lookAhead->tokenType == SB_LPAR) {
    eat(SB_LPAR);
    compileParam();
    while (lookAhead->tokenType == SB_SEMICOLON) {
      eat(SB_SEMICOLON);
      compileParam();
    }
    eat(SB_RPAR);
  }
}

void compileParam(void) {
  Object* param;
  Type* type;
  enum ParamKind paramKind = PARAM_VALUE;

  if (lookAhead->tokenType == KW_VAR) {
    paramKind = PARAM_REFERENCE;
    eat(KW_VAR);
  }

  eat(TK_IDENT);
  checkFreshIdent(currentToken->string);
  param = createParameterObject(currentToken->string, paramKind);
  eat(SB_COLON);
  type = compileBasicType();
  param->paramAttrs->type = type;
  declareObject(param);
}

void compileStatements(void) {
  compileStatement();
  while (lookAhead->tokenType == SB_SEMICOLON) {
    eat(SB_SEMICOLON);
    compileStatement();
  }
}

void compileStatement(void) {
  switch (lookAhead->tokenType) {
  case TK_IDENT:
    compileAssignSt();
    break;
  case KW_CALL:
    compileCallSt();
    break;
  case KW_BEGIN:
    compileGroupSt();
    break;
  case KW_IF:
    compileIfSt();
    break;
  case KW_WHILE:
    compileWhileSt();
    break;
  case KW_FOR:
    compileForSt();
    break;
    // EmptySt needs to check FOLLOW tokens
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
    break;
    // Error occurs
  default:
    error(ERR_INVALID_STATEMENT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
}

static Place compileDestination(int byReference) {
  eat(TK_IDENT);
  Object *o = checkDeclaredLValueIdent(currentToken->string);
  if (byReference) o->exposed = 1;
  Place p = location(o);
  return p.type->typeClass == TP_ARRAY ? compileIndexes(p) : p;
}

Place compileLValue(void) { return compileDestination(0); }

void compileAssignSt(void) {
  Place dst = compileLValue();
  eat(SB_ASSIGN);
  Value *src = compileExpression();
  checkTypeEquality(dst.type, src->type);
  store(dst, src);
}

void compileCallSt(void) {
  eat(KW_CALL);
  eat(TK_IDENT);
  compileArguments(checkDeclaredProcedure(currentToken->string));
}

void compileGroupSt(void) {
  eat(KW_BEGIN);
  compileStatements();
  eat(KW_END);
}

void compileIfSt(void) {
  int no = newLabel();
  eat(KW_IF);
  compileCondition(no);
  eat(KW_THEN);
  compileStatement();
  if (lookAhead->tokenType == KW_ELSE) {
    int done = newLabel();
    jump(done);
    label(no);
    eat(KW_ELSE);
    compileStatement();
    label(done);
  } else
    label(no);
}

void compileWhileSt(void) {
  int top = newLabel(), done = newLabel();
  eat(KW_WHILE);
  label(top);
  compileCondition(done);
  eat(KW_DO);
  compileStatement();
  jump(top);
  label(done);
}

void compileForSt(void) {
  int top = newLabel(), done = newLabel();
  eat(KW_FOR);
  Place p = compileLValue();
  preservePlace(&p);
  eat(SB_ASSIGN);
  Value *init = compileExpression();
  checkTypeEquality(p.type, init->type);
  store(reusePlace(p), init);
  eat(KW_TO);
  label(top);
  Value *cur = load(reusePlace(p));
  Value *bound = compileExpression();
  checkTypeEquality(p.type, bound->type);
  branchFalse(SB_LE, cur, bound, done);
  eat(KW_DO);
  compileStatement();
  Value *next = binary(SB_PLUS, load(reusePlace(p)), literal(intType, 1));
  store(reusePlace(p), next);
  jump(top);
  label(done);
  releasePlace(p);
}

static void badArgs(void) {
  error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo,
        currentToken->colNo);
}
static Value *compileArgument(Object *param) {
  ParameterAttributes *a = param->paramAttrs;
  if (a->kind == PARAM_REFERENCE) {
    Place p = compileDestination(1);
    checkTypeEquality(p.type, a->type);
    return address(p);
  }
  Value *v = compileExpression();
  checkTypeEquality(v->type, a->type);
  return v;
}

Value *compileArguments(Object *callee) {
  int fn = callee->kind == OBJ_FUNCTION;
  ObjectNode *node =
      fn ? callee->funcAttrs->paramList : callee->procAttrs->paramList;
  int count =
      fn ? callee->funcAttrs->paramCount : callee->procAttrs->paramCount;
  Value **args = calloc(count ? count : 1, sizeof *args);
  if (!args)
    exit(EXIT_FAILURE);
  int i = 0;
  switch (lookAhead->tokenType) {
  case SB_LPAR:
    eat(SB_LPAR);
    for (;;) {
      if (!node)
        badArgs();
      args[i++] = compileArgument(node->object);
      node = node->next;
      if (lookAhead->tokenType != SB_COMMA)
        break;
      eat(SB_COMMA);
    }
    if (node)
      badArgs();
    eat(SB_RPAR);
    break;
    // Check FOLLOW set
  case SB_TIMES:
  case SB_SLASH:
  case SB_PLUS:
  case SB_MINUS:
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    if (node)
      badArgs();
    break;
  default:
    error(ERR_INVALID_ARGUMENTS, lookAhead->lineNo, lookAhead->colNo);
  }
  Value *result = invoke(callee, args, i);
  free(args);
  return result;
}

void compileCondition(int dest) {
  Value *left = compileExpression();
  checkBasicType(left->type);
  TokenType op = lookAhead->tokenType;
  switch (op) {
  case SB_EQ:
  case SB_NEQ:
  case SB_LT:
  case SB_LE:
  case SB_GT:
  case SB_GE:
    eat(op);
    break;
  default:
    error(ERR_INVALID_COMPARATOR, lookAhead->lineNo, lookAhead->colNo);
  }
  Value *right = compileExpression();
  checkTypeEquality(left->type, right->type);
  branchFalse(op, left, right, dest);
}

Value *compileExpression(void) {
  Value *value;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    value = compileExpression2();
    checkIntType(value->type);
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    value = compileExpression2();
    checkIntType(value->type);
    value = negative(value);
    break;
  default:
    value = compileExpression2();
  }
  return value;
}

Value *compileExpression2(void) {
  Value *value;

  value = compileTerm();
  value = compileExpression3(value);

  return value;
}

Value *compileExpression3(Value *left) {
  Value *right;
  Value *result = NULL;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    checkIntType(left->type);
    right = compileTerm();
    checkIntType(right->type);

    left = binary(SB_PLUS, left, right);

    result = compileExpression3(left);
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    checkIntType(left->type);
    right = compileTerm();
    checkIntType(right->type);

    left = binary(SB_MINUS, left, right);

    result = compileExpression3(left);
    break;
    // check the FOLLOW set
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    result = left;
    break;
  default:
    error(ERR_INVALID_EXPRESSION, lookAhead->lineNo, lookAhead->colNo);
  }
  return result;
}

Value *compileTerm(void) {
  Value *value;
  value = compileFactor();
  value = compileTerm2(value);

  return value;
}

Value *compileTerm2(Value *left) {
  Value *right;
  Value *result = NULL;

  switch (lookAhead->tokenType) {
  case SB_TIMES:
    eat(SB_TIMES);
    checkIntType(left->type);
    right = compileFactor();
    checkIntType(right->type);

    left = binary(SB_TIMES, left, right);

    result = compileTerm2(left);
    break;
  case SB_SLASH:
    eat(SB_SLASH);
    checkIntType(left->type);
    right = compileFactor();
    checkIntType(right->type);

    left = binary(SB_SLASH, left, right);

    result = compileTerm2(left);
    break;
    // check the FOLLOW set
  case SB_PLUS:
  case SB_MINUS:
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    result = left;
    break;
  default:
    error(ERR_INVALID_TERM, lookAhead->lineNo, lookAhead->colNo);
  }
  return result;
}

Value *compileFactor(void) {
  switch (lookAhead->tokenType) {
  case TK_NUMBER:
  case TK_CHAR:
    eat(lookAhead->tokenType);
    return literal(currentToken->tokenType == TK_NUMBER ? intType : charType,
                   currentToken->value);
  case TK_IDENT: {
    eat(TK_IDENT);
    Object *o = checkDeclaredIdent(currentToken->string);
    if (o->kind == OBJ_CONSTANT) {
      ConstantValue *c = o->constAttrs->value;
      return c->type == TP_INT ? literal(intType, c->intValue)
                               : literal(charType, c->charValue);
    }
    if (o->kind == OBJ_FUNCTION)
      return compileArguments(o);
    if (o->kind == OBJ_PARAMETER || o->kind == OBJ_VARIABLE) {
      Place p = location(o);
      if (p.type->typeClass == TP_ARRAY)
        p = compileIndexes(p);
      return load(p);
    }
    break;
  }
  case SB_LPAR: {
    eat(SB_LPAR);
    Value *v = compileExpression();
    eat(SB_RPAR);
    return v;
  }
  default:
    break;
  }
  error(ERR_INVALID_FACTOR, lookAhead->lineNo, lookAhead->colNo);
  return NULL;
}

Place compileIndexes(Place p) {
  while (lookAhead->tokenType == SB_LSEL) {
    eat(SB_LSEL);
    Value *i = compileExpression();
    checkIntType(i->type);
    checkArrayType(p.type);
    p = indexed(p, i);
    eat(SB_RSEL);
  }
  checkBasicType(p.type);
  return p;
}

int compile(char *fileName) {
  if (openInputStream(fileName) == IO_ERROR)
    return IO_ERROR;

  currentToken = NULL;
  lookAhead = getValidToken();

  initSymTab();

  compileProgram();

  cleanSymTab();
  free(currentToken);
  free(lookAhead);
  closeInputStream();
  return IO_SUCCESS;
}
