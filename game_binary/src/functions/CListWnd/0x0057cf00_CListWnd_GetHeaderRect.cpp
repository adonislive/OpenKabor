// COMPILE_FLAGS: /O2
// 0x0057cf00 CListWnd::GetHeaderRect (MMOBUGS GetHeaderRect(int) const): the header row's rect: the client rect (left + 1) down to
// HeaderHeight; the argument is unused
// Source shape: the +1 is applied on the client rect itself, then the rect is copied whole, as eqgame has it

#include "CListWnd.h"




// 0x0057cf00
CXRect CListWnd::GetHeaderRect(int unused) const   // 0x0057cf00
{
    CXRect clientRect = GetClientRect();

    clientRect.left = clientRect.left + 1;

    CXRect res = clientRect;
    res.bottom = clientRect.top + HeaderHeight;

    return res;
}
