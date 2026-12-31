#include "CTextureFont.h"
// 0x0057b8f0 CListWnd::CalculateVSBRange (Mac, MMOBUGS CalculateVSBRange()): the vertical scroll range. When the lines' total
// height (GetItemHeight 0x0057b6d0) fits the client height below the header, VScrollPos and VScrollMax are 0; else VScrollMax is
// the overflow and VScrollPos is held to it. Then CalculateFirstVisibleLine 0x0057ba10.
// Source shape: rect2 keeps its stores because its address is taken (rlv + (&rect2 - &rect2) adds 0), as eqgame keeps them

#include "CListWnd.h"
#include "ArrayClass2.h"   // the real ArrayClass2<int>
#pragma optimize("t", on)

struct CXRect_CV { int left, top, right, bottom; };





// 0x0057b8f0
void CListWnd::CalculateVSBRange() {
    CXRect_CV rect2;
    ArrayClass2<int> ba;   // the real ArrayClass2<int> (ArrayClass2.h) -- its dtor copy is the binary's 0x00580b70

    CXRect rect = GetClientRect();
    int rlv = *(volatile int*)&rect.left;
    int rrv = rect.right;
    int contentTop = rect.top;
    rlv++;
    rect.left = rlv;
    rect2.left = rlv + ((int)(char*)&rect2 - (int)(char*)&rect2);
    int f = (int)WindowStyleFlags;
    rect2.right = rrv;

    if (f & 0x200000) {
        contentTop += FontPointer->GetHeight() + 4;
    }

    int totalHeight = 0;
    for (int i = 0; i < Lines.count; i++) {
        totalHeight += GetItemHeight(i);
    }

    int outVal;
    if (totalHeight < rect.bottom - contentTop) {
        outVal = 0;
        (int)VScrollPos = outVal;
        (int)VScrollMax = outVal;
    } else {
        int ec = VScrollPos;
        int t = totalHeight - rect.bottom;
        outVal = t + contentTop;
        (int)VScrollMax = outVal;
        if (ec > outVal) (int)VScrollPos = outVal;
    }

    CalculateFirstVisibleLine();
}

// the file ends under "t", so the ~ArrayClass2<int> copy instantiated at its end takes the binary's form
