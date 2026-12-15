#include <diff.h>

expr_node_t* Diff( expr_node_t* node, int var )
{
    assert(node);

    switch(node->node_type)
    {
        case CNST:
            return _CNST(0);
        case VAR:
            if (node->arg.var == var)
                return _CNST(1);
            else
                return _CNST(0);
        case OP:
            switch (node->arg.op)
            {
                case ADD:
                    return _ADD(_DL(node, var), _DR(node, var));
                case SUB:
                    return _SUB(_DL(node, var), _DR(node, var));
                case MUL:
                    return  _ADD(
                                 _MUL(_DL(node, var), _CR(node)),
                                 _MUL(_DR(node, var), _CL(node))
                                );
                case DIV:
                    return _DIV(
                                _SUB(
                                     _MUL(_DL(node, var), _CR(node)),
                                     _MUL(_DR(node, var), _CL(node))
                                    ),
                                _MUL(_CR(node), _CR(node))
                               );
                case POW:
                    if (node->right->node_type == CNST)
                    {
                        return _MUL(
                                        _MUL(
                                                _CR(node),
                                                _DL(node, var)
                                            ),
                                        _POW(_CL(node), _SUB(_CR(node), _CNST(1)))
                                    );
                    }
                    else
                    {
                        return _MUL(
                                    _POW(
                                        _E(),
                                        _MUL(
                                            _CR(node),
                                            _LOG(_E(), _CL(node))
                                            )
                                        ),
                                    _ADD(
                                            _MUL(
                                                    _DR(node, var),
                                                    _LOG(_E(), _CL(node))
                                                ),
                                            _MUL(
                                                    _DIV(_CL(node), _CR(node)),
                                                    _DR(node, var)
                                                )
                                        )
                                    );
                    }

                case LOG:
                    return _DIV(
                                _SUB(
                                        _MUL(
                                                _DIV(_DR(node, var), _CR(node)),
                                                _LOG(_E(), _CL(node))
                                            ),
                                        _MUL(
                                                _DIV(_DL(node, var), _CL(node)),
                                                _LOG(_E(), _CR(node))
                                            )
                                    ),
                                _MUL(
                                        _LOG(_E(), _CL(node)),
                                        _LOG(_E(), _CL(node))
                                    )
                               );
                default:
                    fprintf(stderr, "incorrect operation\n");
                    assert(0);
                    break;
            }
            break;
        case UOP:
            switch (node->arg.uop)
            {
                case SIN:
                    return _MUL(
                                    _COS(_CR(node)),
                                    _DR(node, var)
                               );
                case COS:
                    return _MUL(
                                    _CNST(-1),
                                    _MUL(
                                            _SIN(_CR(node)),
                                            _DR(node, var)
                                        )
                               );
                case TG:
                    return _DIV(
                                    _DR(node, var),
                                    _MUL(_COS(_CR(node)), _COS(_CR(node)))
                               );
                case CTG:
                    return _DIV(
                                    _MUL(_CNST(-1),_DR(node, var)),
                                    _MUL(_SIN(_CR(node)), _SIN(_CR(node)))
                               );
                case ARCSIN:
                    return _DIV(
                                    _DR(node, var),
                                    _POW(
                                            _SUB(
                                                    _CNST(1),
                                                    _MUL(_CR(node), _CR(node))
                                                ),
                                            _CNST(0.5)
                                        )
                               );
                case ARCCOS:
                    return _DIV(
                                    _MUL(_CNST(-1), _DR(node, var)),
                                    _POW(
                                            _SUB(
                                                    _CNST(1),
                                                    _MUL(_CR(node), _CR(node))
                                                ),
                                            _CNST(0.5)
                                        )
                               );
                case ARCTG:
                    return _DIV(
                                    _DR(node, var),
                                    _ADD(
                                            _CNST(1),
                                            _MUL(_CR(node), _CR(node))
                                        )
                               );
                case ARCCTG:
                    return _DIV(
                                    _MUL(_CNST(-1), _DR(node, var)),
                                    _ADD(
                                            _CNST(1),
                                            _MUL(_CR(node), _CR(node))
                                        )
                               );
                case LN:
                    return _DIV(
                                _DR(node, var),
                                _CR(node)
                               );
                default:
                    fprintf(stderr, "incorrect unary operation\n");
                    assert(0);
                    break;
            }
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of argument\n");
            assert(0);
            break;
    }

    return NULL;
}

int MaxOptimisation( expr_node_t** node )
{
    int flag = 0;

    int prev_opts = 0;
    int opts = 0;

    while (!flag)
    {
        FoldConsts(node, &opts);
        OpAndUopOptimizations(node, &opts);
        if (opts == prev_opts)
            flag = 1;
        else
            prev_opts = opts;
    }

    return opts;
}

expr_node_t* FoldConsts( expr_node_t** node, int* opt_counter )
{
    assert(node);
    assert(*node);

    switch ((*node)->node_type)
    {
        case CNST:
            return *node;
        case VAR:
            return NULL;
        case OP:
        {
            expr_node_t* temp_left = FoldConsts(&((*node)->left), opt_counter);

            expr_node_t* temp_right = FoldConsts(&((*node)->right), opt_counter);

            if (temp_left == NULL || temp_right == NULL)
                return NULL;

            double new_value = CalcExprTree(*node, NULL, 0);
            DeleteExprNode(*node);
            *node = _CNST(new_value);
            (*opt_counter)++;
            return *node;
        }
        case UOP:
        {
            if (FoldConsts(&((*node)->right), opt_counter) == NULL)
                return NULL;
            double new_value = CalcExprTree(*node, NULL, 0);
            DeleteExprNode(*node);
            *node = _CNST(new_value);
            (*opt_counter)++;
            return *node;
        }
        default:
            fprintf(stderr, "wtf, incorrect type of argument\n");
            assert(0);
            break;
    }
    return NULL;
}

void OpAndUopOptimizations( expr_node_t** node, int* opt_counter )
{
    assert(node);
    assert(*node);

    if ((*node)->node_type == OP)
    {
        if ((*node)->left->node_type == OP  || (*node)->left->node_type  == UOP)
            OpAndUopOptimizations(&((*node)->left), opt_counter);
        if ((*node)->right->node_type == OP || (*node)->right->node_type == UOP)
            OpAndUopOptimizations(&((*node)->right), opt_counter);
        switch ((*node)->arg.op)
        {
            case ADD:
            case SUB:
                CheckAndDeleteNumberZeroNeutral(node, opt_counter);
                return;
            case MUL:
            case DIV:
            case POW:
                FoldTurnToCnst(node, opt_counter);
                CheckAndDeleteNumberOneNeutral(node, opt_counter);
                return;
            case LOG:
                OptimiseLog(node, opt_counter);
                return;
            default:
                return;
        }
    }
}

void CheckAndDeleteNumberZeroNeutral( expr_node_t** node, int* opt_counter )
{
    if ((*node)->node_type == OP)
    {
        expr_node_t* temp = NULL;

        if ((*node)->left->node_type == CNST &&
            CompareDoubles((*node)->left->arg.cnst, 0) == EQUAL &&
            (*node)->arg.op == MUL)
        {
            temp = CopyTree((*node)->right);
        }
        else if ((*node)->right->node_type == CNST &&
                CompareDoubles((*node)->right->arg.cnst, 0) == EQUAL)
        {
            temp = CopyTree((*node)->left);
        }
        else
            return;

        DeleteExprNode((*node));
        *node = temp;
        (*opt_counter)++;
    }
    return;
}

void CheckAndDeleteNumberOneNeutral( expr_node_t** node, int* opt_counter )
{
    if ((*node)->node_type == OP)
    {
        expr_node_t* temp = NULL;

        if (isleft(*node, 1) && (*node)->arg.op == MUL)
        {
            temp = CopyTree((*node)->right);
        }
        else if (isright(*node, 1))
        {
            temp = CopyTree((*node)->left);
        }
        else
            return;

        DeleteExprNode(*node);
        *node = temp;
        (*opt_counter)++;
    }
    return;
}

void OptimiseLog( expr_node_t** node, int* opt_counter )
{
    expr_node_t* temp = NULL;

    if (isright(*node, 1))
    {
        temp = _CNST(0);
    }
    else if (CompareDoubles(retleft(*node), retright(*node)) == EQUAL)
    {
        temp = _CNST(1);
    }
    else if (isleft(*node, M_E))
    {
        temp = _LN(_CR(*node));
    }
    else
        return;

    DeleteExprNode(*node);
    *node = temp;
    (*opt_counter)++;

    return;
}

void FoldTurnToCnst( expr_node_t** node, int* opt_counter )
{
    if ((*node)->node_type == OP)
    {
        expr_node_t* temp = NULL;

        if  (isleft(*node, 0) ||
            (isright(*node, 0) && (*node)->arg.op == MUL))
        {
            temp = _CNST(0);
        }
        else if (isleft(*node, 0) && (*node)->arg.op == POW)
        {
            temp = _CNST(1);
        }
        else
            return;

        DeleteExprNode(*node);
        *node = temp;
        (opt_counter)++;
    }
    return;
}
