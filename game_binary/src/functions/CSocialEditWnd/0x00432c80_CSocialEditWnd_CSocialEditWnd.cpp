#include "CXWnd.h"
#include "CSocialEditWnd.h"
#include "CButtonWnd.h"
#include "CEditWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" int g_0x00799770; // best guess: languageId; C, decided for this address
// (CSocialEditWnd.h not included: this file defines the ctor on its own view of the class below)
#include "CEditBaseWnd.h"
// 0x00432c80 CSocialEditWnd_CSocialEditWnd
// __thiscall, RET 4, returns this in EAX
// SEH (__EH_prolog), CXStr-by-value, CSidlScreenWnd ctor pattern



#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"
#include "EQMisc.h"   // g_LocaleIndex



// 0x00432c80 CSocialEditWnd_CSocialEditWnd
CSocialEditWnd::CSocialEditWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("SocialEditWnd")), Activated(0)   // field_134 in the init list: eqgame stores it before the vptr; 0x005fe4f8
{
    // (the compiler's vptr store, ??_7CSocialEditWnd 0x005e6c40, was the raw number *(int**)this = (int*)0x5e6c40)
    Init(); // 0x00432e0a

    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        ResizeEdgeFlags = 0x44;   // +0x78
        CreateChildren();

        AcceptButton    = (CButtonWnd*)GetChildItem(CXStr("SEW_Accept_Button"));   // 0x005fe4e4
        ClearButton    = (CButtonWnd*)GetChildItem(CXStr("SEW_Clear_Button"));   // 0x005fe4d0
        NameInput = (CEditWnd*)GetChildItem(CXStr("SEW_NameInput"));   // 0x005fe4c0

        char maxLen = 0xF;
        if (g_LocaleIndex == 0) {
            maxLen = 0xF;
        } else if (g_LocaleIndex == 1) {
            maxLen = 5;
        }

        if ((int)NameInput) {
            ((CEditBaseWnd*)(((CEditBaseWnd*)(int)NameInput)))->SetMaxChars(maxLen); // 0x0040401c
        }

        char buf[0x100];
        for (int i = 0; i < 5; i++) {
            sprintf(buf, "SEW_Line%dInput", i);  // 0x005c5f6c; 0x005fe4b0
            CEditWnd* p = (CEditWnd*)GetChildItem(CXStr(buf));
            LineInput[i] = p;
            if (p) {
                p->SetMaxChars(0xFF); // 0x0040401c
            }
        }
        for (int j = 0; j < 20; j++) {
            sprintf(buf, "SEW_TC%dButton", j);  // 0x005c5f6c; 0x005fe4a0
            CButtonWnd* q = (CButtonWnd*)GetChildItem(CXStr(buf));
            TCButton[j] = q;
            if (q) {
                q->ParentLink = this;
            }
        }
    }
}
// (#pragma optimize("y", off) / ("", on) around this ctor removed: the ctor is byte-identical without it, and under it the deleting
// dtor this file now emits, ??_GCSocialEditWnd, took a frame -- 31 B against eqgame's 28 B at 0x00420ec4)
