#ifndef _EXPR_TREE_H_
#define _EXPR_TREE_H_

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <tools.h>
#include <log.h>


enum type_t
{
    OP   = 0,
    UOP  = 1,
    VAR  = 2,
    CNST = 3
};

enum type_of_op
{
    ADD  = 0,
    SUB  = 1,
    MUL  = 2,
    DIV  = 3,
    POW  = 4,
    LOG  = 5
};

enum type_of_uop
{
    SIN = 0,
    COS = 1,
    TG  = 2,
    CTG = 3,
    ARCSIN = 4,
    ARCCOS = 5,
    ARCTG  = 6,
    ARCCTG = 7,
    LN = 8
};

enum var_name
{
    x = 0,
    y = 1,
    z = 2
};

extern const char* op_name_string[];
extern const char* uop_name_string[];
extern const char* var_name_string[];

union arg_value
{
    type_of_op  op;
    type_of_uop uop;
    var_name    var;
    double      cnst;
};

struct expr_node_t
{
    type_t node_type;
    arg_value arg;
    expr_node_t* left;
    expr_node_t* right;
};

struct expression_t
{
    const char* str;
    double vars[3];
    var_name diff_var;
    expr_node_t* root;
};

expr_node_t* NewExprNode( type_t new_node_type, arg_value new_value, expr_node_t* new_left, expr_node_t* new_right );
expr_node_t* CopyTree( expr_node_t* node );

double CalcExprTree( expr_node_t* node, double* var_arr, size_t var_arr_size );
void DeleteExprNode( expr_node_t* node );

void SaveExprTree  ( expr_node_t* root, const char* filename );
void FPrintExprTree( expr_node_t* node, FILE* file );

expr_node_t* LoadExprTree( const char*  filename );
expr_node_t* LoadExprNode( const char** buffer   );

int DumpExprNode( expr_node_t* node, size_t rank, FILE* file );
void GraphDumpExprTree( expr_node_t* root );

void MakeOneVarExprTree( expr_node_t** node, var_name var,
                         double* var_arr, size_t var_arr_size );

#endif
