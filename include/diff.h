#ifndef _DIFF_H_
#define _DIFF_H_

#include <expr_tree.h>
#include <expr_tree_dsl.h>

expr_node_t* Diff( expr_node_t* root, int var );

expr_node_t* FoldConsts( expr_node_t* node );
#endif
