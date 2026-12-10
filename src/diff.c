#include <diff.h>

expr_node_t* Diff( expr_node_t* node, int var )
{
    assert(node);

    switch(node->node_type)
    {
        case CNST:
            return _cnst(0);
        case VAR:
            if (node->arg.var == var)
                return _cnst(1);
            else
                return _cnst(0);
        case OP:
            switch (node->arg.op)
            {
                case ADD:
                    return _add(_DL(node, var), _DR(node, var));
                case SUB:
                    return _sub(_DL(node, var), _DR(node, var));
                case MUL:
                    return  _add(
                                 _mul(_DL(node, var), _CR(node)),
                                 _mul(_DR(node, var), _CL(node))
                                );
                case DIV:
                    return _div(
                                _sub(
                                     _mul(_DL(node, var), _CR(node)),
                                     _mul(_DR(node, var), _CL(node))
                                    ),
                                _mul(_CR(node), _CR(node))
                               );
                case POW:
                    return _mul(
                                _pow(
                                     _e(),
                                     _mul(
                                          _CR(node),
                                          _log(_e(), _CL(node))
                                         )
                                    ),
                                _add(
                                        _mul(
                                                _DR(node, var),
                                                _log(_e(), _CL(node))
                                            ),
                                        _mul(
                                                 _div(_CL(node), _CR(node)),
                                                _DR(node, var)
                                            )
                                    )
                               );
                case LOG:
                    return _div(
                                _sub(
                                        _mul(
                                                _div(_DR(node, var), _CR(node)),
                                                _log(_e(), _CL(node))
                                            ),
                                        _mul(
                                                _div(_DL(node, var), _CL(node)),
                                                _log(_e(), _CR(node))
                                            )
                                    ),
                                _mul(
                                        _log(_e(), _CL(node)),
                                        _log(_e(), _CL(node))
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
                    return _mul(
                                    _cos(_CR(node)),
                                    _DR(node, var)
                               );
                case COS:
                    return _mul(
                                    _cnst(-1),
                                    _mul(
                                            _sin(_CR(node)),
                                            _DR(node, var)
                                        )
                               );
                case TG:
                    return _div(
                                    _DR(node, var),
                                    _mul(_cos(_CR(node)), _cos(_CR(node)))
                               );
                case CTG:
                    return _div(
                                    _mul(_cnst(-1),_DR(node, var)),
                                    _mul(_sin(_CR(node)), _sin(_CR(node)))
                               );
                case ARCSIN:
                    return _div(
                                    _DR(node, var),
                                    _pow(
                                            _sub(
                                                    _cnst(1),
                                                    _mul(_CR(node), _CR(node))
                                                ),
                                            _cnst(0.5)
                                        )
                               );
                case ARCCOS:
                    return _div(
                                    _mul(_cnst(-1), _DR(node, var)),
                                    _pow(
                                            _sub(
                                                    _cnst(1),
                                                    _mul(_CR(node), _CR(node))
                                                ),
                                            _cnst(0.5)
                                        )
                               );
                case ARCTG:
                    return _div(
                                    _DR(node, var),
                                    _add(
                                            _cnst(1),
                                            _mul(_CR(node), _CR(node))
                                        )
                               );
                case ARCCTG:
                    return _div(
                                    _mul(_cnst(-1), _DR(node, var)),
                                    _add(
                                            _cnst(1),
                                            _mul(_CR(node), _CR(node))
                                        )
                               );
                case LN:
                    return _div(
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

expr_node_t* FoldConsts( expr_node_t** node )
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
            printf("left: {%p}\n", (*node)->left);
            expr_node_t* temp_left = FoldConsts(&((*node)->left));
            printf("right: {%p}\n", (*node)->right);
            expr_node_t* temp_right = FoldConsts(&((*node)->right));

            if (temp_left == NULL || temp_right == NULL)
                return NULL;

            double new_value = CalcExprTree(*node, NULL, 0);
            DeleteExprNode(*node);
            *node = _cnst(new_value);
            return *node;
        }
        case UOP:
        {
            if (FoldConsts(&((*node)->right)) == NULL)
                return NULL;
            double new_value = CalcExprTree(*node, NULL, 0);
            DeleteExprNode(*node);
            *node = _cnst(new_value);
            return *node;
        }
        default:
            fprintf(stderr, "wtf, incorrect type of argument\n");
            assert(0);
            break;
    }
    return NULL;
}

void OpAndUopOptimizations( expr_node_t** node )
{
    assert(node);
    assert(*node);

    if ((*node)->node_type == OP)
    {
        if ((*node)->left->node_type == OP  || (*node)->left->node_type  == UOP)
            OpAndUopOptimizations(&((*node)->left));
        if ((*node)->right->node_type == OP || (*node)->right->node_type == UOP)
            OpAndUopOptimizations(&((*node)->right));
        switch ((*node)->arg.op)
        {
            case ADD:
            case SUB:
                CheckAndDeleteNumberZeroNeutral(node);
                return;
            case MUL:
            case DIV:
            case POW:
                FoldTurnToCnst(node);
                CheckAndDeleteNumberOneNeutral(node);
                return;
            case LOG:
                OptimiseLog(node);
                return;
            default:
                return;
        }
    }
}

void CheckAndDeleteNumberZeroNeutral( expr_node_t** node )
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
    }
    return;
}

void CheckAndDeleteNumberOneNeutral( expr_node_t** node )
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
    }
    return;
}

void OptimiseLog( expr_node_t** node )
{
    expr_node_t* temp = NULL;

    if (isright(*node, 1))
    {
        temp = _cnst(0);
    }
    else if (CompareDoubles(retleft(*node), retright(*node)) == EQUAL)
    {
        temp = _cnst(1);
    }
    else if (isleft(*node, EXP))
    {
        temp = _ln(_CR(*node));
    }
    else
        return;

    DeleteExprNode(*node);
    *node = temp;

    return;
}
void FoldTurnToCnst( expr_node_t** node )
{
    if ((*node)->node_type == OP)
    {
        expr_node_t* temp = NULL;

        if  (isleft(*node, 0) ||
            (isright(*node, 0) && (*node)->arg.op == MUL))
        {
            temp = _cnst(0);
        }
        else if (isleft(*node, 0) && (*node)->arg.op == POW)
        {
            temp = _cnst(1);
        }
        else
            return;

        DeleteExprNode(*node);
        *node = temp;
    }
    return;
}
