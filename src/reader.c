#include <stdio.h>
#include <stdlib.h>
#include <math.h>

const char* str = "2-^2$";
int p = 0;

int GetN();
int GetG();
int GetE();
int GetT();
int GetP();
int GetPOW();
void SyntaxError();

int main()
{
    printf("%d\n", GetG());
    return 0;
}

//GRAMMAR

// G ::= E'$'
//
// E ::= T {['+','-']T}*
// T ::= POW {['*', '/']POW}*
// POW ::= P {'^' P}*
// P ::=  {'(' E ')' | N} | {'-' {'(' E ')' | N}}
// N ::= ['0'-'9']+

int GetG()
{
    int val = GetE();

    if (str[p] != '$')
        SyntaxError();

    p++;
    return val;
}

int GetT()
{
    int val = GetPOW();

    while (str[p] == '*' || str[p] == '/')
    {
        int op = str[p];
        p++;

        int val2 = GetPOW();

        if (op == '*')
            val *= val2;
        else
            val /= val2;

    }

    return val;
}

int GetPOW()
{
    int val = GetP();

    while (str[p] == '^')
    {
        int op = str[p];
        p++;

        int val2 = GetP();

        val = pow(val, val2);
    }

    return val;
}

int GetE()
{
    int val = GetT();

    while (str[p] == '+' || str[p] == '-')
    {
        int op = str[p];
        p++;

        int val2 = GetT();

        if (op == '+')
            val += val2;
        else
            val -= val2;

    }

    return val;
}

int GetN()
{
    int val = 0;
    int read_symb = 0;

    while ('0' <= str[p] && str[p] <= '9')
    {
        val = 10 * val + (str[p] - '0');
        p++;
        read_symb++;
    }

    if (read_symb == 0)
        SyntaxError();

    return val;
}

int GetP()
{
    int sign = 1;

    if (str[p] == '-')
    {
        sign = -1;
        p++;
    }
    if (str[p] == '(')
    {
        p++;

        int val = GetE();
        if (str[p] != ')')
            SyntaxError();
        p++;
        return sign * val;
    }
    else
        return sign * GetN();
}

void SyntaxError()
{
    printf("Syntax error on string:\n%s on %d position\n", str, p);
    printf("%*c\n\n", p + 1, '^');
    abort();
}

