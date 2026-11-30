#ifndef _EXPR_TREE_DSL_H_
#define _EXPR_TREE_DSL_H_

// this is dsl for NewExprNode()

#define _CNST(ARG, LEFT, RIGHT) NewExprNode(CNST, {.cnst = ARG}, LEFT, RIGHT)

#define  _VAR(ARG, LEFT, RIGHT) NewExprNode(VAR,  {.var  = ARG}, LEFT, RIGHT)

#define  _ADD(LEFT, RIGHT)      NewExprNode(OP,   {.op  = ADD}, LEFT, RIGHT)
#define  _SUB(LEFT, RIGHT)      NewExprNode(OP,   {.op  = SUB}, LEFT, RIGHT)
#define  _MUL(LEFT, RIGHT)      NewExprNode(OP,   {.op  = MUL}, LEFT, RIGHT)
#define  _DIV(LEFT, RIGHT)      NewExprNode(OP,   {.op  = DIV}, LEFT, RIGHT)

#define _DL(PTR, VAR) Diff(PTR->left, VAR )
#define _DR(PTR, VAR) Diff(PTR->right, VAR)
#define _CL(PTR)      CopyTree(PTR->left )
#define _CR(PTR)      CopyTree(PTR->right)


#endif
