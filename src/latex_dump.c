#include "latex_dump.h"

FILE* TEX_FILE = NULL;

const char* uop_tex_name_string[] =
{
    [SIN] = "\\sin",
    [COS] = "\\cos",
    [TG]  = "\\tan",
    [CTG] = "\\cot",
    [ARCSIN] = "\\arcsin",
    [ARCCOS] = "\\arccos",
    [ARCTG]  = "\\arctan",
    [ARCCTG] = "\\arccot",
    [LN]  = "\\ln"
};

const char* op_tex_name_string[] =
{
    [ADD] = "+",
    [SUB] = "-",
    [MUL] = "\\cdot",
    [DIV] = "\\frac",
    [POW] = "^",
    [LOG] = "\\log_"
};

int STARTTEX()
{
    system("rm -rf logs/tex; mkdir -p logs/tex");

    TEX_FILE = fopen(TEX_FILENAME, "w");
    if (TEX_FILE == NULL)
        return 1;

    TEX("\\documentclass[12pt]{article}\n"
        "\\usepackage[utf8]{inputenc}\n"
        "\\usepackage[T2A]{fontenc}\n"
        "\\usepackage[margin=1.5cm]{geometry}\n"
        "\\usepackage[russian]{babel}\n"
        "\\begin{document}\n");


    return 0;
}

//че-нить придумать с этим
void LatexExprTreeDump( expr_node_t* root )
{
    assert(root);

    TEX("$$ ");

    ChooseLatexOrderType(root);

    TEX(" $$\n");

    return;
}

void LatexDumpExprTree( expr_node_t* root )
{
    assert(root);

    ChooseLatexOrderType(root);

    return;
}


void ChooseLatexOrderType( expr_node_t* node )
{
    assert(node);

    switch(node->node_type)
    {
        case CNST:
        case VAR:
            PrintLatexNodeInorder(node);
            break;
        case UOP:
            PrintLatexNodePreorder(node);
            break;
        case OP:
            switch(node->arg.op)
            {
                case LOG:
                case DIV:
                    PrintLatexNodePreorder(node);
                    break;
                default:
                    PrintLatexNodeInorder(node);
                    break;
            }
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }
}

void PrintLatexNodeInorder( expr_node_t* node )
{
    assert(node);

    if (node->left != NULL)
    {
        TEX("{");
        if (NodePriority(node) > NodePriority(node->left))
            TEX("\\left(");
        ChooseLatexOrderType(node->left);
        if (NodePriority(node) > NodePriority(node->left))
            TEX("\\right)");
        TEX("}");
    }

    switch(node->node_type)
    {
        case CNST:
            if (CompareDoubles(node->arg.cnst, M_E) == EQUAL)
                TEX("e");
            else
                TEX("%lg", node->arg.cnst);
            ON_LOG(LOG("const: %lg", node->arg.cnst))
            break;
        case VAR:
            TEX("%s", var_name_string[node->arg.var]);
            ON_LOG(LOG("var: %d", node->arg.var))
            break;
        case OP:
            TEX("%s", op_tex_name_string[node->arg.op]);
            ON_LOG(LOG("operation: %d", node->arg.op))
            break;
        case UOP:
            TEX("%s", uop_tex_name_string[node->arg.uop]);
            ON_LOG(LOG("unary operation: %d", node->arg.uop))
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }

    if (node->right != NULL)
    {
        TEX("{");
        if (NodePriority(node) > NodePriority(node->right))
            TEX("\\left(");
        ChooseLatexOrderType(node->right);
        if (NodePriority(node) > NodePriority(node->right))
            TEX("\\right)");
        TEX("}");
    }
}

void PrintLatexNodePreorder( expr_node_t* node )
{
    assert(node);

    switch(node->node_type)
    {
        case CNST:
            if (CompareDoubles(node->arg.cnst, M_E) == EQUAL)
                TEX("e");
            else
                TEX("%lg", node->arg.cnst);
            ON_LOG(LOG("const: %lg", node->arg.cnst))
            break;
        case VAR:
            TEX("%s", var_name_string[node->arg.var]);
            ON_LOG(LOG("var: %d", node->arg.var))
            break;
        case OP:
            TEX("%s", op_tex_name_string[node->arg.op]);
            ON_LOG(LOG("operation: %d", node->arg.op))
            break;
        case UOP:
            TEX("%s", uop_tex_name_string[node->arg.uop]);
            ON_LOG(LOG("unary operation: %d", node->arg.uop))
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }

    if (node->left != NULL)
    {
        TEX("{");
        if (NodePriority(node) > NodePriority(node->left))
            TEX("\\left(");
        ChooseLatexOrderType(node->left);
        if (NodePriority(node) > NodePriority(node->left))
            TEX("\\right)");
        TEX("}");
    }

    if (node->right != NULL)
    {
        TEX("{");
        if (NodePriority(node) > NodePriority(node->right))
            TEX("\\left(");
        ChooseLatexOrderType(node->right);
        if (NodePriority(node) > NodePriority(node->right))
            TEX("\\right)");
        TEX("}");
    }

}

int NodePriority( expr_node_t* node )
{
    switch (node->node_type)
    {
        case VAR:
        case CNST:
            return 5;
        case UOP:
            return 3;
        case OP:
        {
            switch (node->arg.op)
            {
                case ADD:
                case SUB:
                    return 1;
                case MUL:
                case DIV:
                    return 2;
                case LOG:
                case POW:
                    return 4;
                default:
                    fprintf(stderr, "wtf, incorrect type of op\n");
                    assert(0);
            }
            break;
        }
        default:
            fprintf(stderr, "wtf, incorrect type of op\n");
            assert(0);
    }
}

int ENDTEX()
{
    TEX("\n\\end{document}\n");

    if (fclose(TEX_FILE) != 0)
    {
        perror("fclose");
        return 1;
    }
    else
    {
        char olddir[PATH_MAX];

        if (getcwd(olddir, sizeof(olddir)) == NULL)
        {
            perror("getcwd");
            return 1;
        }

        if (chdir("logs/tex") != 0)
        {
            perror("chdir");
            return 1;
        }

        system("latexmk -pdf tree.tex > latexmk_console.log");

        if (chdir(olddir) != 0)
        {
            perror("chdir back");
            return 1;
        }
    }

    return 0;
}

void LatexTaylorDump( expr_node_t* root, var_name var, unsigned int decay_degree,
                      double* var_arr, size_t var_arr_size )
{
    assert(root);
    assert(var_arr);

    char point_str[32] = {};

    if (IsZero(var_arr[var]))
        snprintf(point_str, 31, "%s", var_name_string[var]);
    else
        snprintf(point_str, 31, "(%s - %lg)", var_name_string[var], var_arr[var]);


    TEX("Разложим функцию ");
    LatexFunction(root, var_arr, var_arr_size);
    TEX("в ряд Тейлора по переменной %s в окрестности %s = %lg, при ", var_name_string[var], var_name_string[var], var_arr[var]);
    for (size_t i = 0; i < var_arr_size; i++)
    {
        if (i != (size_t)var)
        {
            TEX("%s = %lg", var_name_string[i], var_arr[i]);

            if (i != var_arr_size - 1)
                TEX(", ");
        }
    }
    TEX(" до $o(%s^%u).$\n ", point_str, decay_degree);
    TEX("Давайте сначала превратим нашу функцию ");
    LatexFunction(root, var_arr, var_arr_size);
    TEX("в функцию от одной переменной %s"
        ", подставив значения остальных переменных.",
        var_name_string[var]);
    MakeOneVarExprTree(&root, var, var_arr, var_arr_size);
    TEX("Получилась функция от одной переменной:$ f(%s) = ", var_name_string[var]);
    LatexDumpExprTree(root);
    TEX(".$\n\n");
    TEX("Теперь, когда мы сделали все подготовительные работы,"
        " давайте наконец разложим эту функцию в окрестности %s = %lg"
        " по формуле Тейлора по определению:\n\n", var_name_string[var] , var_arr[var]);
    TEX("$$ f(%s) = %lg ", var_name_string[var], CalcExprTree(root, var_arr, var_arr_size));

    for (unsigned i = 1; i < decay_degree; i++)
    {
        double coeff = TaylorCoeff(root, var, i, var_arr, var_arr_size);
        if (!IsZero(coeff))
        {
            char power[14] = {};
            if (i == 1)
                snprintf(power, 13, " ");
            else
                snprintf(power, 13, "^%u ", i);

            TEX("%c %lg \\cdot %s%s",
                ((coeff >= 0) ? '+' : '-'), fabs(coeff), point_str, power);
        }
    }
    TEX("+ o(%s^%u)$$\n ", point_str, decay_degree);

}

void LatexFunction( expr_node_t* root, double* var_arr, size_t var_arr_size )
{
    assert(root);
    assert(var_arr);

    TEX("f(");
    for (size_t i = 0; i < var_arr_size; i++)
    {
        TEX("%s", var_name_string[i]);

        if (i != var_arr_size - 1)
            TEX(", ");
    }
    TEX(") = $");
    LatexDumpExprTree(root);
    TEX("$ ");
}

double TaylorCoeff( expr_node_t* root, var_name var, unsigned decay_degree,
                    double* var_arr, size_t var_arr_size )
{
    assert(root);
    assert(var_arr);

    expr_node_t* result = CopyTree(root);

    for (unsigned i = 0; i < decay_degree; i++)
    {
        expr_node_t* temp = result;
        result = Diff(result, var);
        DeleteExprNode(temp);
    }

    double coeff = CalcExprTree(result, var_arr, var_arr_size) / factorial(decay_degree);

    DeleteExprNode(result);

    return coeff;
}

void DiffLongDump( expr_node_t* node, var_name var )
{
    assert(node);

    if (node->left != NULL)
        DiffLongDump(node->left,  var);
    if (node->right != NULL)
        DiffLongDump(node->right, var);

    TEX("$$ \\frac{\\mathrm{d}}{\\mathrm{d%s}}\\left(", var_name_string[var]);
    LatexDumpExprTree(node);
    TEX("\\right)");
    TEX(" = ");
    expr_node_t* temp_diff_tree = Diff(node, var);
    MaxOptimisation(&temp_diff_tree);
    LatexDumpExprTree(temp_diff_tree);
    DeleteExprNode(temp_diff_tree);
    TEX("$$");
}
