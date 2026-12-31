// 0x005a80c0 CLabel::CLabel (Mac, MMOBUGS)
#pragma optimize("t", on)

void* operator new(unsigned int size);   // 0x005c675d
void  operator delete(void* p);   // 0x005c63b3

#include "CLabel.h"

// 0x005a80c0
CLabel::CLabel(CXWnd* a, unsigned int b, CXRect rect, int p7) : CXWnd(a, b, rect)   // 0x00570e20; Mac's and MMOBUGS's types
{
    ArrayClass2_int* z = &RuntimeTypes;   // the window's runtime types (CXWnd +0xAC): a label adds 0x10
    int currentIndex = z->PageTable.Count;
    if (currentIndex >= 0) {
        int newCount = currentIndex + 1;
        if (z->Valid != 0 && newCount > 0) {
            int newPageCount = ((newCount - 1) >> z->PageShift) + 1;
            if (newPageCount > z->PageTable.PageCount) {
                int** newBuffer = (int**)::operator new(newPageCount * 4);   // 0x005c675d
                if (newBuffer == 0) {
                    z->Valid = 0;
                } else {
                    int pageIndex = 0;
                    if (z->PageTable.PageCount > 0) {
                        do {
                            pageIndex = pageIndex + 1;
                            newBuffer[pageIndex - 1] = (z->PageTable.Pages)[pageIndex - 1];
                        } while (pageIndex < z->PageTable.PageCount);
                    }
                    int curCount = z->PageTable.PageCount;
                    if (curCount < newPageCount) {
                        int** slot = newBuffer + curCount;
                        for (; curCount < newPageCount; curCount++, slot++) {
                            int* newBucket = (int*)::operator new(z->PageSize * 4);   // 0x005c675d
                            *slot = newBucket;
                            if (newBucket == 0) {
                                z->Valid = 0;
                                break;
                            }
                        }
                    }
                    if (z->Valid != 0) {
                        ::operator delete(z->PageTable.Pages);   // 0x005c63b3
                        z->PageTable.Pages = newBuffer;
                        z->PageTable.PageCount = newPageCount;
                    }
                }
            }
            if (z->Valid == 0) {
                int j = 0;
                if (0 < z->PageTable.PageCount) {
                    do {
                        ::operator delete(z->PageTable.Pages[j]);   // 0x005c63b3
                        j = j + 1;
                    } while (j < z->PageTable.PageCount);
                }
                ::operator delete(z->PageTable.Pages);   // 0x005c63b3
                z->PageTable.Pages = 0;
                z->PageTable.PageCount = 0;
                z->PageTable.Count = 0;
            }
        }
        if (z->Valid != 0) {
            z->PageTable.Count = currentIndex + 1;
        }
        if (z->Valid != 0) {
            z->PageTable.Pages[currentIndex >> z->PageShift][z->PageMask & currentIndex] = 0x10;
        }
    }
    NoWrap = 0;
    WindowStyleFlags |= 0x8400;
    AlignRight = 0;
    AlignCenter = 0;
    EQType = p7;
}
