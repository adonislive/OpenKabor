#include "CStmlWnd.h"

// 0x00582580 CStmlWnd::ResetTempVariablesForNewLine (MMOBUGS ResetTempVariablesForNewLine(SParseVariables*))
#pragma optimize("at", on)
void CStmlWnd::ResetTempVariablesForNewLine(SParseVariables* vars)   // 0x00582580
{
    int* pos = (int*)vars;
    int b = BaseOffset;
    b += pos[0x13];
    pos[0] = 0;
    pos[2] = b;
    pos[1] = pos[3];
}
#pragma optimize("", on)
