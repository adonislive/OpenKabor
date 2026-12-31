#include "CHotButtonWnd.h"
// 0x0041f8ed CHotButtonWnd::CHotButtonWnd
// Modeled on CGroupWnd::CGroupWnd (0x0041eebf) and CHelpWnd::CHelpWnd (0x0041f57b)
// Strings: "HotButtonWnd" / "HB_PageLeftButton" / "HB_PageRightButton" / "HB_CurrentPageLabel"
//          / "1" / "HB_Button%d" / "HB_InvSlot%d" / "HB_SpellGem%d"


extern "C" int  sprintf(char*, const char*, ...);

#include "CXStr.h"

#include "CSidlScreenWnd.h"




#include "CXWnd.h"
#include "CLabel.h"
#include "CInvSlotWnd.h"
#include "CSpellGemWnd.h"
#include "CControlTemplate.h"
// 0x0041f8ed
CHotButtonWnd::CHotButtonWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("HotButtonWnd"), -1, 0)   // 0x005fd2c4
{
    Activated = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        PageLeftButton  = (CButtonWnd*)GetChildItem(CXStr("HB_PageLeftButton"));   // 0x005fd2b0
        PageRightButton = (CButtonWnd*)GetChildItem(CXStr("HB_PageRightButton"));   // 0x005fd29c
        CurrentPageLabel = (CLabel*)GetChildItem(CXStr("HB_CurrentPageLabel"));   // 0x005fd288
        if (CurrentPageLabel) {
            CurrentPageLabel->SetWindowTextA(CXStr("1"));   // 0x005fd284
        }
        PageIndex = 0;
        int i = 1;
        int* pInv = (int*)InvSlot;   // one walker over InvSlot that also reaches Button as pInv[-10] and SpellGem as pInv[10], on purpose (measured): Button[i - 1] / InvSlot[i - 1] / SpellGem[i - 1], or a separate walker per array, changes the code
        do {
            char buf[256];
            sprintf(buf, "HB_Button%d", i);   // 0x005fd278
            pInv[-10] = GetChildItem(CXStr(buf));

            sprintf(buf, "HB_InvSlot%d", i);   // 0x005fd268
            *pInv = GetChildItem(CXStr(buf));
            if (*pInv) {
                ((CInvSlotWnd*)*pInv)->HotButtonSlot = 1;
                ((CXWnd*)*pInv)->Show(0, 1); // 0x00572310
            }

            sprintf(buf, "HB_SpellGem%d", i);   // 0x005fd258
            CSpellGemWnd* sg = (CSpellGemWnd*)GetChildItem(CXStr(buf));
            pInv[10] = (int)sg;
            if (sg) {
                sg->Show(0, 1); // 0x00572310
            }
            pInv++;
            i++;
        } while ((i - 1) < 10);
        Init();   // 0x0041fab4
    }
}
