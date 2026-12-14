#include <main.h>

int main ()
{
    ON_LOG(STARTLOG())

    double var_val[] = {[x] = 3, [y] = 1, [z] = 3};

    expr_node_t* root = _POW(_VAR(x), _DIV(_CNST(1), _VAR(x)));
    STARTTEX();
    GraphDumpExprTree(root);
    DiffLongDump(root, x);
    LatexTaylorDump(root, x, 2, var_val, ARR_LEN(var_val));

    ENDTEX();
    ON_LOG(ENDLOG())

    DeleteExprNode(root);
    return 0;
}
