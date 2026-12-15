#include <main.h>

int main()
{
    ON_LOG(STARTLOG())

    double var_val[] = {[x] = 3, [y] = 1, [z] = 3};

    expr_node_t* root = _POW(_ADD(_MUL(_CNST(2), _VAR(x)), _VAR(y)), _CNST(3));
    STARTTEX();
    LatexHeader();
    GraphDumpExprTree(root);
    DiffLongDump(root, x);
    LatexTaylorDump(root, x, 4, var_val, ARR_LEN(var_val));

    ENDTEX();
    ON_LOG(ENDLOG())

    DeleteExprNode(root);
    return 0;
}
