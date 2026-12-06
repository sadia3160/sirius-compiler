#include <iostream>
#include <cstdio>
#include <string>
#include <vector>

#include "ast/ast.hpp"
#include "semantic/semantic.hpp"
#include "codegen/codegen.hpp"
#include "codegen/interpreter.hpp"

extern FILE* yyin;
extern int yyparse();
extern block_Node* ast_Root;
extern std::vector<std::string>lexical_errors;
extern std::vector<std::string>syntax_errors;
extern std::vector<std::string>matched_tokens;
extern std::string lang;

int main(int argc, char* argv[]){
    if(argc < 2){
        std::cerr << "usage: compiler.exe <source_file>\n";
        return 1;
    }

    if(argc >=3){
        lang = argv[2];
    }

    FILE* file = fopen(argv[1], "r");
    if(!file){
        std::cerr << "error: could not open file" << argv[1] << "\n";
        return 1;
    }
    yyin = file;

    yyparse();
    fclose(file);

    std::cout << "---tokens---\n";
    for(const auto& t : matched_tokens){
        std::cout << t << "\n";
    }

    if(!lexical_errors.empty() || !syntax_errors.empty()){
        std::cout << "---errors---\n";
        for(const auto& e : lexical_errors) std::cout << e << "\n";
        for(const auto& e : syntax_errors) std::cout << e << "\n";
        return 1;
    }

    std::cout << "---ast---\n";
    if(ast_Root){
        ast_Root->print_tree(0,std::cout);
    }

    SemanticAnalyzer semantic;
    semantic.analyze(ast_Root);

    std::cout << "---symbol table---\n";
    semantic.sym_table.print_table(std::cout);

    if(!semantic.errors.empty()){
        std::cout << "---errors---\n";
        for(const auto& e : semantic.errors) std::cout << e << "\n";
        return 1;
    }

    TACGenerator tac;
    tac.generate(ast_Root);
    std::cout << "---tac---\n";
    tac.print_tac(std::cout);

    Interpreter interp;
    std::cout << "---output---\n";
    interp.execute(ast_Root, std::cout);

    return 0;
}

