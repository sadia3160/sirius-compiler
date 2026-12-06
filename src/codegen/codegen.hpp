#ifndef CODEGEN_HPP
#define CODEGEN_HPP

#include <iostream>
#include <string>
#include <vector>
#include <sstream>

#include "../ast/ast.hpp"

class TACGenerator {

private:
    int tempCount = 0;
    int labelCount = 0;
    std::vector<std::string> instr;

    std::string new_temp(){
        return "t" + std::to_string(++tempCount);
    }

    std::string new_label(){
        return "L" + std::to_string(++labelCount);
    }

    void emit(const std::string& i){
        instr.push_back(i);
    }

public:
    std::vector<std::string> generate(block_Node* root){
        instr.clear();
        tempCount = 0;
        labelCount = 0;

        if(root){
            for(stmt_Node* stmt : root->stmts){
                gen_stmt(stmt);
            }
        }
        return instr;
    }

    void print_tac(std::ostream& out) const {
        for(const auto& line : instr){
            out << line << "\n";
        }
    }

private:
    void gen_stmt(stmt_Node* stmt){

        if(!stmt) return;
        
        if(auto* block = dynamic_cast<block_Node*>(stmt)){
            for(stmt_Node* stmt : block->stmts){
                gen_stmt(stmt);
            }
        }
        else if(auto* decl = dynamic_cast<decl_Node*>(stmt)){
            if(decl->initial_expr){
                std::string rhs = gen_expr(decl->initial_expr);
                emit(decl->varName + " = " +rhs);
            }
        }
        else if(auto* assign = dynamic_cast<assign_Node*>(stmt)){
            std::string rhs = gen_expr(assign->expr);
            emit(assign->varName + " = " +rhs);
        }
        else if(auto* print_s = dynamic_cast<print_Node*>(stmt)) {
            std::string v = gen_expr(print_s->expr);
            emit("print " +v);
        }
        else if(auto* if_s = dynamic_cast<if_Node*>(stmt)){
            std::string c = gen_expr(if_s->cond);
            if(!if_s->eBranch){
              std::string endLabel = new_label();
              emit("ifFalse " +c+ " goto "+endLabel);
              gen_stmt(if_s->tBranch);
              emit(endLabel+ ":");
            } 
            else {
                std::string elseLabel = new_label();
                std::string endLabel = new_label();
                emit("ifFalse " +c+ " goto " +elseLabel);
                gen_stmt(if_s->tBranch);
                emit("goto " +endLabel);
                emit(elseLabel+ ":");
                gen_stmt(if_s->eBranch);
                emit(endLabel+ ":");
            }
        }
        else if(auto* while_s = dynamic_cast<while_Node*>(stmt)){
            std::string start = new_label();
            std::string end = new_label();
            emit(start+ ":");
            std::string c = gen_expr(while_s->cond);
            emit("ifFalse " +c+ " goto " +end);
            gen_stmt(while_s->body);
            emit("goto " +start);
            emit(end+ ":");
        }
    }
        
    std::string gen_expr(expr_Node* e){
        if(!e) return "";

        if(auto* lit = dynamic_cast<int_lit_Node*>(e)){
            return std::to_string(lit->val);
        }
        if(auto* lit = dynamic_cast<float_lit_Node*>(e)){
            std::ostringstream oss;
            oss << lit->val;
            return oss.str();
        }
        if(auto* lit = dynamic_cast<bool_lit_Node*>(e)){
            return lit->val?"true":"false";
        }
        if(auto* lit = dynamic_cast<string_lit_Node*>(e)){
            return lit->val;
        }
        if(auto* id = dynamic_cast<id_Node*>(e)){
            return id->val;
        }
        if(auto* unop = dynamic_cast<unary_op_Node*>(e)){
            std::string oprnd = gen_expr(unop->opr);
            std::string t = new_temp();
            emit(t+ " = " +unop->op+ " " +oprnd);
            return t;
        }
        if(auto* bin = dynamic_cast<bin_op_Node*>(e)){
            std::string left = gen_expr(bin->lhs);
            std::string right = gen_expr(bin->rhs);
            std::string t = new_temp();
            emit(t+ " = " +left+ " " +bin->op+ " " +right);
            return t;
        }
        return "";
    }

};



#endif