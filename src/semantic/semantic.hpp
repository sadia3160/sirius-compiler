#ifndef SEMANTIC_HPP
#define SEMANTIC_HPP

#include <iostream>
#include <string>
#include <vector>
#include "../ast/ast.hpp"
#include "../sym_table/sym_table.hpp"

class SemanticAnalyzer {
public:
    SymbolTable sym_table;
    std::vector<std::string> errors;

    void analyze(block_Node* root) {
        if (!root) return;
        for (stmt_Node* stmt : root->stmts) {
            visit_stmt(stmt);
        }
    }

private:
    void report_error(int line, const std::string& msg) {
        errors.push_back("Line " + std::to_string(line) + ": Semantic Error - " + msg);
    }

    bool is_numeric(const std::string& t) {
        return t == "int" || t == "float";
    }

    // Lexer-e "bool" ebong "boolean" dui-i ache, tai "boolean" ke "bool" kore nei
    std::string normalize_type(const std::string& t) {
        return (t == "boolean") ? "bool" : t;
    }

    // Checks if 'value_type' can be assigned into 'target_type'
    bool is_assignable(const std::string& target_type, const std::string& value_type) {
        if (target_type == value_type) return true;
        // Standard widening: int -> float is valid, bool -> int/float is NOT valid
        if (target_type == "float" && value_type == "int") return true;
        return false;
    }

    void visit_stmt(stmt_Node* stmt) {
        if (!stmt) return;

        if (auto* block = dynamic_cast<block_Node*>(stmt)) {
            sym_table.enter_scope();
            for (stmt_Node* s : block->stmts) {
                visit_stmt(s);
            }
            sym_table.exit_scope();
        }
        else if (auto* decl = dynamic_cast<decl_Node*>(stmt)) {
            std::string decl_type = normalize_type(decl->type);

            // Check initializer expression first (so "int x = x + 1;" catches undeclared x)
            if (decl->initial_expr) {
                std::string init_type = eval_expr_type(decl->initial_expr);
                if (init_type != "error" && !is_assignable(decl_type, init_type)) {
                    report_error(decl->line_no, "Type mismatch in initialization of '" + decl->varName +
                                 "': cannot assign '" + init_type + "' to '" + decl_type + "'.");
                }
            }
            // Insert variable into current scope
            if (!sym_table.declare(decl->varName, decl_type, decl->line_no)) {
                report_error(decl->line_no, "Redeclaration of variable '" + decl->varName + "' in the same scope.");
            }
        }
        else if (auto* assign = dynamic_cast<assign_Node*>(stmt)) {
            SymbolInfo* sym = sym_table.lookup(assign->varName);
            if (!sym) {
                report_error(assign->line_no, "Undeclared variable '" + assign->varName + "' (or out of scope).");
                eval_expr_type(assign->expr); // Still validate RHS for any extra errors
            } else {
                std::string rhs_type = eval_expr_type(assign->expr);
                if (rhs_type != "error" && !is_assignable(sym->type, rhs_type)) {
                    report_error(assign->line_no, "Invalid assignment to '" + assign->varName +
                                 "': cannot assign '" + rhs_type + "' to '" + sym->type + "'.");
                }
            }
        }
        else if (auto* if_s = dynamic_cast<if_Node*>(stmt)) {
            std::string cond_type = eval_expr_type(if_s->cond);
            if (cond_type != "error" && cond_type != "bool") {
                report_error(if_s->line_no, "Condition in 'if' statement must be 'bool', got '" + cond_type + "'.");
            }
            visit_stmt(if_s->tBranch);
            if (if_s->eBranch) {
                visit_stmt(if_s->eBranch);
            }
        }
        else if (auto* while_s = dynamic_cast<while_Node*>(stmt)) {
            std::string cond_type = eval_expr_type(while_s->cond);
            if (cond_type != "error" && cond_type != "bool") {
                report_error(while_s->line_no, "Condition in 'while' loop must be 'bool', got '" + cond_type + "'.");
            }
            visit_stmt(while_s->body);
        }
        else if (auto* print_s = dynamic_cast<print_Node*>(stmt)) {
            eval_expr_type(print_s->expr);
        }
    }

    // Recursively determines the resulting data type of an expression
    std::string eval_expr_type(expr_Node* expr) {
        if (!expr) return "error";

        if (dynamic_cast<int_lit_Node*>(expr)) return "int";
        if (dynamic_cast<float_lit_Node*>(expr)) return "float";
        if (dynamic_cast<bool_lit_Node*>(expr)) return "bool";
        if (dynamic_cast<string_lit_Node*>(expr)) return "String"; // lexer keyword "String" er sathe mil

        if (auto* id = dynamic_cast<id_Node*>(expr)) {
            SymbolInfo* sym = sym_table.lookup(id->val);
            if (!sym) {
                report_error(id->line_no, "Undeclared variable '" + id->val + "' (or used outside its scope).");
                return "error";
            }
            return sym->type;
        }

        if (auto* un = dynamic_cast<unary_op_Node*>(expr)) {
            std::string t = eval_expr_type(un->opr);
            if (t == "error") return "error";

            if (un->op == "!") {
                if (t != "bool") {
                    report_error(un->line_no, "Logical NOT '!' requires 'bool' operand, got '" + t + "'.");
                    return "error";
                }
                return "bool";
            }
            if (un->op == "-") {
                if (!is_numeric(t)) {
                    report_error(un->line_no, "Unary minus '-' requires numeric operand, got '" + t + "'.");
                    return "error";
                }
                return t;
            }
            report_error(un->line_no, "Unknown unary operator '" + un->op + "'.");
            return "error";
        }

        if (auto* bin = dynamic_cast<bin_op_Node*>(expr)) {
            std::string lt = eval_expr_type(bin->lhs);
            std::string rt = eval_expr_type(bin->rhs);
            if (lt == "error" || rt == "error") return "error";

            const std::string& op = bin->op;

            // Arithmetic: +, -, *, /, %
            if (op == "+" || op == "-" || op == "*" || op == "/" || op == "%") {
                if (!is_numeric(lt) || !is_numeric(rt)) {
                    report_error(bin->line_no, "Arithmetic operator '" + op + "' cannot be applied to '" + lt + "' and '" + rt + "'.");
                    return "error";
                }
                if (op == "%" && (lt != "int" || rt != "int")) {
                    report_error(bin->line_no, "Modulo operator '%' requires 'int' operands.");
                    return "error";
                }
                return (lt == "float" || rt == "float") ? "float" : "int";
            }

            // Relational: <, >, <=, >=
            if (op == "<" || op == ">" || op == "<=" || op == ">=") {
                if (!is_numeric(lt) || !is_numeric(rt)) {
                    report_error(bin->line_no, "Relational operator '" + op + "' requires numeric operands, got '" + lt + "' and '" + rt + "'.");
                    return "error";
                }
                return "bool";
            }

            // Equality: ==, !=
            if (op == "==" || op == "!=") {
                if ((is_numeric(lt) && is_numeric(rt)) || (lt == "bool" && rt == "bool")) {
                    return "bool";
                }
                report_error(bin->line_no, "Cannot compare incompatible types '" + lt + "' and '" + rt + "' with '" + op + "'.");
                return "error";
            }

            // Logical: &&, ||
            if (op == "&&" || op == "||") {
                if (lt != "bool" || rt != "bool") {
                    report_error(bin->line_no, "Logical operator '" + op + "' requires 'bool' operands, got '" + lt + "' and '" + rt + "'.");
                    return "error";
                }
                return "bool";
            }
        }

        return "error";
    }
};

#endif