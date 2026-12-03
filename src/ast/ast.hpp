#ifndef AST_HPP
#define AST_HPP

#include <iostream>
#include <vector>
#include <string>
#include <sstream>

//base classes

class ast_Node{

};

class expr_Node : public ast_Node {

};

class stmt_Node : public ast_Node {

};

//expr nodes

class int_lit_Node : public expr_Node {

};

class float_lit_Node : public expr_Node {
    
};

class bool_lit_Node : public expr_Node {
    
};

class string_lit_Node : public expr_Node {
    
};

class id_Node : public expr_Node {
    
};

class bin_op_Node : public expr_Node {
    
};

class unary_op_Node : public expr_Node {
    
};


//stmt nodes

class block_Node : public stmt_Node {

};

class decl_Node : public stmt_Node {

};

class assign_Node : public stmt_Node {

};

class if_Node : public stmt_Node {

};

class while_Node : public stmt_Node {

};

class print_Node : public stmt_Node {

};


#endif