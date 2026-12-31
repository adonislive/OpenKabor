#include "CCastSpellWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x0040a192 CCastSpellWnd::CCastSpellWnd
// Pattern: CHotButtonWnd/CBuffWindow constructor with SEH + sprintf loop



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0040a192
CCastSpellWnd::CCastSpellWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("CastSpellWnd"), -1, 0)   // 0x005fc280
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        for (int i = 0; i < 8; i++) {
            char buf[0x100];
            sprintf(buf, "CSPW_Spell%d", i);  // 0x005c5f6c; 0x005fc270
            Spell[i] = (CSpellGemWnd*)GetChildItem(CXStr(buf));
        }
        SpellBook = (CButtonWnd*)GetChildItem(CXStr("CSPW_SpellBook"));   // 0x005fc260
    }
}
