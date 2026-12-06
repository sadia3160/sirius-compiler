/* A Bison parser, made by GNU Bison 2.4.2.  */

/* Skeleton interface for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989-1990, 2000-2006, 2009-2010 Free Software
   Foundation, Inc.
   
   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.
   
   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.
   
   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.
   
   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     TOK_INT = 258,
     TOK_FLOAT = 259,
     TOK_BOOL = 260,
     TOK_BOOLEAN = 261,
     TOK_IF = 262,
     TOK_ELSE = 263,
     TOK_WHILE = 264,
     TOK_RETURN = 265,
     TOK_MAIN = 266,
     TOK_PUBLIC = 267,
     TOK_CLASS = 268,
     TOK_STATIC = 269,
     TOK_VOID = 270,
     TOK_STRING = 271,
     TOK_PRINT = 272,
     TOK_PRINTF = 273,
     TOK_COUT = 274,
     TOK_ENDL = 275,
     TOK_PRINTLN = 276,
     TOK_BOOL_LIT = 277,
     TOK_INT_LIT = 278,
     TOK_FLOAT_LIT = 279,
     TOK_STRING_LIT = 280,
     TOK_ID = 281,
     TOK_SHL = 282,
     TOK_LE = 283,
     TOK_GE = 284,
     TOK_EQL = 285,
     TOK_NE = 286,
     TOK_AND = 287,
     TOK_OR = 288,
     TOK_LT = 289,
     TOK_GT = 290,
     TOK_NOT = 291,
     TOK_ASSIGN = 292,
     TOK_ADD = 293,
     TOK_SUB = 294,
     TOK_MULT = 295,
     TOK_DIV = 296,
     TOK_MOD = 297,
     TOK_LBRACE = 298,
     TOK_RBRACE = 299,
     TOK_LPAR = 300,
     TOK_RPAR = 301,
     TOK_LBR = 302,
     TOK_RBR = 303,
     TOK_SEMI = 304,
     TOK_COMMA = 305,
     USUB = 306,
     LT_ELSE = 307
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 1685 of yacc.c  */
#line 26 "src/parser/parser.y"

    bool bool_val;
    double float_val;
    int int_val;
    std::string* str_val;
    expr_Node* exprNode;
    stmt_Node* stmtNode;
    block_Node* blockNode;



/* Line 1685 of yacc.c  */
#line 115 "build/parser.tab.hpp"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif

extern YYSTYPE yylval;


