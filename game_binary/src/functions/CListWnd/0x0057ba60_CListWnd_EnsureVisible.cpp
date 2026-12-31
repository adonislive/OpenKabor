// 0x0057ba60 CListWnd::EnsureVisible (Mac, MMOBUGS EnsureVisible(int)): scrolls the row into view: VScrollPos moves up to the row's
// top, or down until its bottom fits the client height below the header; then CalculateFirstVisibleLine 0x0057ba10. Nothing for
// a row out of range, with no font, or while the list is hidden.
// Source shape: rect2 keeps its stores because its address is taken, as in CalculateVSBRange 0x0057b8f0

#include "CListWnd.h"
struct CXRect_EV { int left, top, right, bottom; };




#pragma optimize("t", on)
#include "CTextureFont.h"
// 0x0057ba60
void CListWnd::EnsureVisible(int itemIndex)
{
    if (itemIndex < 0) return;
    if (itemIndex >= Lines.count) return;
    if (FontPointer == 0) return;
    if (IsVisible == 0) return;

    CXRect_EV rect2;
    CXRect rect = GetClientRect();

    int rlv = *(volatile int*)&rect.left;
    int f = *(volatile int*)&(*(int*)&WindowStyleFlags);   // qualified on purpose (measured): the plain read and a separate pointer local both change the code
    int rtop = *(volatile int*)&rect.top;
    int rright = rect.right;
    int rbottom = rect.bottom;

    rlv++;
    rect2.left = rlv;
    int hdr = rtop;
    rect2.right = rright + ((int)(char*)&rect2 - (int)(char*)&rect2);

    if (f & 0x200000) {
        hdr = FontPointer->GetHeight() + rtop + 4;
    }
    int viewHeight = rbottom - hdr;

    int sumBefore = 0;
    int i = 0;
    if (itemIndex > 0) {
        do {
            sumBefore += GetItemHeight(i);
            i++;
        } while (i < itemIndex);
    }
    int total = GetItemHeight(itemIndex) + sumBefore;
    if (sumBefore < VScrollPos) {
        VScrollPos = sumBefore;
    }
    if (total > VScrollPos + viewHeight) {
        VScrollPos = total - viewHeight;
    }
    CalculateFirstVisibleLine();
}
#pragma optimize("", on)
