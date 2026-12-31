// 0x00417785 CContextMenu::CContextMenu(CXWnd*, unsigned int, CXRect)
// 356B SEH (__EH_prolog) constructor — derives from CListWnd

#pragma optimize("s", on)


#include "CSidlManager.h"

#include "CXStr.h"
#include "CListWnd.h"

#include "CTextureFont.h"



// CListWnd parent class with virtual dtor — triggers SEH frame for partial-construction
// Virtual dtor places implicit vtable at offset 0 (no explicit field).

#include "CContextMenu.h"

// 0x00417785 CContextMenu_CContextMenu -- on the header class
CContextMenu::CContextMenu(int p1, int p2, CXRect rect)
    : CListWnd((CXWnd*)p1, p2, rect)   // 0x00578a60; the cast while CContextMenu's ctor takes int
{
    OwnerDraw = 0;
    RecalcHeights = 0;
    CurSel = -1;
    PressedLine = -1;
    SortColumn = -1;
    SortAscending = 1;
    Unknown128 = 0;

    int fh1 = FontPointer->GetHeight();
    WindowStyleFlags |= 0x40;
    HeaderHeight = fh1 + 4;
    TextColor = -1;
    HighlightColor = 0xffffff00;
    SelectedColor = 0xffff0000;
    HeaderTextColor = -1;

    DrawTemplate = (CXWndDrawTemplate*)(g_pSidlManager->FindDrawTemplate(CXStr("WDT_RoundedNoTitle"))); // 0x00809dbc; 0x0059b360; 0x005fcba4
    WindowStyleFlags &= ~0x400;
    FirstVisibleLine = 0;
    FixedHeight = 1;

    int fh2 = FontPointer->GetHeight();
    LineHeight = fh2;
    EditWnd = 0;

    AddColumn(CXStr("Check"), 10, 0, 3);   // 0x005fcb9c
    AddColumn(CXStr("Item"), rect.Width() - 0x14, 0, 3);   // 0x00579ff0; 0x004187e6; 0x005fcb94
    AddColumn(CXStr("SubMenu"), 10, 0, 3);   // 0x005fcb8c

    WindowStyleFlags |= 0x10000;
    SetZLayer(0x3e8);
    SeparatorCount = 0;
}

#pragma optimize("", on)
