#include <main.h>

int main ()
{
    ON_LOG(STARTLOG())

    double var_val[] = {[X] = 1, [Y] = 2, [Z] = 3};

    expr_node_t* root = _ADD(_VAR(X, NULL, NULL), _DIV(_CNST(67, NULL, NULL), _VAR(Y, NULL, NULL)));
    //GraphDumpExprTree(root);
    expr_node_t* copy = CopyTree(root);
    //GraphDumpExprTree(copy);
    expr_node_t* dif = Diff(root, X);
    GraphDumpExprTree(dif);
    printf("expression value: %lg\n", CalcExprTree(root, var_val, sizeof(var_val) / sizeof(var_val[0])));

    SaveExprTree(root, "root.txt");
    SaveExprTree(copy, "copy.txt");
    SaveExprTree(dif, "dif.txt");
    DeleteExprNode(root);
    DeleteExprNode(copy);
    DeleteExprNode(dif);

    root = LoadExprTree("root.txt");
    GraphDumpExprTree(root);
    SaveExprTree(root, "root1.txt");
    DeleteExprNode(root);

    ON_LOG(ENDLOG())
    return 0;
}
