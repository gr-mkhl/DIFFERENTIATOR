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

const char* funny_phrases[] =
{
    "Несложно заметить, что\n",
    "Также известно, что\n",
    "Воспользуемся общеизвестным фактом\n",
    "Оставим читателю как упражнение доказать, что \n",
    "Совершенно очевидно (по крайней мере для автора), что\n",
    "По соображениям интуиции и чистой симметрии получаем, что\n",
    "Вопреки здравому смыслу, но согласно курсу математического анализа\n",
    "Из общих соображений размерности следует, что\n",
    "Не буду утомлять читателя выкладками, положим за истину что,\n",
    "Вполне углядывается следующая закономерность\n"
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

void LatexHeader( )
{
    TEX("\\begin{titlepage}\n"
        "\\centering\n"
        "\\vspace*{1cm}\n"
        "\\textbf{Московский физико-технический институт}\\\\\n"
        "(национальный исследовательский университет)\\\\\n"
        "Физтех-школа радиотехники и компьютерных технологий\n\n"
        "\\vspace{4cm}\n"
        "{\\Large \\bfseries Лабораторная работа № 6.7\\par}\n"
        "\\vspace{0.5cm}\n"
    "{\\huge \\bfseries Исследование дифференцирования страшных крокодилов\\par}\n"
    "\\vspace{4cm}\n"
    "\\begin{flushright}\n"
        "\\large\n"
        "\\textbf{Выполнил:} \\\\\n"
        "студент группы Б01-611 \\\\\n"
        "Грищенко М.П. \\\\\n"
    "\\end{flushright}\n"
    "\\vfill\n"
    "Долгопрудный, 2026 г.\n"
    "\\end{titlepage}\n"
    "\\newpage\n");

    TEX("Прежде чем перейти к непосредственному рассмотрению вопроса, "
        "представляется целесообразным сделать несколько предварительных замечаний общего характера. "
        "В данной методичке будем рассматривать дифференцирование различных функций."
        " Заранее будем необоснованно предполагать, что эти функции,"
        " определённые, вообще говоря, на некотором открытом множестве"
        " имеют все частные производные первого порядка, которые непрерывны на этом множестве, "
        "мы, тем не менее, не будем спешить с выводами, и, следует, впрочем, оговориться, "
        "что изложенные далее соображения носят сугубо предварительный характер"
        " и не претендуют на исчерпывающую полноту\n"
        "Итак, начнем разбор.\n\n");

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


    TEX("Рассмотрим как задачу разложение функции ");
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
    TEX(" до $o(%s^%u).$\n\n", point_str, decay_degree);
    TEX("Давайте сначала превратим нашу функцию ");
    LatexFunction(root, var_arr, var_arr_size);
    TEX("в функцию от одной переменной %s"
        ", подставив значения остальных переменных.",
        var_name_string[var]);
    MakeOneVarExprTree(&root, var, var_arr, var_arr_size);
    TEX("Получилась функция от одной переменной:\n$$ f(%s) = ", var_name_string[var]);
    LatexDumpExprTree(root);
    if (MaxOptimisation(&root) != 0)
    {
        TEX("= $$\n$$ = ");
        LatexDumpExprTree(root);
    }
    TEX(".$$\n\n");
    TEX("Теперь, когда мы сделали все подготовительные работы,"
        " давайте наконец разложим эту функцию в окрестности %s = %lg"
        " по формуле Тейлора по определению:\n\n", var_name_string[var] , var_arr[var]);

    TEX("$$ f(%s = %lg) = %lg$$\n", var_name_string[var], var_arr[var], CalcExprTree(root, var_arr, var_arr_size));
    for (unsigned i = 1; i < decay_degree; i++)
    {
        char power[14] = {};
        if (i == 1)
            snprintf(power, 13, " ");
        else
            snprintf(power, 13, "^%u ", i);
        TEX("$$ \\frac{\\mathrm{d%s}}{\\mathrm{d%s%s}}\\left(",
            power, var_name_string[var], power);
        LatexDumpExprTree(root);
        TEX("\\right)(%s = %lg) = %lg $$\n", var_name_string[var], var_arr[var], TaylorCoeff(root, var, i, var_arr, var_arr_size));
    }


    TEX("\nТеперь, когда мы посчитали все необходимые производные, можно наконец привести конечную формулу:\n");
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
    LatexRandomFunnyPhrase();
    TEX("$$ \\frac{\\mathrm{d}}{\\mathrm{d%s}}\\left(", var_name_string[var]);
    LatexDumpExprTree(node);
    TEX("\\right) = ");
    expr_node_t* temp_diff_tree = Diff(node, var);
    LatexDumpExprTree(temp_diff_tree);

    if (MaxOptimisation(&temp_diff_tree) != 0)
    {
        TEX("= $$\n$$ = ");
        LatexDumpExprTree(temp_diff_tree);
    }
    TEX("$$\n");

    DeleteExprNode(temp_diff_tree);
}

void LatexRandomFunnyPhrase()
{
    size_t phrase_id = (size_t)rand() % ARR_LEN(funny_phrases);

    TEX("\n%s\n", funny_phrases[phrase_id]);
}

void MakeExprFunnyTex( expression_t* expr )
{
    TEX("\\section{Дифференцирование}\n");
    TEX("\n\n\nПример:\n\n\n"
        "Рассмотрим дифференцирование функции: ");
    LatexFunction(expr->root, expr->vars, 3);
    TEX("\n\nДавайте есть слона по частям, а точнее брать производную поэтапно:\n\n");
    DiffLongDump(expr->root, expr->diff_var);
    TEX("\\section{Полином Тейлора}\n");
    LatexTaylorDump(expr->root, expr->diff_var, (unsigned)(rand() % 3) + 3, expr->vars, 3);
    TEX("\n\n");
}
