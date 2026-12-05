#include <main.h>

int main ()
{
    ON_LOG(STARTLOG())

    double var_val[] = {[X] = 2, [Y] = 3, [Z] = 3};

    expr_node_t* root = _sin(_arcsin(_var(X)));
    GraphDumpExprTree(root);
    expr_node_t* dif = Diff(root, X);
    GraphDumpExprTree(dif);
    FoldConsts(&dif);
    GraphDumpExprTree(dif);
    DeleteNeutral(&dif);
    GraphDumpExprTree(dif);
    StartTex();
    LatexExprTreeDump(dif);
    EndTex();
    printf("expression value: %lg\n", CalcExprTree(root, var_val, sizeof(var_val) / sizeof(var_val[0])));
    SaveExprTree(root, "root.txt");
    SaveExprTree(dif, "dif.txt");
    DeleteExprNode(root);
    DeleteExprNode(dif);


    ON_LOG(ENDLOG())
    return 0;
}
