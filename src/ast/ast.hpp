#ifndef AST_HPP
#define AST_HPP

#include <iostream>
#include <vector>
#include <string>
#include <sstream>

//base classes

class ast_Node{
public:
    int line_no;
    ast_Node(int line) : line_no(line) {}
    virtual ~ast_Node() {}
    virtual void print_tree(int tree_depth, std::ostream& out) const = 0;

protected: 
    std::string getSpace(int tree_depth) const {
        return std::string(tree_depth*2, ' ');
    }
};

class expr_Node : public ast_Node {
public:
    expr_Node(int line) : ast_Node(line) {}
};

class stmt_Node : public ast_Node {
public:
    stmt_Node(int line) : ast_Node(line) {}
};

//expr nodes

class int_lit_Node : public expr_Node {
public:
    int val;
    int_lit_Node(int v, int l) : expr_Node(l), val(v) {}

    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "int_literal(" << val << ")\n";
    }
};

class float_lit_Node : public expr_Node {
public:
    double val;
    float_lit_Node(double v, int l) : expr_Node(l), val(v) {}
    
    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "float_literal(" << val << ")\n";
    }
};

class bool_lit_Node : public expr_Node {
public:
    bool val;
    bool_lit_Node(bool v, int l) : expr_Node(l), val(v) {}
    
    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "bool_literal(" << std::boolalpha << val << ")\n";
    }  
};

class string_lit_Node : public expr_Node {
public:
    std::string val;
    string_lit_Node(const std::string& v, int l) : expr_Node(l), val(v) {}
    
    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "string_literal(" << val << ")\n";
    } 
};

class id_Node : public expr_Node {
public:
    std::string val;
    id_Node(const std::string& v, int l) : expr_Node(l), val(v) {}

    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "identifier(" << val << ")\n";
    } 
};

//FOR EXP WITH OP
class bin_op_Node : public expr_Node {
public:
    std::string op;
    expr_Node* lhs;
    expr_Node* rhs;
    bin_op_Node(const std::string& o, expr_Node* l, expr_Node* r, int line) : expr_Node(line), op(o), lhs(l), rhs(r) {}
    
    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "binary_op(" << op << ")\n";
        if(lhs) lhs->print_tree(td+1, out);
        if(rhs) rhs->print_tree(td+1, out);
    } 
};

class unary_op_Node : public expr_Node {
public:
    std::string op;
    expr_Node* opr;
    unary_op_Node(const std::string& o, expr_Node* exp, int l) : expr_Node(l), op(o), opr(exp) {}
    
    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "unary_op(" << op << ")\n";
        if(opr) opr->print_tree(td+1, out);
    }    
};


//stmt nodes

class block_Node : public stmt_Node {
public:
    std::vector<stmt_Node*> stmts;
    block_Node(int l) : stmt_Node(l) {}
    void add(stmt_Node* s){
        if(s) stmts.push_back(s);
    }

    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "block {\n";
        for(auto s : stmts) {
            s ->print_tree(td+1, out);
        }
        out << getSpace(td) << "}\n";
    }
};

class decl_Node : public stmt_Node {
public:
    std::string type;
    std::string varName;
    expr_Node* initial_expr;
    decl_Node(const std::string& t, const std::string& v, expr_Node* exp, int l) 
        : stmt_Node(l), type(t), varName(v), initial_expr(exp) {}
    
    void print_tree(int td, std::ostream& out) const override {
        out << getSpace(td) << "var_declaration(type: " << type << ", name: " <<varName<<")\n";
        if(initial_expr){
            out << getSpace(td+1) << "init:\n";
            initial_expr->print_tree(td+2, out);
        }
    }
};

class assign_Node : public stmt_Node {
public:
    std::string varName;
    expr_Node* expr;
    assign_Node(const std::string& v, expr_Node* exp, int l)
        : stmt_Node(l), varName(v), expr(exp) {}
    
    void print_tree(int td, std::ostream& out) const override{
        out << getSpace(td) << "assign(variable= "<<varName<<")\n";
        if(expr) expr->print_tree(td+1, out);
    }
};

class if_Node : public stmt_Node {
public:
    expr_Node* cond;
    stmt_Node* tBranch;
    stmt_Node* eBranch;
    if_Node(expr_Node* c, stmt_Node* t, stmt_Node* e, int l)
        : stmt_Node(l), cond(c), tBranch(t), eBranch(e) {}

    void print_tree(int td, std::ostream& out) const override{
        out << getSpace(td) << "if_stmt\n";
        out << getSpace(td+1) << "condition\n";
        if(cond) cond->print_tree(td+2, out);
        out << getSpace(td+1) << "then:\n";
        if(tBranch) tBranch->print_tree(td+2,out);
        if(eBranch) {
            out << getSpace(td+1) << "else:\n";
            eBranch->print_tree(td+2,out);
        }
    }
};

class while_Node : public stmt_Node {
public:
    expr_Node* cond;
    stmt_Node* body;
    while_Node(expr_Node* c, stmt_Node* b, int l)
        : stmt_Node(l), cond(c), body(b) {}
    
    void print_tree(int td, std::ostream& out) const override{
        out << getSpace(td) << "while_stmt\n";
        out << getSpace(td+1) << "condition:\n";
        if(cond) cond->print_tree(td+2,out);
        out << getSpace(td+1) << "body:\n";
        if(body) body->print_tree(td+2,out);
    }
};

class print_Node : public stmt_Node {
public:
    expr_Node* expr;
    std::string print_op;
    print_Node(expr_Node* e, const std::string& s, int l)
        : stmt_Node(l), expr(e), print_op(s) {}
    
    void print_tree(int td, std::ostream& out) const override{
        out << getSpace(td) << "print_stmt(" +print_op+")\n";
        if(expr) expr->print_tree(td+1,out);
    }
};


#endif