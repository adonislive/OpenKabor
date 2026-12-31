
// 0x00579ff0 CListWnd::AddColumn (MMOBUGS CListWnd__AddColumn, Mac AddColumn(CXStr, int, unsigned int, unsigned int)): the seven-argument
// overload (0x0057a070) with no textures
#include "CListWnd.h"
#pragma optimize("t", on)

#include "CXStr.h"



int CListWnd::AddColumn(CXStr text, int width, unsigned int flags, unsigned int d)   // 0x00579ff0
{
    int result = AddColumn(text, 0, width, flags, d, 0, 0);   // 0x0057a070
    return result;
}
