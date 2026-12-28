/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */
#ifndef __PARSER_H__
#define __PARSER_H__
#include "token.h"
#include "codegen.h"

void scan(void);
void eat(TokenType tokenType);

void compileProgram(void);
void compileBlock(void);
void compileConstDecls(void);
void compileTypeDecls(void);
void compileVarDecls(void);
void compileSubDecls(void);
void compileFuncDecl(void);
void compileProcDecl(void);
ConstantValue* compileUnsignedConstant(void);
ConstantValue* compileConstant(void);
ConstantValue* compileConstant2(void);
Type* compileType(void);
Type* compileBasicType(void);
void compileParams(void);
void compileParam(void);
void compileStatements(void);
void compileStatement(void);
Place compileLValue(void);
void compileAssignSt(void);
void compileCallSt(void);
void compileGroupSt(void);
void compileIfSt(void);
void compileWhileSt(void);
void compileForSt(void);
Value *compileArguments(Object *callee);
void compileCondition(int dest);
Value *compileExpression(void);
Value *compileExpression2(void);
Value *compileExpression3(Value *left);
Value *compileTerm(void);
Value *compileTerm2(Value *left);
Value *compileFactor(void);
Place compileIndexes(Place p);

int compile(char *fileName);

#endif
