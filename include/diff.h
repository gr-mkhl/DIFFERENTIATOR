#ifndef _DIFF_H_
#define _DIFF_H_

#include <expr_tree.h>
#include <expr_tree_dsl.h>

extern const char* op_name_string[];

expr_node_t* Diff( expr_node_t* root, int var );

expr_node_t* FoldConsts( expr_node_t** node );
void DeleteNeutral( expr_node_t** node );
void CheckAndDeleteNumberZeroNeutral( expr_node_t** node );
void CheckAndDeleteNumberOneNeutral( expr_node_t** node );
//void CheckForZeroMakingConsts( expr_node_t** node );
#endif
