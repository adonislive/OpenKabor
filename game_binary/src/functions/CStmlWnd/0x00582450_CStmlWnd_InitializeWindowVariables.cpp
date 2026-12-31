#include "CXStr.h"
// 0x00582450 CStmlWnd::InitializeWindowVariables (Mac / MMOBUGS); 301 bytes, /Os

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


void CStmlWnd::InitializeWindowVariables()   // 0x00582450
{
    int zero = 0;

    PressedElementId = -1;
    HoverElementId = -1;
    TextColor = -1;

    VScrollPos = 0;
    VScrollMax = 0;
    HScrollPos = 0;
    HScrollMax = 0;
    TotalHeight = 0;
    NeedsParse = 1;
    ParseWhenIdle = 0;
    BGColor = 0xff000000;
    LinkColor = 0xff00ffff;
    VLinkColor = 0xffff00ff;
    MLinkColor = 0xff0000ff;
    ALinkColor = 0xff000080;

    SetWindowTextA(CXStr());

    LinkElements.Reset();
    Tables.~SmallList_st();
}

#pragma optimize("", on)
