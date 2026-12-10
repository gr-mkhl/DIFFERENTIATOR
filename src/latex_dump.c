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

int StartTex()
{
    system("rm -rf logs/tex; mkdir -p logs/tex");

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

    TEX("$$ ");

    ChooseLatexOrderType(root);

    TEX(" $$\n");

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

int EndTex()
{
    fprintf(TEX_FILE, "\\end{document}\n");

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

