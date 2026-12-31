#include "CComboWnd.h"
#include "CXWnd.h"
#include "Interlocked.h"

extern "C" char g_0x0062ffe0;  // EmptyStringValue

#include "CXStr.h"

#include "CListWnd.h"




#include "CTextureFont.h"
// 0x005a1750 CComboWnd::InsertChoice (Mac, MMOBUGS; Zeal): adds a line to its list (CListWnd::AddString 0x005797a0) with the text
// (SetItemText 0x00579dc0), grows ListHeight by the font height up to MaxListHeight, and moves the list (MoveAndInvalidate 0x00573600)
#pragma optimize("t", on)
void CComboWnd::InsertChoice(CXStr str)   // 0x005a1750
{
    int idx = ListWnd->AddString(CXStr((const char*)&g_0x0062ffe0), TextColor, 0, 0); // 0x005797a0
    ListWnd->SetItemText(idx, 0, str); // 0x00579dc0

    int h = FontPointer->GetHeight();
    ListHeight += h;
    if (ListHeight > MaxListHeight) {
        ListHeight = MaxListHeight;
        ListWnd->WindowStyleFlags |= 1;
    }

    CXRect* r = &this->GetListRect();   // 0x005a16c0 (out-pointer form)
    ((CXWnd*)(ListWnd))->MoveAndInvalidate(*(CXRect*)&(*r)); // 0x00573600
}
#pragma optimize("", on)
