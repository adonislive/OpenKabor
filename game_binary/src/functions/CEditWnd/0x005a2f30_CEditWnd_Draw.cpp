#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x005a2f30 CEditWnd::Draw (Mac, MMOBUGS): draws the text (DrawMultiline 0x005a2c00)
#include "CEditWnd.h"

// 0x005a2f30 (the real virtual, so the vtable slot reaches it)
int CEditWnd::Draw()   // 0x005a2f30
{
    return DrawMultiline();   // 0x005a2c00
}
