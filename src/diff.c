#include <diff.h>

expr_node_t* Diff( expr_node_t* node, int var )
{
    assert(node);

    switch(node->node_type)
    {
        case CNST:
            return _CNST(0, NULL, NULL);
            break;
        case VAR:
            if (node->arg.var == var)
                return _CNST(1, NULL, NULL);
            else
                return _CNST(0, NULL, NULL);
            break;
        case OP:
            switch (node->arg.op)
            {
                case '+':
                    return _ADD(_DL(node, var), _DR(node, var));
                    break;
                case '-':
                    return _SUB(_DL(node, var), _DR(node, var));
                    break;
                case '*':
                    return _ADD(_MUL(_DL(node, var), _CR(node)), _MUL(_DR(node, var), _CL(node)));
                    break;
                case '/':
                    return _DIV(
                                _SUB(
                                     _MUL(_DL(node, var), _CR(node)),
                                     _MUL(_DR(node, var), _CL(node))),
                                _MUL(_CR(node), _CR(node)));
                    break;
                default:
                    fprintf(stderr, "incorrect operation\n");
                    assert(0);
                    break;
            }
            break;
        default:
            fprintf(stderr, "incorrect type of argument\n");
            assert(0);
            break;
    }

    return NULL;
}
