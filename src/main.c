#include <main.h>

int main ()
{
    ON_LOG(STARTLOG())

    double var_val[] = {[x] = 3, [y] = 1, [z] = 3};

    expr_node_t* root = _LN(_ADD(_VAR(y), _MUL(_CNST(2), _VAR(x))));
    STARTTEX();
    GraphDumpExprTree(root);
    DiffLongDump(root, x);
    LatexTaylorDump(root, z, 5, var_val, ARR_LEN(var_val));

    ENDTEX();
    ON_LOG(ENDLOG())

    DeleteExprNode(root);
    return 0;
}
