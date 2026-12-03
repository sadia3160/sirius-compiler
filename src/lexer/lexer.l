%{
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "ast.hpp"

int line_no = 1;
std::vector<std::string> matched_tokens;
std::vector<std::string> lexical_errors;

void add_token(const std::string& token_type, const std::string& lexeme) {
    matched_tokens.push_back("Line " + std::to_string(line_no) + ": <" +token_type+ ", \"" +lexeme+ "\">");
}
%}

%option noyywrap
%option nounput
%option never-interactive

DIGIT       [0-9]
INT_LIT     {DIGIT}+
FLOAT_LIT   {DIGIT}+\.{DIGIT}+
LETTER      [a-zA-Z_]
ID          {LETTER}({LETTER}|{DIGIT})*
STRING_LIT  \"[^\"]*\"

%%

\n                              { line_no++; }
[ \t\r]+                        {            }
"//".*                          {            }
"/*"([^*]|\*+[^*/])*\*+"/"      {
                                   for(int i=0; yytext[i] != '\0'; i++){
                                      if(yytext[i] == '\n') line_no++;
                                   }
                                } 

"#include"[ \t]*<[^>]+>                         {            }
"using"[ \t]+"namespace"[ \t]+"std"[ \t]*";"    {            }

/* KEYWORDS */

"int"                           { add_token("KEYWORD", yytext); return TOK_INT;  }          
"float"                         { add_token("KEYWORD", yytext); return TOK_FLOAT;  }  
"bool"                          { add_token("KEYWORD", yytext); return TOK_BOOL;  } 
"boolean"                       { add_token("KEYWORD", yytext); return TOK_BOOLEAN;  } 
"if"                            { add_token("KEYWORD", yytext); return TOK_IF;  } 
"else"                          { add_token("KEYWORD", yytext); return TOK_ELSE;  } 
"while"                         { add_token("KEYWORD", yytext); return TOK_WHILE;  } 
"return"                        { add_token("KEYWORD", yytext); return TOK_RETURN;  } 

"main"                          { add_token("KEYWORD", yytext); return TOK_MAIN;  }                        
"public"                        { add_token("KEYWORD", yytext); return TOK_PUBLIC;  } 
"class"                         { add_token("KEYWORD", yytext); return TOK_CLASS;  } 
"static"                        { add_token("KEYWORD", yytext); return TOK_STATIC;  } 
"void"                          { add_token("KEYWORD", yytext); return TOK_VOID;  } 
"String"                        { add_token("KEYWORD", yytext); return TOK_STRING;  } 
"print"                         { add_token("IO_KEYWORD", yytext); return TOK_PRINT;  } 
"printf"                        { add_token("IO_KEYWORD", yytext); return TOK_PRINTF;  } 
"cout"                          { add_token("IO_KEYWORD", yytext); return TOK_COUT;  } 
"endl"                          { add_token("IO_KEYWORD", yytext); return TOK_ENDL;  } 
"System.out.println"            { add_token("IO_KEYWORD", yytext); return TOK_PRINTLN;  } 

/* LITERALS */

"true"                          { add_token("BOOL_LIT", yytext); yylval.bool_val = true; return TOK_BOOL_LIT;  }
"false"                         { add_token("BOOL_LIT", yytext); yylval.bool_val = false; return TOK_BOOL_LIT;  }
{FLOAT_LIT}                     { add_token("FLOAT_LIT", yytext); yylval.float_val = atof(yytext); return TOK_FLOAT_LIT;  }
{INT_LIT}                       { add_token("INT_LIT", yytext); yylval.int_val = atoi(yytext); return TOK_INT_LIT;  }
{STRING_LIT}                    { add_token("STRING_LIT", yytext); yylval.str_val = new std::string(yytext); return TOK_STRING_LIT;  }

/ *IDENTIFIERS */

{ID}                            { add_token("IDENTIFIER", yytext); yylval.str_val = new std::string(yytext); return TOK_ID;  }

/ *OPERATORS */

"<<"                            { add_token("OP", yytext); return TOK_SHL;  } 
"<="                            { add_token("OP", yytext); return TOK_LE;  } 
">="                            { add_token("OP", yytext); return TOK_GE;  } 
"=="                            { add_token("OP", yytext); return TOK_EQL;  } 
"!="                            { add_token("OP", yytext); return TOK_NE;  } 
"&&"                            { add_token("OP", yytext); return TOK_AND;  } 
"||"                            { add_token("OP", yytext); return TOK_OR;  } 

"<"                             { add_token("OP", yytext); return TOK_LT;  } 
">"                             { add_token("OP", yytext); return TOK_GT;  } 
"!"                             { add_token("OP", yytext); return TOK_NOT;  } 
"="                             { add_token("OP", yytext); return TOK_ASSIGN;  } 
"+"                             { add_token("OP", yytext); return TOK_ADD;  } 
"-"                             { add_token("OP", yytext); return TOK_SUB;  } 
"*"                             { add_token("OP", yytext); return TOK_MULT;  } 
"/"                             { add_token("OP", yytext); return TOK_DIV;  } 
"%"                             { add_token("OP", yytext); return TOK_MOD;  } 

/* DELIMS */

"{"                             { add_token("DELIM", yytext); return TOK_LBRACE;  } 
"}"                             { add_token("DELIM", yytext); return TOK_RBRACE;  } 
"("                             { add_token("DELIM", yytext); return TOK_LPAR;  } 
")"                             { add_token("DELIM", yytext); return TOK_RPAR;  } 
"["                             { add_token("DELIM", yytext); return TOK_LBR;  } 
"]"                             { add_token("DELIM", yytext); return TOK_RBR;  } 
";"                             { add_token("DELIM", yytext); return TOK_SEMI;  } 
","                             { add_token("DELIM", yytext); return TOK_COMMA;  } 

/* ERROR */
.                               {
                                    lexical_errors.push_back("Lexical Error at Line " +std::to_string(line_no)+ ": Invalid character '"+std::string(yytext)+"'");
                                }

%%