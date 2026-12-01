#ifndef _EXPR_TREE_DSL_H_
#define _EXPR_TREE_DSL_H_

// this is dsl for NewExprNode()

#define _CNST(ARG, LEFT, RIGHT) NewExprNode(CNST, {.cnst = ARG}, LEFT, RIGHT)
#define  _VAR(ARG, LEFT, RIGHT) NewExprNode(VAR,  {.var  = ARG}, LEFT, RIGHT)
#define  _ADD(LEFT, RIGHT)      NewExprNode(OP,   {.op  = ADD},  LEFT, RIGHT)
#define  _SUB(LEFT, RIGHT)      NewExprNode(OP,   {.op  = SUB},  LEFT, RIGHT)
#define  _MUL(LEFT, RIGHT)      NewExprNode(OP,   {.op  = MUL},  LEFT, RIGHT)
#define  _DIV(LEFT, RIGHT)      NewExprNode(OP,   {.op  = DIV},  LEFT, RIGHT)


static inline expr_node_t* _cnst( double arg, expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(CNST, {.cnst = arg}, left, right);
}

static inline expr_node_t* _var( var_name arg, expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(VAR, {.var = arg}, left, right);
}

static inline expr_node_t* _add( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = ADD}, left, right);
}

static inline expr_node_t* _sub( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = SUB}, left, right);
}

static inline expr_node_t* _mul( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = MUL}, left, right);
}


static inline expr_node_t* _div( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = DIV}, left, right);
}

typedef expr_node_t* (*op_f_dsl) (expr_node_t*, expr_node_t*);

const static op_f_dsl op_f_dsl_arr[] =
{
    [ADD] = _add,
    [SUB] = _sub,
    [MUL] = _mul,
    [DIV] = _div
};

// this is dsl for Diff() and CopyTree()

#define _DL(PTR, VAR) Diff(PTR->left, VAR )
#define _DR(PTR, VAR) Diff(PTR->right, VAR)
#define _CL(PTR)      CopyTree(PTR->left )
#define _CR(PTR)      CopyTree(PTR->right)


#endif
