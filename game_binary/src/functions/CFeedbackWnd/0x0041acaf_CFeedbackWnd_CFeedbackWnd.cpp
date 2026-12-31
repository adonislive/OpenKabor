#include "CFeedbackWnd.h"
#include "EQ_PC.h"
#include "CEditBaseWnd.h"
// 0x0041acaf CFeedbackWnd_CFeedbackWnd
// Twin: CPlayerWnd_CPlayerWnd (0x0042ed15) — same SidlScreenWnd ctor pattern

#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x0041acaf
CFeedbackWnd::CFeedbackWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("FeedbackWindow"), -1, 0)   // 0x005fceb4
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        UserName = (CLabel*)(CSidlScreenWnd*)GetChildItem(CXStr("FBKW_UserName"));   // 0x005fcea4
        FeedbackInput = (CEditWnd*)(CEditBaseWnd*)(CEditBaseWnd*)GetChildItem(CXStr("FBKW_FeedbackInput"));   // 0x005fce90
        CancelButton = (CButtonWnd*)GetChildItem(CXStr("FBKW_CancelButton"));   // 0x005fce7c
        SendButton = (CButtonWnd*)GetChildItem(CXStr("FBKW_SendButton"));   // 0x005fce6c
        ((CSidlScreenWnd*)UserName)->SetWindowTextA(CXStr(g_pCharInfo->Name));
        ((CEditBaseWnd*)FeedbackInput)->SetMaxChars(0x3ff); // 0x0040401c
        CFeedbackWnd::Deactivate();   // 0x0041add7 (qualified: the direct call)
    }
}
