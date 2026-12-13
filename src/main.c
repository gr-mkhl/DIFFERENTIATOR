#include <main.h>

int main ()
{
    ON_LOG(STARTLOG())

    double var_val[] = {[X] = 3, [Y] = 1, [Z] = 3};

    expr_node_t* root = _LN(_ADD(_VAR(Y), _VAR(X)));
    STARTTEX();
    GraphDumpExprTree(root);

    LatexTaylorDump(root, Z, 5, var_val, ARR_LEN(var_val));
    ENDTEX();
    ON_LOG(ENDLOG())

    DeleteExprNode(root);
    return 0;
}
