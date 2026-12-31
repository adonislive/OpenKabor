#include "CComboWnd.h"
#include "CXStr.h"
// 0x005a1420 CComboWnd::CComboWnd (Mac, MMOBUGS)
// On the header class.
// The +0x108 CButtonDrawTemplate member is built in member order (its zeroing default ctor, EH state 2) after
// Unknown0FC / Unknown100 / Unknown104, before the compiler's vtable store -- the original emission order.

extern "C" int g_0x0062ffe0;

#pragma optimize("t", on)

#include "CListWnd.h"

#include "CTextureFont.h"
CComboWnd::CComboWnd(CXWnd* parentWnd, unsigned int windowId, CXRect rect, int listParam, CButtonDrawTemplate templateArg, CListWnd* listWndPtr)
    : CXWnd(parentWnd, windowId, rect), ListWnd(listWndPtr), MaxListHeight(listParam), ListHeight(FontPointer->GetHeight() / 2), ButtonTemplate(0)   // 0x00570e20; 0x005a4930
{
    ButtonTemplate = templateArg;
    if (ListWnd == 0) {
        ListWnd = new CListWnd(this, 0, GetListRect()); // 0x00578a60; 0x005a16c0
        ListWnd->SetDrawTemplate(DrawTemplate);
        ListWnd->AddColumn(CXStr((const char*)&g_0x0062ffe0), getWidthFromObject(), 0, 3); // 0x005a1620
    } else {
        ListWnd->ParentWnd = (CXWnd*)this;
    }
    CListWnd* lw = ListWnd;
    lw->WindowStyleFlags = 0xc0;
    ListWnd->WindowStyleFlags |= 0x110000;
    TextColor = -1;   // color
}

#pragma optimize("", on)
