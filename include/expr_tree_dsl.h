#ifndef _EXPR_TREE_DSL_H_
#define _EXPR_TREE_DSL_H_

// this is dsl for NewExprNode()

static inline expr_node_t* _CNST( double arg )
{
    return NewExprNode(CNST, {.cnst = arg}, NULL, NULL);
}

static inline expr_node_t* _E()
{
    return NewExprNode(CNST, {.cnst = M_E}, NULL, NULL);
}

static inline expr_node_t* _PI()
{
    return NewExprNode(CNST, {.cnst = M_PI}, NULL, NULL);
}

static inline expr_node_t* _VAR( var_name arg )
{
    return NewExprNode(VAR, {.var = arg}, NULL, NULL);
}

static inline expr_node_t* _ADD( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = ADD}, left, right);
}


static inline expr_node_t* _SUB( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = SUB}, left, right);
}

static inline expr_node_t* _MUL( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = MUL}, left, right);
}


static inline expr_node_t* _DIV( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = DIV}, left, right);
}

static inline expr_node_t* _POW( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = POW}, left, right);
}

static inline expr_node_t* _LOG( expr_node_t* left, expr_node_t* right )
{
    return NewExprNode(OP, {.op = LOG}, left, right);
}

static inline expr_node_t* _SIN( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = SIN}, NULL, right);
}

static inline expr_node_t* _COS( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = COS}, NULL, right);
}

static inline expr_node_t* _TG( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = TG}, NULL, right);
}

static inline expr_node_t* _CTG( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = CTG}, NULL, right);
}

static inline expr_node_t* _ARCSIN( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = ARCSIN}, NULL, right);
}

static inline expr_node_t* _ARCCOS( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = ARCCOS}, NULL, right);
}

static inline expr_node_t* _ARCTG( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = ARCTG}, NULL, right);
}

static inline expr_node_t* _ARCCTG( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = ARCCTG}, NULL, right);
}

static inline expr_node_t* _LN( expr_node_t* right )
{
    return NewExprNode(UOP, {.uop = LN}, NULL, right);
}



typedef expr_node_t* (*op_f_dsl) (expr_node_t*, expr_node_t*);
typedef expr_node_t* (*uop_f_dsl) (expr_node_t*);


const static op_f_dsl op_f_dsl_arr[] =
{
    [ADD] = _ADD,
    [SUB] = _SUB,
    [MUL] = _MUL,
    [DIV] = _DIV,
    [POW] = _POW,
    [LOG] = _LOG
};

const static uop_f_dsl uop_f_dsl_arr[] =
{
    [SIN] = _SIN,
    [COS] = _COS,
    [TG]  = _TG,
    [CTG] = _CTG,
    [ARCSIN] = _ARCSIN,
    [ARCCOS] = _ARCCOS,
    [ARCTG]  = _ARCTG,
    [ARCCTG] = _ARCCTG,
    [LN]  = _LN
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
