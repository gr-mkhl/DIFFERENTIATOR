#ifndef _EXPR_TREE_DSL_H_
#define _EXPR_TREE_DSL_H_

#define PI  3.141565359
#define EXP 2.718281828

// this is dsl for NewExprNode()

static inline expr_node_t* _cnst( double arg )
{
    return NewExprNode(CNST, {.cnst = arg}, NULL, NULL);
}

static inline expr_node_t* _e()
{
    return NewExprNode(CNST, {.cnst = EXP}, NULL, NULL);
}

static inline expr_node_t* _pi()
{
    return NewExprNode(CNST, {.cnst = PI}, NULL, NULL);
}

static inline expr_node_t* _var( var_name arg )
{
    return NewExprNode(VAR, {.var = arg}, NULL, NULL);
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

static inline expr_node_t* _pow( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = POW}, left, right);
}

static inline expr_node_t* _log( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = LOG}, left, right);
}

static inline expr_node_t* _sin( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = SIN}, NULL, right);
}

static inline expr_node_t* _cos( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = COS}, NULL, right);
}

static inline expr_node_t* _tg( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = TG}, NULL, right);
}

static inline expr_node_t* _ctg( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = CTG}, NULL, right);
}

static inline expr_node_t* _arcsin( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = ARCSIN}, NULL, right);
}

static inline expr_node_t* _arccos( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = ARCCOS}, NULL, right);
}

static inline expr_node_t* _arctg( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = ARCTG}, NULL, right);
}

static inline expr_node_t* _arcctg( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = ARCCTG}, NULL, right);
}

static inline expr_node_t* _ln( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = LN}, NULL, right);
}



typedef expr_node_t* (*op_f_dsl) (expr_node_t*, expr_node_t*);
typedef expr_node_t* (*uop_f_dsl) (expr_node_t*);


const static op_f_dsl op_f_dsl_arr[] =
{
    [ADD] = _add,
    [SUB] = _sub,
    [MUL] = _mul,
    [DIV] = _div,
    [POW] = _pow,
    [LOG] = _log
};

const static uop_f_dsl uop_f_dsl_arr[] =
{
    [SIN] = _sin,
    [COS] = _cos,
    [TG]  = _tg,
    [CTG] = _ctg,
    [ARCSIN] = _arcsin,
    [ARCCOS] = _arccos,
    [ARCTG]  = _arctg,
    [ARCCTG] = _arcctg,
    [LN]  = _ln
};


// this is dsl for Diff() and CopyTree()

#define _DL(PTR, VAR) Diff((PTR)->left,  VAR)
#define _DR(PTR, VAR) Diff((PTR)->right, VAR)
#define _CL(PTR)      CopyTree((PTR)->left )
#define _CR(PTR)      CopyTree((PTR)->right)

// this is dsl for optimization functions

static inline int isleft( expr_node_t* node, double value )
{
    if (node->left->node_type == CNST && CompareDoubles(node->left->arg.cnst, value) == EQUAL)
        return 1;
    return 0;
}

static inline int isright( expr_node_t* node, double value )
{
    if (node->right->node_type == CNST && CompareDoubles(node->right->arg.cnst, value) == EQUAL)
        return 1;
    return 0;
}

static inline double retright( expr_node_t* node )
{
    if (node->right->node_type == CNST)
        return node->right->arg.cnst;
    return NAN;
}

static inline double retleft( expr_node_t* node )
{
    if (node->left->node_type == CNST)
        return node->left->arg.cnst;
    return NAN;
}

#endif
