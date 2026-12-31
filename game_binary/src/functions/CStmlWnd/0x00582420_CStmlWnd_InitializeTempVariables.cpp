
// 0x00582420 CStmlWnd::InitializeTempVariables (MMOBUGS InitializeTempVariables(SParseVariables*, CXRect)); both overloads below fold on this code
#pragma optimize("t", on)
#include "CStmlWnd.h"
void CStmlWnd::InitializeTempVariables(SParseVariables* vars, int startPos, int arg3, int endPos, int arg5)   // 0x00582420
{
    int* layoutInfo = (int*)vars;
    layoutInfo[0] = 0;
    layoutInfo[1] = 0;
    layoutInfo[2] = 0;
    layoutInfo[3] = 0;
    layoutInfo[4] = endPos - startPos;
    layoutInfo[22] = 0;
}

void CStmlWnd::InitializeTempVariables(SParseVariables* vars, CXRect r)   // 0x00582420 -- the by-value nothrow form, the same code: fold line
{
    int* layoutInfo = (int*)vars;
    layoutInfo[0] = 0;
    layoutInfo[1] = 0;
    layoutInfo[2] = 0;
    layoutInfo[3] = 0;
    layoutInfo[4] = r.right - r.left;
    layoutInfo[22] = 0;
}
#pragma optimize("s", on)
