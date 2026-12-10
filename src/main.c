#include <main.h>

int main ()
{
    ON_LOG(STARTLOG())

    double var_val[] = {[X] = 2, [Y] = 3, [Z] = 3};

    expr_node_t* root = _div(_log(_var(X), _cnst(3)), _sub(_pow(_arctg(_add(_var(X), _cnst(3))), _cnst(2)), _var(Y)));
    GraphDumpExprTree(root);
    expr_node_t* diff = Diff(root, X);
    GraphDumpExprTree(diff);
    StartTex();
    LatexExprTreeDump(root);
    for (size_t i = 0; i < 5; i++)
    {
        LatexExprTreeDump(diff);
        FoldConsts(&diff);
        OpAndUopOptimizations(&diff);
        GraphDumpExprTree(diff);
    }
    EndTex();
    printf("expression value: %lg\n", CalcExprTree(root, var_val, sizeof(var_val) / sizeof(var_val[0])));
    SaveExprTree(root, "root.txt");
    DeleteExprNode(root);
    DeleteExprNode(diff);

    ON_LOG(ENDLOG())
    return 0;
}
