#include "CSocialEditWnd.h"
#include "CButtonWnd.h"
// 0x004330d3 CSocialEditWnd_GetSocialTextColor
// removed (eqgame /O1): #pragma optimize("t", on)
unsigned int CSocialEditWnd::GetSocialTextColor(int hotkeyIndex)   // 0x004330d3
{
    unsigned int color = 0xff606060;
    if (hotkeyIndex >= 0 && hotkeyIndex < 0x14) {
        CButtonWnd* p = TCButton[hotkeyIndex];
        if (p) {
            color = p->TextColor;
        }
    }
    return color;
}
