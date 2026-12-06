%{
#include <iostream>
#include <vector>
#include <string>
#include "ast.hpp"

extern int yylex();
extern int line_no;

block_Node* ast_Root = nullptr;
std::string lang = "all";
std::vector<std::string> syntax_errors;

void yyerror(const char *s){
    syntax_errors.push_back("Syntax Error at Line " + std::to_string(line_no) + " : " +std::string(s));
}

void check_lang(const std::string& selected_lang, const std::string& ft, int line){
    if(lang != "all" && lang != selected_lang){
        syntax_errors.push_back("Language Error at Line: " +std::to_string(line)+ ", " +ft+ "is not allowed in "+lang+ ", expected: "+selected_lang);
    }
}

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

/* non-terminal types */
%type <blockNode> program stmt_list block
%type <stmtNode> stmt decl_stmt assign_stmt if_stmt while_stmt print_stmt return_stmt 
%type <exprNode> expr
%type <str_val> token_type

%left TOK_OR 
%left TOK_AND
%left TOK_EQL TOK_NE
%left TOK_LT TOK_GT TOK_LE TOK_GE
%left TOK_ADD TOK_SUB
%left TOK_MULT TOK_DIV TOK_MOD
%right TOK_NOT USUB

%nonassoc LT_ELSE
%nonassoc TOK_ELSE

%%


/* rules */

program     : stmt_list                 { ast_Root = $1; }
            | TOK_INT TOK_MAIN TOK_LPAR TOK_RPAR TOK_LBRACE stmt_list TOK_RBRACE {
                if(lang=="java"){
                    syntax_errors.push_back("Language Error at Line: " +std::to_string(line_no)+ " , C/C++ 'int main()' used in Java");
                }
                ast_Root = $6;
              } 
            | TOK_PUBLIC TOK_CLASS TOK_ID TOK_LBRACE TOK_PUBLIC TOK_STATIC TOK_VOID TOK_MAIN TOK_LPAR TOK_STRING TOK_LBR TOK_RBR TOK_ID TOK_RPAR TOK_LBRACE stmt_list TOK_RBRACE TOK_RBRACE {
                 check_lang("java", "public class ... main(String[] args)", line_no);
                 delete $3;
                 delete $13;
                 ast_Root = $16;
              }
            ;




stmt_list   :                           { $$ = new block_Node(line_no); }
            | stmt_list stmt            { 
                                            $1->add($2);
                                            $$ = $1;
                                        }
            | stmt_list error TOK_SEMI  {
                                            yyerrok;
                                            $$ = $1;
                                        }
            ;

block       : TOK_LBRACE stmt_list TOK_RBRACE   { $$ = $2; }
            ;

stmt        : decl_stmt           { $$ = $1; }
            | assign_stmt         { $$ = $1; }
            | if_stmt             { $$ = $1; }
            | while_stmt          { $$ = $1; }
            | print_stmt          { $$ = $1; }
            | return_stmt         { $$ = $1; }
            | block               { $$ = $1; }
            ;

token_type   : TOK_INT            { $$ = new std::string("int"); }
             | TOK_FLOAT          { $$ = new std::string("float"); }
             | TOK_BOOL           {
                                    if(lang=="java") {
                                        syntax_errors.push_back("Language Error at Line: " +std::to_string(line_no)+ " , use 'boolean' instead of 'bool'");
                                    }
                                    $$ = new std::string("bool");
               }
            | TOK_BOOLEAN          {
                  check_lang("java", "boolean", line_no);
                  $$ = new std::string("bool");
               }
            ;

decl_stmt   : token_type TOK_ID TOK_SEMI {
                $$ = new decl_Node(*$1, *$2, nullptr, line_no);
                delete $1;
                delete $2;
              }
            | token_type TOK_ID TOK_ASSIGN expr TOK_SEMI {
                $$ = new decl_Node(*$1, *$2, $4, line_no);
                delete $1;
                delete $2;
              }
            ;


assign_stmt : TOK_ID TOK_ASSIGN expr TOK_SEMI {
                $$ = new assign_Node(*$1, $3, line_no);
                delete $1;
              }
            ;


if_stmt     : TOK_IF TOK_LPAR expr TOK_RPAR stmt %prec LT_ELSE {
                 $$ = new if_Node($3, $5, nullptr, line_no);
              }
            | TOK_IF TOK_LPAR expr TOK_RPAR stmt TOK_ELSE stmt {
                 $$ = new if_Node($3, $5, $7, line_no);
              }
            ;


while_stmt  : TOK_WHILE TOK_LPAR expr TOK_RPAR stmt {
                 $$ = new while_Node($3, $5, line_no);
              }
            ;


print_stmt  : TOK_PRINT TOK_LPAR expr TOK_RPAR TOK_SEMI {
                $$ = new print_Node($3, "print", line_no);
              }
            | TOK_PRINT expr TOK_SEMI {
                $$ = new print_Node($2, "print", line_no);
              }
            | TOK_PRINTF TOK_LPAR TOK_STRING_LIT TOK_COMMA expr TOK_RPAR TOK_SEMI {
                check_lang("c", "printf()", line_no);
                delete $3;
                $$ = new print_Node($5, "printf", line_no);
              }
            | TOK_PRINTF TOK_LPAR TOK_STRING_LIT TOK_RPAR TOK_SEMI {
                check_lang("c", "printf()", line_no);
                $$ = new print_Node(new string_lit_Node(*$3, line_no), "printf", line_no);
                delete $3;
              }
            | TOK_COUT TOK_SHL expr TOK_SEMI {
                check_lang("cpp", "cout <<", line_no);
                $$ = new print_Node($3, "cout", line_no);
              }
            | TOK_COUT TOK_SHL expr TOK_SHL TOK_ENDL TOK_SEMI {
                check_lang("cpp", "cout << ... << endl", line_no);
                $$ = new print_Node($3, "cout", line_no);
              }
            | TOK_PRINTLN TOK_LPAR expr TOK_RPAR TOK_SEMI {
                check_lang("java", "System.out.println()", line_no);
                $$ = new print_Node($3, "System.out.println()", line_no);
              }
            ;


return_stmt : TOK_RETURN expr TOK_SEMI {
                delete $2;
                $$ = nullptr;
              }
            ;


expr        : expr TOK_ADD expr        { $$ = new bin_op_Node("+", $1, $3, line_no); }
            | expr TOK_SUB expr        { $$ = new bin_op_Node("-", $1, $3, line_no); }
            | expr TOK_MULT expr       { $$ = new bin_op_Node("*", $1, $3, line_no); }   
            | expr TOK_DIV expr        { $$ = new bin_op_Node("/", $1, $3, line_no); } 
            | expr TOK_MOD expr        { $$ = new bin_op_Node("%", $1, $3, line_no); } 
            | expr TOK_LT expr         { $$ = new bin_op_Node("<", $1, $3, line_no); }
            | expr TOK_GT expr         { $$ = new bin_op_Node(">", $1, $3, line_no); } 
            | expr TOK_LE expr         { $$ = new bin_op_Node("<=", $1, $3, line_no); }
            | expr TOK_GE expr         { $$ = new bin_op_Node(">=", $1, $3, line_no); }
            | expr TOK_EQL expr        { $$ = new bin_op_Node("==", $1, $3, line_no); }
            | expr TOK_NE expr         { $$ = new bin_op_Node("!=", $1, $3, line_no); }
            | expr TOK_AND expr        { $$ = new bin_op_Node("&&", $1, $3, line_no); }
            | expr TOK_OR expr         { $$ = new bin_op_Node("||", $1, $3, line_no); }
            | TOK_NOT expr             { $$ = new unary_op_Node("!", $2, line_no); }
            | TOK_SUB expr %prec USUB  { $$ = new unary_op_Node("-", $2, line_no); }
            | TOK_LPAR expr TOK_RPAR   { $$ = $2; }
            | TOK_INT_LIT              { $$ = new int_lit_Node($1, line_no); }
            | TOK_FLOAT_LIT            { $$ = new float_lit_Node($1, line_no); }
            | TOK_BOOL_LIT             { $$ = new bool_lit_Node($1, line_no); }
            | TOK_STRING_LIT           { 
                $$ = new string_lit_Node(*$1, line_no);
                delete $1;
              }
            | TOK_ID                   { 
                $$ = new id_Node(*$1, line_no);
                delete $1;
              }
            ;

%%



