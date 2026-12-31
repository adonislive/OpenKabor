#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005a1ed0 CEditWnd::CEditWnd (Mac, MMOBUGS)
// CEditWnd : CEditBaseWnd : CXWnd. CEditBaseWnd's ctor is inline (CEditBaseWnd.h); its InputText and LinkText[10] chain to ~CXWnd,
// CEditWnd's AcceptedChars and LineBreaks (ArrayClass2<int>, its init loop the inline ctor) are the later unwind states.
#pragma optimize("t", on)

void* operator new(unsigned int size);   // 0x005c675d
void  operator delete(void* p);   // 0x005c63b3

#include "CEditWnd.h"

// 0x005a1ed0
CEditWnd::CEditWnd(CXWnd* parent, unsigned int id, CXRect rect, unsigned int flags)
    : CEditBaseWnd(parent, id, rect)
{
    // (the compiler's vptr store, ??_7CEditWnd 0x005eb34c, was the raw number 0x5eb34cu)
    ArrayClass2_int* a = &RuntimeTypes;   // the window's runtime types (CXWnd +0xAC): an edit box adds 2
    int currentIndex = a->PageTable.Count;
    if (currentIndex >= 0) {
        int newCount = currentIndex + 1;
        if (a->Valid != 0 && newCount > 0) {
            int newPageCount = ((newCount - 1) >> a->PageShift) + 1;
            if (newPageCount > a->PageTable.PageCount) {
                int** newBuffer = (int**)::operator new(newPageCount * 4);   // 0x005c675d
                if (newBuffer == 0) {
                    a->Valid = 0;
                } else {
                    int pageIndex = 0;
                    if (a->PageTable.PageCount > 0) {
                        do {
                            pageIndex = pageIndex + 1;
                            newBuffer[pageIndex - 1] = (a->PageTable.Pages)[pageIndex - 1];
                        } while (pageIndex < a->PageTable.PageCount);
                    }
                    int curCount = a->PageTable.PageCount;
                    if (curCount < newPageCount) {
                        int** slot = newBuffer + curCount;
                        for (; curCount < newPageCount; curCount++, slot++) {
                            int* newBucket = (int*)::operator new(a->PageSize * 4);   // 0x005c675d
                            *slot = newBucket;
                            if (newBucket == 0) {
                                a->Valid = 0;
                                break;
                            }
                        }
                    }
                    if (a->Valid != 0) {
                        ::operator delete(a->PageTable.Pages);   // 0x005c63b3
                        a->PageTable.Pages = newBuffer;
                        a->PageTable.PageCount = newPageCount;
                    }
                }
            }
            if (a->Valid == 0) {
                int j = 0;
                if (0 < a->PageTable.PageCount) {
                    do {
                        ::operator delete(a->PageTable.Pages[j]);   // 0x005c63b3
                        j = j + 1;
                    } while (j < a->PageTable.PageCount);
                }
                ::operator delete(a->PageTable.Pages);   // 0x005c63b3
                a->PageTable.Pages = 0;
                a->PageTable.PageCount = 0;
                a->PageTable.Count = 0;
            }
        }
        if (a->Valid != 0) {
            a->PageTable.Count = currentIndex + 1;
        }
        if (a->Valid != 0) {
            a->PageTable.Pages[currentIndex >> a->PageShift][a->PageMask & currentIndex] = 2;
        }
    }
    Caret_Start = 0;
    Caret_End = 0;
    WindowStyleFlags = WindowStyleFlags | flags | 0x80000;
    MouseInsideFlag = 0;
    SelRevFlag = 1;
    ScrollToEnd = 1;
    Editable = 1;
    FilterMode = 0;
    Text.SetEncoding(1);
    InputText.SetEncoding(1);
}
