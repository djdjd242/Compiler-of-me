%code requires {
  #include <memory>
  #include <string>
  #include "ast.hpp"
}

%{

#include <iostream>
#include <memory>
#include <string>
#include "ast.hpp"
// 声明 lexer 函数和错误处理函数
int yylex();
void yyerror(std::unique_ptr<BaseAST> &ast, const char *s);

using namespace std;

// 声明 Block编号
int total_block_count=0;

%}

%parse-param { std::unique_ptr<BaseAST> &ast }

// yylval 的定义, 我们把它定义成了一个联合体 (union)
%union {
  std::string *str_val;
  int int_val;
  BaseAST *ast_val;
}

// Token 声明
%token INT RETURN
%token <str_val> IDENT
%token <int_val> INT_CONST

// 非终结符类型：返回对应的 AST 节点指针
%type <ast_val> CompUnit FuncDef FuncType Block Stmt Number

%%

CompUnit
  : FuncDef {
    auto comp_unit = make_unique<CompUnit>();
    comp_unit->func_def = unique_ptr<FuncDef>(static_cast<FuncDef*>($1));
    ast = std::move(comp_unit);
  }
  ;

FuncDef
  : FuncType IDENT '(' ')' Block {
    auto func_def = make_unique<FuncDef>();
    func_def->func_type = unique_ptr<FuncType>(static_cast<FuncType*>($1));
    func_def->ident = *$2;
    delete $2;
    func_def->block = unique_ptr<BlockStmt>(static_cast<BlockStmt*>($5));
    $$ = func_def.release();
  }
  ;

FuncType
  : INT {
    auto func_type = make_unique<FuncType>();
    func_type->type = FuncType::INT;
    $$ = func_type.release();
  }
  ;

Block
  : '{' Stmt '}' {
    auto block = make_unique<BlockStmt>();
    block->stmt = unique_ptr<Stmt>(static_cast<Stmt*>($2));
    $$ = block.release();
  }
  ;

Stmt
  : RETURN Number ';' {
    auto ret_stmt = make_unique<RetStmt>();
    ret_stmt->expr = unique_ptr<Expr>(static_cast<Expr*>($2));
    $$ = ret_stmt.release();
  }
  ;

Number
  : INT_CONST {
    auto num = make_unique<NumberExpr>();
    num->value = $1;
    $$ = num.release();
  }
  ;

%%

// 错误处理函数
void yyerror(std::unique_ptr<BaseAST> &ast, const char *s) {
  cerr << "error: " << s << endl;
}
