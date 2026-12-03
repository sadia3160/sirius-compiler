%{
#include <iostream>
#include <vector>
#include <string>
#include "ast.hpp"

extern int yylex();
extern int line_no;

std::vector<std::string> lang = "c";
std::vector<std::string> syntax_errors;

void yyerror(const char *s){
    syntax_errors.push_back("Syntax Error at Line " + std::to_string(line_no) + ": +std::string(s));
}

/* */

%}

%union {
    bool bool_val;
    double float_val;
    int int_val;
    std::string* str_val;
    expr_Node* exprNode;
    stmt_Node* stmtNode;
    block_Node* blockNode;
}

%token TOK_INT TOK_FLOAT TOK_BOOL TOK_BOOLEAN TOK_IF TOK_ELSE TOK_WHILE TOK_RETURN
%token TOK_MAIN TOK_PUBLIC TOK_CLASS TOK_STATIC TOK_VOID TOK_STRING
%token TOK_PRINT TOK_PRINTF TOK_COUT TOK_ENDL TOK_PRINTLN

%token <bool_val> TOK_BOOL_LIT
%token <int_val> TOK_INT_LIT
%token <float_val> TOK_FLOAT_LIT
%token <str_val> TOK_STRING_LIT TOK_ID

%token TOK_SHL TOK_LE TOK_GE TOK_EQL TOK_NE TOK_AND TOK_OR
%token TOK_LT TOK_GT TOK_NOT TOK_ASSIGN TOK_ADD TOK_SUB TOK_MULT TOK_DIV TOK_MOD
%token TOK_LBRACE TOK_RBRACE TOK_LPAR TOK_RPAR TOK_LBR TOK_RBR TOK_SEMI TOK_COMMA

/* */

%left TOK_OR 
%left TOK_AND
%left TOK_EQL TOK_NE
%left TOK_LT TOK_GT TOK_LE TOK_GE
%left TOK_ADD TOK_SUB
%left TOK_MULT TOK_DIV TOK_MOD
%right TOK_NOT USUB

/* */

%%






