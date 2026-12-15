#ifndef _LATEX_H_
#define _LATEX_H_

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

#include "expr_tree.h"
#include "diff.h"

extern FILE* TEX_FILE;

#define TEX_FILENAME "logs/tex/tree.tex"
#define TEX(...) fprintf(TEX_FILE, __VA_ARGS__)

int STARTTEX();
void LatexExprTreeDump( expr_node_t* root );
void LatexDumpExprTree( expr_node_t* root );
int NodePriority( expr_node_t* node );
void ChooseLatexOrderType( expr_node_t* node );
void PrintLatexNodeInorder( expr_node_t* node );
void PrintLatexNodePreorder( expr_node_t* node );
void LatexTaylorDump( expr_node_t* root, var_name var, unsigned int decay_degree,
                      double* var_arr, size_t var_arr_size );
void LatexFunction( expr_node_t* root, double* var_arr, size_t var_arr_size );
double TaylorCoeff( expr_node_t* root, var_name var, unsigned decay_degree,
                    double* var_arr, size_t var_arr_size );
void DiffLongDump( expr_node_t* node, var_name var );
void LatexRandomFunnyPhrase();
void LatexHeader();
void MakeExprFunnyTex( expression_t* expr );
int ENDTEX();

#endif
