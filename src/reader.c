#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <stdnoreturn.h>

#include "expr_tree.h"
#include "expr_tree_dsl.h"

expr_node_t* GetNumber( const char* str, int* pos );
expr_node_t* GetVariable( const char* str, int* pos );
expr_node_t* GetGrammar( const char* str, int* pos );
expr_node_t* GetExpression( const char* str, int* pos );
expr_node_t* GetMulDiv( const char* str, int* pos );
expr_node_t* GetParentheses( const char* str, int* pos );
expr_node_t* GetPower( const char* str, int* pos );
expr_node_t* GetUnaryFunction( const char* str, int* pos );
[[noreturn]] void SyntaxError( const char* str, const int pos, expr_node_t* root );

int main( int argc, char** argv )
{
    system("rm -rf logs; mkdir -p logs/htm; mkdir -p logs/img; mkdir -p logs/txt");

    if (argc > 1)
    {
        for (int i = 1; i < argc; i++)
        {
            int position = 0;

            expr_node_t* root = GetGrammar(argv[i], &position);
            if (root != NULL)
            {
                GraphDumpExprTree(root);
                DeleteExprNode(root);
            }
        }
    }
    else
        printf("no code string\n");

    return 0;
}

//GRAMMAR

// Grammar ::= Expression '$'
// Expression ::= MulDiv {['+','-'] MulDiv}*
// MulDiv ::= Pow { ['*', '/'] Pow}*
// Pow ::= Parentheses {'^' Parentheses}*
// Parentheses ::= '(' Expression ')' | UnaryFunctions | Number | Variable
// Number ::= ['0'-'9']+
// Variable ::= ['x'-'z'] | ['X' - 'Z']
// UnaryFunctions ::= ["sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg", "ln"] Parentheses

expr_node_t* GetGrammar( const char* str, int* pos )
{
    expr_node_t* val = GetExpression(str, pos);

    if (str[*pos] != '$')
        SyntaxError(str, *pos, val);

    (*pos)++;
    return val;
}

expr_node_t* GetMulDiv( const char* str, int* pos )
{
    expr_node_t* val = GetPower(str, pos);

    while (str[*pos] == '*' || str[*pos] == '/')
    {
        int op = str[*pos];
        (*pos)++;

        expr_node_t* val2 = GetPower(str, pos);

        if (op == '*')
            val = _MUL(val, val2);
        else
            val = _DIV(val, val2);

    }

    return val;
}

expr_node_t* GetPower( const char* str, int* pos )
{
    expr_node_t* val = GetParentheses(str, pos);

    while (str[*pos] == '^')
    {
        (*pos)++;

        expr_node_t* val2 = GetParentheses(str, pos);

        val = _POW(val, val2);
    }

    return val;
}

expr_node_t* GetExpression( const char* str, int* pos )
{
    expr_node_t* val = GetMulDiv(str, pos);

    while (str[(*pos)] == '+' || str[(*pos)] == '-')
    {
        int op = str[(*pos)];
        (*pos)++;

        expr_node_t* val2 = GetMulDiv(str, pos);

        if (op == '+')
            val = _ADD(val, val2);
        else
            val = _SUB(val, val2);

    }

    return val;
}

expr_node_t* GetNumber( const char* str, int* pos )
{
    int val = 0;
    int read_symb = 0;

    while ('0' <= str[*pos] && str[*pos] <= '9')
    {
        val = 10 * val + (str[*pos] - '0');
        (*pos)++;
        read_symb++;
    }

    if (read_symb == 0)
        SyntaxError(str, *pos, NULL);

    return _CNST(val);
}

expr_node_t* GetVariable( const char* str, int* pos )
{
    expr_node_t* val = NULL;

    if (str[*pos] == 'x' || str[*pos] == 'X')
    {
        (*pos)++;
        val = _VAR(x);
    }
    else if (str[*pos] == 'y' || str[*pos] == 'Y')
    {
        (*pos)++;
        val = _VAR(y);
    }
    else if (str[*pos] == 'z' || str[*pos] == 'Z')
    {
        (*pos)++;
        val = _VAR(z);
    }
    else
        SyntaxError(str, *pos, val);

    return val;
}

expr_node_t* GetParentheses( const char* str, int* pos )
{
    if (str[*pos] == '(')
    {
        (*pos)++;

        expr_node_t* val = GetExpression(str, pos);
        if (str[*pos] != ')')
            SyntaxError(str, *pos, val);
        (*pos)++;
        return val;
    }
    else if (isdigit(str[*pos]))
        return GetNumber(str, pos);
    else if (('x' <= str[*pos] && str[*pos] <= 'z') ||
             ('X' <= str[*pos] && str[*pos] <= 'Z'))
        return GetVariable(str, pos);
    else
        return GetUnaryFunction(str, pos);
}

expr_node_t* GetUnaryFunction( const char* str, int* pos )
{
    expr_node_t* val = NULL;

    if (strstr(str, "sin"))
    {
        (*pos) += (int)strlen("sin");
        val = _SIN(GetParentheses(str, pos));
    }
    else if (strstr(str, "cos"))
    {
        (*pos) += (int)strlen("cos");
        val = _COS(GetParentheses(str, pos));
    }
    else if (strstr(str, "tg"))
    {
        (*pos) += (int)strlen("tg");
        val = _TG(GetParentheses(str, pos));
    }
    else if (strstr(str, "ctg"))
    {
        (*pos) += (int)strlen("ctg");
        val = _CTG(GetParentheses(str, pos));
    }
    else if (strstr(str, "arcsin"))
    {
        (*pos) += (int)strlen("arcsin");
        val = _ARCSIN(GetParentheses(str, pos));
    }
    else if (strstr(str, "arccos"))
    {
        (*pos) += (int)strlen("arccos");
        val = _ARCCOS(GetParentheses(str, pos));
    }
    else if (strstr(str, "arctg"))
    {
        (*pos) += (int)strlen("arctg");
        val = _ARCTG(GetParentheses(str, pos));
    }
    else if (strstr(str, "arcctg"))
    {
        (*pos) += (int)strlen("arcctg");
        val = _ARCCTG(GetParentheses(str, pos));
    }
    else if (strstr(str, "ln"))
    {
        (*pos) += (int)strlen("ln");
        val = _LN(GetParentheses(str, pos));
    }
    else
        SyntaxError(str, *pos, val);

    return val;
}

[[noreturn]] void SyntaxError( const char* str, const int pos, expr_node_t* root )
{
    printf("Syntax error on string:\n%s on %d position\n", str, pos);
    printf("%*c\n\n", pos + 1, '^');

    if (root != NULL)
        DeleteExprNode(root);
    abort();
}

