#include "CXPoint.h"
#include "CXStr.h"
// 0x00586c00 CStmlWnd::CompleteParse (Mac, MMOBUGS CompleteParse()): empties the links and tables, parses Text (GetSTMLText 0x00414cad)
// into the lines in the client clip rect (ParseSTML 0x005826a0; nothing for a rect of 1 pixel or less) and takes its extent as TotalWidth /
// TotalHeight, sets the scroll ranges (0x005869c0, 0x00586a20), clears NeedsParse and tells the parent (WndNotification, slot 33, CXWnd's
// 0x00575470: message 13)

//   -> the compiler's own ??_M + the element destructors through delete[] below
struct SLinkInfo {   // the 0x10-byte element: destructor 0x005841e0 (??1SLinkInfo@@QAE@XZ)
    char pad[0x10];
    ~SLinkInfo();
};
struct STable {   // the 0x3c-byte element: destructor 0x00585c30 (??1g_0x00585c30_t@@QAE@XZ)   /* was the placeholder STable -- STable, as the 0x00585c30 / 0x00589bf0 labels name it */
    char pad[0x3c];
    ~STable();
};

#pragma optimize("ty", on)


// SmallList_st's layout is now CStmlWnd.h's (included here, after the pragma as before, where this
// file's local struct was); its dtor is written inline here, as the local struct had it
#include "CStmlWnd.h"
template<> inline void ArrayClass2<SLinkInfo>::Reset()   // LinkElements' Reset for this file: the generic loop with each page read into a local, as the original
{
    int i = 0;
    if (PageCount > 0) {
        do {
            SLinkInfo* page = Pages[i];
            delete[] page;   // ??_M 0x005c64b0 + ~SLinkInfo 0x005841e0 + operator delete 0x005c63b3
            i++;
        } while (i < PageCount);
    }
    SLinkInfo** pages = Pages;
    ::operator delete(pages);  // 0x005c63b3
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
inline SmallList_st::~SmallList_st() {
    STable* arr = data;
    delete[] arr;   // ??_M 0x005c64b0 + ~STable 0x00585c30 + operator delete 0x005c63b3
    data = 0;
    alloc = 0;
    count = 0;
}

// 0x00414cad GetSTMLText returns CXStr by value; the direct call builds it in place
struct RetStr { int field0; int field4; };   // 0x005826a0 definer's return type (its fields, as the definer declares them)
void CStmlWnd::CompleteParse()   // 0x00586c00
{
    int zero = 0;

    LinkElements.Reset();
    Tables.~SmallList_st();


    CXRect rect = GetClientClipRect(); // 0x00574c10

    int dw = rect.right - rect.left;
    if (dw > 1) {
        if (rect.bottom - rect.top > 1) {
            int parseFlags = WindowStyleFlags & 0x10000;
            RetStr pt = ParseSTML(GetSTMLText(), (ArrayClass2<STextLine>*)&StyledElements, rect, parseFlags);   // 0x005826a0 (direct, the definer's RetStr / CXRect); 0x00414cad
            TotalWidth = pt.field0;
            TotalHeight = pt.field4;
        } else {
            TotalWidth = zero;
            TotalHeight = zero;
        }
    } else {
        TotalWidth = zero;
        TotalHeight = zero;
    }

    CalculateVSBRange(TotalHeight); // 0x005869c0
    CalculateHSBRange(TotalWidth); // 0x00586a20
    NeedsParse = (char)zero;

    CXWnd* lw = ParentWnd;
    if (lw != 0) {
        lw->WndNotification(this, 13, 0);
    }
}

#pragma optimize("", on)
