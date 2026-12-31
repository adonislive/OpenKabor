// 0x005934f0 CTabWnd::CTabWnd (Mac, MMOBUGS CTabWnd(CXWnd*, unsigned int, CXRect, CTabBoxTemplate*)): the CXWnd base (0x00570e20),
// runtime type 5 added, style bit 0x400, the tab and page border templates from the template, no current page, TabHeight the font
// height + 8 (Zeal writes 22 over that 8 at 0x005935F6, ui_skin.cpp:177-179), a page window made for each of the template's pages
// (CSidlManager::CreateXWndFromTemplate 0x0059bc40) and inserted (InsertPage 0x00593b20), then UpdatePage 0x00593e20
#include "CXWnd.h"        // before the pragma: CXWnd's inline virtuals (this file emits CTabWnd's vtable) take their /Os forms
#pragma optimize("t", on)
#include "ArrayClass.h"   // after the pragma: ArrayClass's dtor copy (the unwind's 0x005705e0) is made under "t"
#include "CTabWnd.h"


#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
#include "CTextureFont.h"


#include "CSidlManager.h"
#include "CTabBoxTemplate.h"   // Pages / TabBorderTemplate / PageBorderTemplate

// 0x005934f0
CTabWnd::CTabWnd(CXWnd* parent, unsigned int u, CXRect rect, CTabBoxTemplate* tbt)   // 0x005934f0
    : CXWnd(parent, u, rect)   // 0x00570e20
{
    ArrayClass2_int* arr = &RuntimeTypes;   // the window's runtime types: a tab box adds 5
    int n = arr->PageTable.Count;
    if (n >= 0) {
        int newCount = n + 1;
        ((ArrayClass2<int>*)arr)->Assure(newCount);   // 0x005706f0
        if (arr->Valid) {
            arr->PageTable.Count = newCount;
        }
        if (arr->Valid) {
            arr->PageTable.Pages[n >> arr->PageShift][arr->PageMask & n] = 5;
        }
    }

    WindowStyleFlags |= 0x400;
    TabBorderTemplate = tbt->TabBorderTemplate;
    PageBorderTemplate = tbt->PageBorderTemplate;
    CurrentPage = -1;
    int h = FontPointer->GetHeight();
    TabHeight = h + 8;

    int count = tbt->Pages.count;
    int i = 0;
    if (count > 0) {
        do {
            CScreenPieceTemplate* page = tbt->Pages[i];   // ArrayClass's bounds-checked operator[]
            CXWnd* w = g_pSidlManager->CreateXWndFromTemplate(this, (CControlTemplate*)page);   // 0x00809dbc; 0x0059bc40
            InsertPage((CPageWnd*)w, -1); // 0x00593b20
            i++;
        } while (i < count);
    }
    UpdatePage(); // 0x00593e20
}
// no "#pragma optimize("", on)" here: VC6 instantiates ArrayClass<CPageWnd*>'s dtor at the end of the file, and it must be made under "t"
