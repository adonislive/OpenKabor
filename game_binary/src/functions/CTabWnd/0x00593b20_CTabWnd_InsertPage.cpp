#include "CXSize.h"
#include "CXWnd.h"
#include "CPageWnd.h"
#include "CTAFrameDraw.h"
#include "CTextureAnimation.h"
struct DynArr_d6e0 { void ResizeDynamicArray(int requiredSize); };   // 0x0059d6e0 (the page array's Assure: its definer still carries this name)
// 0x00593b20 CTabWnd::InsertPage (Mac, MMOBUGS InsertPage(CPageWnd*, int)): a child page that is not a tab yet (GetPageFromTabIndex
// 0x00593ec0) gets its style bits (0xa04 cleared, 0x80 set) and goes into Pages at index (appended when index < 0, later pages moved up;
// the array grows by 0x0059d6e0); a tab icon taller than TabHeight raises it to the icon's height plus the tab border's piece 1; then
// UpdatePage 0x00593e20, and the first page becomes current when there was none (SetPage 0x00593a10)

#pragma optimize("t", on)
#include "CTabWnd.h"
void CTabWnd::InsertPage(CPageWnd* page, int index)   // 0x00593b20
{
    if (page == 0 || (void*)page->ParentWnd != this)
        return;

    int n = GetNumTabs(); // 0x00593740
    for (int i = 0; i < n; i++) {
        if (page == GetPageFromTabIndex(i)) // 0x00593ec0
            return;
    }

    page->WindowStyleFlags = (page->WindowStyleFlags & 0xfffff5fb) | 0x80;

    n = index;
    if (n < 0) {
        GetNumTabs(); // 0x00593740
        ArrayClass<CPageWnd*>* arr = &Pages;
        int count = arr->count;
        if (count >= 0) {
            int newCount = count + 1;
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(newCount);   // 0x0059d6e0
            if (arr->data) arr->count = newCount;
            if (arr->data) arr->data[count] = page;
        }
    } else {
        ArrayClass<CPageWnd*>* arr = &Pages;
        if (n >= arr->count) {
            int newCount = n + 1;
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(newCount);   // 0x0059d6e0
            if (arr->data) arr->count = newCount;
            if (arr->data) arr->data[n] = page;
        } else {
            ((DynArr_d6e0*)(arr))->ResizeDynamicArray(arr->count + 1);   // 0x0059d6e0
            if (arr->data) {
                for (int j = arr->count; j > n; j--)
                    arr->data[j] = arr->data[j - 1];
                arr->data[n] = page;
                arr->count = arr->count + 1;
            }
        }
    }

    CTextureAnimation* icon = page->TabIcon;
    if (icon != 0) {
        CXSize sz = icon->Size;
        if (sz.cy > TabHeight) {
            sz = icon->Size;
            CXSize sz2 = TabBorderTemplate->Pieces[1]->Size;
            TabHeight = sz2.cy + sz.cy;
        }
    }

    UpdatePage(); // 0x00593e20
    if (CurrentPage == -1)
        SetPage(0, false); // 0x00593a10 (false picks SetPage(int, bool) over SetPage(CPageWnd*, bool) 0x00593ad0: 0 is also a null pointer)
}
#pragma optimize("", on)
