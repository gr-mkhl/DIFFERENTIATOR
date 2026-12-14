#include "expr_tree.h"
#include "expr_tree_dsl.h"

const char* uop_name_string[] =
{
    [SIN] = "sin",
    [COS] = "cos",
    [TG]  = "tg",
    [CTG] = "ctg",
    [ARCSIN] = "arcsin",
    [ARCCOS] = "arccos",
    [ARCTG]  = "arctg",
    [ARCCTG] = "arcctg",
    [LN]  = "ln"
};

const char* op_name_string[] =
{
    [ADD] = "+",
    [SUB] = "-",
    [MUL] = "*",
    [DIV] = "/",
    [POW] = "^",
    [LOG] = "log"
};

const char* var_name_string[] =
{
    [x] = "x",
    [y] = "y",
    [z] = "z"
};

expr_node_t* NewExprNode( type_t new_node_type, arg_value new_value, expr_node_t* new_left, expr_node_t* new_right )
{
    expr_node_t* new_node = (expr_node_t*) calloc(1, sizeof(expr_node_t));
    if (new_node == NULL)
        return NULL;

    new_node->node_type = new_node_type;

    switch (new_node_type)
    {
        case OP:
            new_node->arg.op = new_value.op;
            break;
        case UOP:
            new_node->arg.uop = new_value.uop;
            break;
        case VAR:
            new_node->arg.var = new_value.var;
            break;
        case CNST:
            new_node->arg.cnst = new_value.cnst;
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }

    new_node->left  = new_left;
    new_node->right = new_right;

    return new_node;
}

expr_node_t* CopyTree( expr_node_t* node )
{
    if (node == NULL)
        return NULL;

    expr_node_t* copy_node  = NewExprNode(node->node_type, node->arg,
                              CopyTree(node->left), CopyTree(node->right));

    return copy_node;
}

void GraphDumpExprTree( expr_node_t* root )
{
    assert(root);

    char graph_file_name[70] = {};
    char time_buffer[20] = {};
    strcpy(time_buffer, FillTimeForNames());

    #ifdef LOGGING
    snprintf(graph_file_name, 70, "logs/txt/expr_tree_graphviz_code%s.txt", time_buffer);
    #else
    snprintf(graph_file_name, 70, "expr_tree_graphviz_code%s.txt", time_buffer);
    #endif

    FILE* tree_graph = fopen(graph_file_name, "w");
    assert(tree_graph);

    fprintf(tree_graph, "digraph\n");
    fprintf(tree_graph, "{\n");
    fprintf(tree_graph, "rankdir=UD\n");

    DumpExprNode(root, 1, tree_graph);

    fprintf(tree_graph, "}");
    fclose(tree_graph);


    char command[150] = {};

    #ifdef LOGGING
    snprintf(command, 150, "dot -Tsvg %s -o logs/img/expr_tree_img%s.svg", graph_file_name, time_buffer);
    system(command);
    snprintf(command, 150, "<img src = ../img/expr_tree_img%s.svg>", time_buffer);
    Log(command);
    #else
    snprintf(command, 150, "dot -Tsvg %s -o expr_tree_img%s.svg", graph_file_name, time_buffer);
    system(command);
    #endif
}

int DumpExprNode( expr_node_t* node, size_t rank, FILE* file )
{
    if (node == NULL)
        return 0;

    switch (node->node_type)
    {
        case OP:
            fprintf(file,
            "{ rank = %zu node%zu [shape = circle; style = filled; fillcolor = \"#F67280\"; color = \"#F77381\";\n"
            " label = \"OP\n%s\n%p\n%p \"]; }\n",
            rank, (size_t)node, op_name_string[node->arg.op], node->left, node->right);
            break;
        case UOP:
            fprintf(file,
            "{ rank = %zu node%zu [shape = pentagon; style = filled; fillcolor = \"#CFBAF0\"; color = \"#D0BBF1\";\n"
            " label = \"UOP\n%s\n%p\n%p \"]; }\n",
            rank, (size_t)node, uop_name_string[node->arg.uop], node->left, node->right);
            break;
        case VAR:
            fprintf(file,
            "{ rank = %zu node%zu [shape = triangle; style = filled; fillcolor = \"#ACDEAA\"; color = \"#ADDFAB\";\n"
            " label = \"VAR\n%s\n%p\n%p \"]; }\n",
            rank, (size_t)node, var_name_string[node->arg.var], node->left, node->right);
            break;
        case CNST:
            fprintf(file,
            "{ rank = %zu node%zu [shape = square; style = filled; fillcolor = \"#90DBF4\"; color = \"#91DCF5\";\n"
            " label = \"CONST\n%lg\n%p\n%p \"]; }\n",
            rank, (size_t)node, node->arg.cnst, node->left, node->right);
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }

    if (DumpExprNode(node->left, rank + 1, file))
        fprintf(file, "node%zu -> node%zu [color = \"#9d9d9d\", weight = 100]\n", (size_t)node, (size_t)node->left);
    if (DumpExprNode(node->right, rank + 1, file))
        fprintf(file, "node%zu -> node%zu [color = \"#9d9d9d\", weight = 100]\n", (size_t)node, (size_t)node->right);

    return 1;
}

void MakeOneVarExprTree( expr_node_t** node, var_name var,
                         double* var_arr, size_t var_arr_size )
{
    assert(node);
    assert(*node);
    assert(var_arr);

    if ((*node)->left  != NULL)
        MakeOneVarExprTree(&((*node)->left),  var, var_arr, var_arr_size);
    if ((*node)->right != NULL)
        MakeOneVarExprTree(&((*node)->right), var, var_arr, var_arr_size);

    if ((*node)->node_type == VAR && (*node)->arg.var != var)
    {
        if ((*node)->arg.var >= var_arr_size)
        {
            fprintf(stderr, "incorrect variable\n");
            assert(0);
        }
        else
        {
            expr_node_t* temp = _CNST(var_arr[(*node)->arg.var]);
            DeleteExprNode(*node);
            *node = temp;
        }
    }
}

double CalcExprTree( expr_node_t* node, double* var_arr, size_t var_arr_size )
{
    assert(node);
    assert(var_arr);

    double val_left = NAN;
    double val_right = NAN;

    if (node->left != NULL)
        val_left  = CalcExprTree(node->left, var_arr, var_arr_size);
    if (node->right != NULL)
        val_right = CalcExprTree(node->right, var_arr, var_arr_size);

    switch (node->node_type)
    {
        case CNST:
            ON_LOG(LOG("%lg", node->arg.cnst))
            return node->arg.cnst;

        case VAR:
            if (node->arg.var >= var_arr_size)
            {
                fprintf(stderr, "incorrect variable\n");
                assert(0);
            }
            ON_LOG(LOG("%lg", var_arr[node->arg.var]))
            return var_arr[node->arg.var];

        case OP:
            switch (node->arg.op)
            {
                case ADD:
                    return val_left + val_right;
                case SUB:
                    return val_left - val_right;
                case MUL:
                    return val_left * val_right;
                case DIV:
                    return val_left / val_right;
                case POW:
                    return pow(val_left, val_right);
                case LOG:
                    return log(val_right) / log(val_left);
                default:
                    fprintf(stderr, "incorrect operation\n");
                    assert(0);
            }
        case UOP:
            switch (node->arg.uop)
            {
                case SIN:
                    return sin(val_right);
                case COS:
                    return cos(val_right);
                case TG:
                    return tan(val_right);
                case CTG:
                    return 1 / tan(val_right);
                case ARCSIN:
                    return asin(val_right);
                case ARCCOS:
                    return acos(val_right);
                case ARCTG:
                    return atan(val_right);
                case ARCCTG:
                    return M_PI / 2 - asin(val_right);
                case LN:
                    return log(val_right);
                default:
                    fprintf(stderr, "incorrect unary operation\n");
                    assert(0);
            }
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }

    fprintf(stderr, "something gone wrong\n");
    return NAN;
}

void DeleteExprNode( expr_node_t* node )
{
    assert(node);

    if (node->left != NULL)
        DeleteExprNode(node->left);
    if (node->right != NULL)
        DeleteExprNode(node->right);
    free(node);
}

void SaveExprTree( expr_node_t* root, const char* filename )
{
    assert(filename);
    assert(root);


    FILE* output_file = fopen(filename, "w");
    assert(output_file);

    FPrintExprTree(root, output_file);
    fprintf(output_file, "\n");
    fclose(output_file);

    return;
}

void FPrintExprTree( expr_node_t* node, FILE* file )
{
    assert(node);

    switch(node->node_type)
    {
        case CNST:
            fprintf(file, "(%lg", node->arg.cnst);
            ON_LOG(LOG("const: %lg", node->arg.cnst))
            break;
        case VAR:
            fprintf(file, "(%s", var_name_string[node->arg.var]);
            ON_LOG(LOG("var: %d", node->arg.var))
            break;
        case OP:
            fprintf(file, "(%s", op_name_string[node->arg.op]);
            ON_LOG(LOG("operation: %d", node->arg.op))
            break;
        case UOP:
            fprintf(file, "(%s", uop_name_string[node->arg.uop]);
            ON_LOG(LOG("unary operation: %d", node->arg.uop))
            break;
        default:
            fprintf(stderr, "wtf, incorrect type of node arg\n");
            assert(0);
    }

    if (node->left != NULL)
        FPrintExprTree(node->left, file);
    if (node->right != NULL)
        FPrintExprTree(node->right, file);

    fprintf(file, ")");
}


expr_node_t* LoadExprTree( const char* filename )
{
    assert(filename);

    file_data_t file_data = {};
    SetFileName(&file_data, filename);
    if (PrepareBuffer(&file_data) == NULL)
        return NULL;

    if (ReadFromFile(&file_data) == -1)
    {
        free(file_data.buffer);
        return NULL;
    }


    expr_node_t* root = NULL;

    if (*file_data.buffer == '(')
    {
        const char* tree_buffer = file_data.buffer + 1; //not include the first '('
        root = LoadExprNode(&tree_buffer);
    }

    free(file_data.buffer);

    return root;
}

expr_node_t* LoadExprNode( const char** buffer )
{
    expr_node_t* current = {};
    char temp[256] = {};

    if (sscanf(*buffer, "%255[^()]", temp) == EOF)
    {
        ON_LOG(LOG("Reached the end of the file"))
        fprintf(stderr, "Reached the end of the file\n");
        return NULL;
    };

    *buffer += strlen(temp);

    if (strcmp(temp, "null") == 0)
    {
        (*buffer)++;
        return NULL;
    }
    //TODO - нужна какая-то более умная система парсинга
    //==================================================
    for (size_t i = 0; i < ARR_LEN(var_name_string); i++)
    {
        if (strcmp(temp, var_name_string[i]) == 0)
        {
            current = _VAR((var_name)i);
            break;
        }
    }

    for (size_t i = 0; i < ARR_LEN(op_name_string); i++)
    {
        if (strcmp(temp, op_name_string[i]) == 0)
        {
            current = op_f_dsl_arr[i](NULL, NULL);
            break;
        }
    }

    for (size_t i = 0; i < ARR_LEN(uop_name_string); i++)
    {
        if (strcmp(temp, uop_name_string[i]) == 0)
        {
            current = uop_f_dsl_arr[i](NULL);
            break;
        }
    }

    if (current == NULL)
        current = _CNST(atof(temp));
    //==================================================

    if (**buffer == '(')
    {
        (*buffer)++;
        current->left = LoadExprNode(buffer);
    }

    if (**buffer == '(')
    {
        (*buffer)++;
        current->right = LoadExprNode(buffer);
    }

    if (**buffer == ')')
        (*buffer)++;


    return current;
}
