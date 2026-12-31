#include "CListWnd.h"
#include "CComboWnd.h"
#include "CVideoModesWnd.h"
// 0x0043b198 CVideoModesWnd::CVideoModesWnd
// __thiscall, RET 4 (1 stack param = parent), returns this in EAX
// SEH __EH_prolog (cookie 0x5d9cac), vtable @ 0x5e7584
// Twin: CTradeWnd_CTradeWnd, CLootWnd_CLootWnd, CFeedbackWnd_CFeedbackWnd



#include "CXStr.h"



#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x0043b198
CVideoModesWnd::CVideoModesWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("VideoModesWindow")), Activated(0)   // m_active in the init list: eqgame stores it before the vptr; 0x005fea0c
{
    // (the compiler's vptr store, ??_7CVideoModesWnd 0x005e7584; was the raw number *(int*)this = 0x5e7584)

    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        VideoResolutionsList = (CListWnd*)GetChildItem(CXStr("VIDW_VideoResolutionsList"));   // 0x005fe9f0
        if (VideoResolutionsList) {
            VideoResolutionsList->WindowStyleFlags &= ~0x200000;
            VideoResolutionsList->SetColors(-1, 0xffffff00, 0xff808080);
            VideoResolutionsList->AddColumn(CXStr("Resolution"), 0xc8, 0, 3);   // 0x005fe9e4
        }
        RefreshRateCombobox = (CComboWnd*)GetChildItem(CXStr("VIDW_RefreshRateCombobox"));   // 0x005fe9c8
        BitDepthCombobox = (CComboWnd*)GetChildItem(CXStr("VIDW_BitDepthCombobox"));   // 0x005fe9b0
        if (RefreshRateCombobox) {
            RefreshRateCombobox->SetColors(-1, 0xffffff00, 0xff808080);
        }
        if (BitDepthCombobox) {
            BitDepthCombobox->SetColors(-1, 0xffffff00, 0xff808080);
        }
        AcceptButton = (CButtonWnd*)GetChildItem(CXStr("VIDW_AcceptButton"));   // 0x005fe99c
        Init();
    }
}
