// 0x00580dd0 CStmlWnd::CStmlWnd (Mac / MMOBUGS CStmlWnd(CXWnd*, unsigned int, CXRect))
// Constructor with parent CXWnd, 3 PagedArray sub-objects, 1 SmallList, SEH frame
// Source shape: the members built in a loop, as in CParamTextureInfo::CParamTextureInfo 0x005b2b80

#pragma optimize("t", on)

#include "CStmlWnd.h"
#include "CXWnd.h"   // the real base (was the stand-in CXWnd_st { pad, ctor, virtual dtor } + CXRect_st)

#include "ArrayClass2.h"

// the three paged arrays: the attested ArrayClass2<T> with the element types as the CStmlWnd dtor 0x00580f90 declares them
// Left on purpose (measured): this file names none of the three element types below outside their definitions, but
// deleting any one of them changes this function's code (they give CStmlWnd.h's paged arrays their element sizes and destructors).
struct SLinkInfo {   // the 0x10-byte element: destructor 0x005841e0 (??1SLinkInfo@@QAE@XZ)
    char pad[0x10];
    ~SLinkInfo();
};
struct stub_destroyStyledTextElementsArray {   // the 0x1c-byte element: destructor 0x00589460 (??1stub_destroyStyledTextElementsArray@@QAE@XZ)
    char pad[0x1c];
    ~stub_destroyStyledTextElementsArray();
};
struct stub_0x0058a1c0 {   // the 0x14-byte history element: destructor 0x0058a1c0 (??1stub_0x0058a1c0@@QAE@XZ)
    char pad[0x14];
    ~stub_0x0058a1c0();
};
// the class is the header's CStmlWnd (vtable 0x005ead00), its members and the small list's layout
// (SmallList_st) now in CStmlWnd.h; the small list's ctor is written inline here, as this file's local struct had it (was the
// local stand-in CStmlWnd_st with these members -- the paged arrays as the typedefs PA1_st / PA2_st / PA3_st -- whose own
// vtable ??_7CStmlWnd_st the ctor stored)
inline SmallList_st::SmallList_st() {
    int zero = 0;
    data = (STable*)zero;   // +0x0
    count = zero;         // +0x4
    alloc = zero;         // +0x8
    flag = 1;
}

// 0x00580dd0 CStmlWnd_CStmlWnd
CStmlWnd::CStmlWnd(CXWnd* parent, unsigned int u, CXRect rect)   // 0x00580dd0
    : CXWnd(parent, u, rect)   // 0x00570e20
{
    InitializeWindowVariables(); // 0x00582450
    Unknown178 = 0;
    PendingPage = 0;
    MaxLines = 0;
    HistoryIndex = -1;
    BaseOffset = 2;
}

