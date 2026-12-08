#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdnoreturn.h>

#include "expr_tree.h"
#include "expr_tree_dsl.h"

expr_node_t* GetNumber( const char* str, int* pos );
expr_node_t* GetGrammar( const char* str, int* pos );
expr_node_t* GetExpression( const char* str, int* pos );
expr_node_t* GetMulDiv( const char* str, int* pos );
expr_node_t* GetParentheses( const char* str, int* pos );
expr_node_t* GetPower( const char* str, int* pos );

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

// Grammar ::= Expression'$'
//
// Expression ::= MulDiv {['+','-'] MulDiv}*
// MulDiv ::= Pow { ['*', '/'] Pow}*
// Pow ::= Parentheses {'^' Parentheses}*
// Parentheses ::= '(' Expression ')' | Number
// Number ::= ['0'-'9']+

expr_node_t* GetGrammar( const char* str, int* pos )
{
    expr_node_t* val = GetExpression(str, pos);

    if (str[*pos] != '$')
    {
        SyntaxError(str, *pos, val);
    }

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
            val = _mul(val, val2);
        else
            val = _div(val, val2);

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

        val = _pow(val, val2);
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
            val = _add(val, val2);
        else
            val = _sub(val, val2);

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

    return _cnst(val);
}

expr_node_t* GetParentheses( const char* str, int* pos)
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
    else
        return GetNumber(str, pos);
}

[[noreturn]] void SyntaxError( const char* str, const int pos, expr_node_t* root )
{
    printf("Syntax error on string:\n%s on %d position\n", str, pos);
    printf("%*c\n\n", pos + 1, '^');

    if (root != NULL)
        DeleteExprNode(root);

    abort();
}

