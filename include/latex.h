#ifndef _LATEX_H_
#define _LATEX_H_

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>

#include "expr_tree.h"

extern FILE* TEX_FILE;

#define TEX_FILENAME "logs/tex/tree.tex"
#define TEX(...) fprintf(TEX_FILE, __VA_ARGS__)

int StartTex();
void LatexExprTreeDump( expr_node_t* root );
int NodePriority( expr_node_t* node );
void ChooseLatexOrderType( expr_node_t* node );
void PrintLatexNodeInorder( expr_node_t* node );
void PrintLatexNodePreorder( expr_node_t* node );
int EndTex();

#endif
