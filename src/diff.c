#include <diff.h>

expr_node_t* Diff( expr_node_t* node, int var )
{
    assert(node);

    switch(node->node_type)
    {
        case CNST:
            return _cnst(0);
            break;
        case VAR:
            if (node->arg.var == var)
                return _cnst(1);
            else
                return _cnst(0);
            break;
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
                default:
                    fprintf(stderr, "incorrect operation\n");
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

expr_node_t* FoldConsts( expr_node_t* node )
{
    assert(node);

    switch (node->node_type)
    {
        case CNST:
            return node;
        case VAR:
            return NULL;
        case OP:
        {
            expr_node_t* left_child = FoldConsts(node->left);
            if (left_child == NULL)
                return NULL;

            expr_node_t* right_child = FoldConsts(node->right);
            if (right_child == NULL)
                return NULL;

            node->arg.cnst = CalcExprTree(node, NULL, 0);
            node->node_type = CNST;
            DeleteExprNode(node->left);
            DeleteExprNode(node->right);
            node->left  = NULL;
            node->right = NULL;
            return node;
        }
        default:
            fprintf(stderr, "wtf, incorrect type of argument\n");
            assert(0);
            break;
    }
    return NULL;
}
