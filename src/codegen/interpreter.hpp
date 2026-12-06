#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include "../ast/ast.hpp"

struct RuntimeVal {
    std::string type; // "int", "float", "bool", "string"
    double num = 0.0;
    bool b = false;
    std::string str = "";
};

class Interpreter {
private:
    std::vector<std::unordered_map<std::string, RuntimeVal>> env_stack;
    int step_count = 0;
    const int MAX_STEPS = 10000; 

    void push_env() { env_stack.push_back({}); }
    void pop_env() { if (env_stack.size() > 1) env_stack.pop_back(); }

    // Lexer-e "boolean" ebong "String" keyword ache; runtime e "bool" ebong "string" hishebe chalbe
    std::string normalize_type(const std::string& t) {
        if (t == "boolean") return "bool";
        if (t == "String")  return "string";
        return t;
    }

    void set_var(const std::string& name, const RuntimeVal& val) {
        for (int i = static_cast<int>(env_stack.size()) - 1; i >= 0; --i) {
            if (env_stack[i].find(name) != env_stack[i].end()) {
                env_stack[i][name] = val;
                return;
            }
        }
        env_stack.back()[name] = val;
    }

    RuntimeVal get_var(const std::string& name) {
        for (int i = static_cast<int>(env_stack.size()) - 1; i >= 0; --i) {
            auto it = env_stack[i].find(name);
            if (it != env_stack[i].end()) return it->second;
        }
        return RuntimeVal{"int", 0.0, false, ""};
    }

public:
    void execute(block_Node* root, std::ostream& out) {
        env_stack.clear();
        step_count = 0;
        push_env();
        if (!root) return;
        try {
            for (stmt_Node* s : root->stmts) {
                exec_stmt(s, out);
            }
        } catch (const std::runtime_error& e) {
            out << "\n[Runtime Error] " << e.what() << "\n";
        }
    }

private:
    void check_budget() {
        if (++step_count > MAX_STEPS) {
            throw std::runtime_error("Execution limit exceeded (possible infinite while loop).");
        }
    }

    void exec_stmt(stmt_Node* stmt, std::ostream& out) {
        if (!stmt) return;
        check_budget();

        if (auto* block = dynamic_cast<block_Node*>(stmt)) {
            push_env();
            for (stmt_Node* s : block->stmts) exec_stmt(s, out);
            pop_env();
        }
        else if (auto* decl = dynamic_cast<decl_Node*>(stmt)) {
            RuntimeVal val;
            val.type = normalize_type(decl->type);
            if (decl->initial_expr) {
                RuntimeVal init = eval_expr(decl->initial_expr);
                val.num = (val.type == "int") ? static_cast<int>(init.num) : init.num;
                val.b = init.b;
                val.str = init.str; // String variable er value save korar jonno
            }
            env_stack.back()[decl->varName] = val;
        }
        else if (auto* assign = dynamic_cast<assign_Node*>(stmt)) {
            RuntimeVal rhs = eval_expr(assign->expr);
            RuntimeVal cur = get_var(assign->varName);
            if (cur.type == "int") rhs.num = static_cast<int>(rhs.num);
            rhs.type = cur.type;
            set_var(assign->varName, rhs);
        }
        else if (auto* print_s = dynamic_cast<print_Node*>(stmt)) {
            RuntimeVal val = eval_expr(print_s->expr);
            if (val.type == "string") {
                // Strip surrounding quotes
                std::string clean = (val.str.size() >= 2) ? val.str.substr(1, val.str.size() - 2) : val.str;
                out << clean << "\n";
            } else if (val.type == "bool") {
                out << (val.b ? "true" : "false") << "\n";
            } else if (val.type == "int") {
                out << static_cast<int>(val.num) << "\n";
            } else {
                out << val.num << "\n";
            }
        }
        else if (auto* if_s = dynamic_cast<if_Node*>(stmt)) {
            if (eval_expr(if_s->cond).b) {
                exec_stmt(if_s->tBranch, out);
            } else if (if_s->eBranch) {
                exec_stmt(if_s->eBranch, out);
            }
        }
        else if (auto* while_s = dynamic_cast<while_Node*>(stmt)) {
            while (eval_expr(while_s->cond).b) {
                check_budget();
                exec_stmt(while_s->body, out);
            }
        }
    }

    RuntimeVal eval_expr(expr_Node* expr) {
        if (auto* lit = dynamic_cast<int_lit_Node*>(expr)) return {"int", static_cast<double>(lit->val), false, ""};
        if (auto* lit = dynamic_cast<float_lit_Node*>(expr)) return {"float", lit->val, false, ""};
        if (auto* lit = dynamic_cast<bool_lit_Node*>(expr)) return {"bool", 0.0, lit->val, ""};
        if (auto* lit = dynamic_cast<string_lit_Node*>(expr)) return {"string", 0.0, false, lit->val};
        if (auto* id = dynamic_cast<id_Node*>(expr)) return get_var(id->val);

        if (auto* un = dynamic_cast<unary_op_Node*>(expr)) {
            RuntimeVal v = eval_expr(un->opr);
            if (un->op == "!") return {"bool", 0.0, !v.b, ""};
            if (un->op == "-") return {v.type, -v.num, false, ""};
        }

        if (auto* bin = dynamic_cast<bin_op_Node*>(expr)) {
            RuntimeVal l = eval_expr(bin->lhs);
            RuntimeVal r = eval_expr(bin->rhs);
            const std::string& op = bin->op;
            std::string res_type = (l.type == "float" || r.type == "float") ? "float" : "int";

            if (op == "+") return {res_type, l.num + r.num, false, ""};
            if (op == "-") return {res_type, l.num - r.num, false, ""};
            if (op == "*") return {res_type, l.num * r.num, false, ""};
            if (op == "/") {
                if (r.num == 0) throw std::runtime_error("Division by zero!");
                if (res_type == "int") return {"int", static_cast<double>(static_cast<int>(l.num) / static_cast<int>(r.num)), false, ""};
                return {"float", l.num / r.num, false, ""};
            }
            if (op == "%") {
                if (static_cast<int>(r.num) == 0) throw std::runtime_error("Modulo by zero!");
                return {"int", static_cast<double>(static_cast<int>(l.num) % static_cast<int>(r.num)), false, ""};
            }
            if (op == "<")  return {"bool", 0.0, l.num < r.num, ""};
            if (op == ">")  return {"bool", 0.0, l.num > r.num, ""};
            if (op == "<=") return {"bool", 0.0, l.num <= r.num, ""};
            if (op == ">=") return {"bool", 0.0, l.num >= r.num, ""};
            if (op == "==") return {"bool", 0.0, (l.type == "bool" ? l.b == r.b : l.num == r.num), ""};
            if (op == "!=") return {"bool", 0.0, (l.type == "bool" ? l.b != r.b : l.num != r.num), ""};
            if (op == "&&") return {"bool", 0.0, l.b && r.b, ""};
            if (op == "||") return {"bool", 0.0, l.b || r.b, ""};
        }
        return {"int", 0.0, false, ""};
    }
};

#endif