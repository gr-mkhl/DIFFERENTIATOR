#include <latex.h>

FILE* TEX_FILE = NULL;

int StartTex()
{
    TEX_FILE = fopen(TEX_FILENAME, "w");
    if (TEX_FILE == NULL)
        return 1;

    TEX("\\documentclass[12pt]{article}\n"
        "\\usepackage[utf8]{inputenc}\n"
        "\\usepackage[T2A]{fontenc}\n"
        "\\usepackage[russian]{babel}\n"
        "\\begin{document}\n");


    return 0;
}

void LatexExprTreeDump( expr_node_t* root )
{
    assert(root);

    TEX("\\[\n");

    //PrintLatexNode(root);
    TEX("X + Y");
    TEX("\n\\]\n");

    return;
}

// void PrintLatexNode( expr_node_t* node )
// {
//     switch(node->node_type)
//     {
//         case CNST:
//             fprintf(file, "(%lg", node->arg.cnst);
//             ON_LOG(LOG("const: %lg", node->arg.cnst))
//             break;
//         case VAR:
//             fprintf(file, "(%s", var_name_string[node->arg.var]);
//             ON_LOG(LOG("var: %d", node->arg.var))
//             break;
//         case OP:
//             fprintf(file, "(%s", op_name_string[node->arg.op]);
//             ON_LOG(LOG("operation: %d", node->arg.op))
//             break;
//         case UOP:
//             fprintf(file, "(%s", uop_name_string[node->arg.uop]);
//             ON_LOG(LOG("unary operation: %d", node->arg.uop))
//             break;
//         default:
//             fprintf(stderr, "wtf, incorrect type of node arg\n");
//             assert(0);
//     }
//
//     if (node->left != NULL)
//         FPrintExprTree(node->left, file);
//     if (node->right != NULL)
//         FPrintExprTree(node->right, file);
//
//     fprintf(file, ")");
// }

int EndTex()
{
    fprintf(TEX_FILE, "\\end{document}\n");
    if (fclose(TEX_FILE) != 0)
        return 1;
    system("latexmk -pdf -interaction=nonstopmode " TEX_FILENAME " > " TEX_FILENAME ".log 2>&1");
    return 0;
}

