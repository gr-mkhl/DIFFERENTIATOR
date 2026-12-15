#include <main.h>

int main()
{
    //ON_LOG(STARTLOG())

    expression_t examples[] =
    {
        {"y^2/(x^3+y)$", {[x] = 2, [y] = 3.5}, y},
        {"x^y+3*x*y$", {[x] = 3, [y] = 4}, y},
        {"ln(1+X)$", {[x] = 0}, x}
    };

    STARTTEX();

    LatexHeader();

    for (size_t i = 0; i < ARR_LEN(examples); i++)
    {
        BuildExprTree(&examples[i]);
        MakeExprFunnyTex(&examples[i]);
    }

    ENDTEX();

    //ON_LOG(ENDLOG())

    return 0;
}
