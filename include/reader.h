#ifndef _READER_H_
#define _READER_H_

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <stdnoreturn.h>
#include <assert.h>

#include "expr_tree.h"
#include "expr_tree_dsl.h"
#include "tools.h"


void BuildExprTree( expression_t* expr );

expr_node_t* GetNumber( const char* str, int* pos );
expr_node_t* GetVariable( const char* str, int* pos );
expr_node_t* GetGrammar( const char* str, int* pos );
expr_node_t* GetExpression( const char* str, int* pos );
expr_node_t* GetMulDiv( const char* str, int* pos );
expr_node_t* GetParentheses( const char* str, int* pos );
expr_node_t* GetPower( const char* str, int* pos );
expr_node_t* GetUnaryFunction( const char* str, int* pos );
[[noreturn]] void SyntaxError( const char* str, const int pos, expr_node_t* root );

#endif
