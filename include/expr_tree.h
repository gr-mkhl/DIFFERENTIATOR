#ifndef _EXPR_TREE_H_
#define _EXPR_TREE_H_

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <log.h>

enum type_t
{
    OP   = 0,
    VAR  = 1,
    CNST = 2
};


enum type_of_op
{
    ADD  = '+',
    SUB  = '-',
    MUL  = '*',
    DIV  = '/'
    /*
    SIN  = 'nis',
    LOG  = 'gol',
    POW  = 'wop'
    */
};

enum var_name
{
    X = 0,
    Y = 1,
    Z = 2
};

union arg_value
{
    type_of_op op;
    var_name   var;
    double     cnst;
};

struct expr_node_t
{
    type_t node_type;
    arg_value arg;
    expr_node_t* left;
    expr_node_t* right;
};

extern const char* var_name_string[];

expr_node_t* NewExprNode( type_t new_node_type, arg_value new_value, expr_node_t* new_left, expr_node_t* new_right );
expr_node_t* CopyTree( expr_node_t* node );
void DeleteExprNode( expr_node_t* node );

double CalcExprTree( expr_node_t* node, double* var_arr, size_t num_of_var );

int DumpExprNode( expr_node_t* node, size_t rank, FILE* file );
void GraphDumpExprTree( expr_node_t* root );

#endif
