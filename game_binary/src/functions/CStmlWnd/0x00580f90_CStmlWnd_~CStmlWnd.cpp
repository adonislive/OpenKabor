#include "ArrayContainer.h"
// 0x00580f90 CStmlWnd::~CStmlWnd (Mac / MMOBUGS)

//   -> the compiler's own ??_M + the element destructors through delete[] below
// Left on purpose (measured): this file names none of its three element types (SLinkInfo and
// stub_destroyStyledTextElementsArray here, stub_0x0058a1c0 below) outside their definitions, but deleting any one of them
// changes this function's code (they give CStmlWnd.h's paged arrays their element sizes and destructors).
struct SLinkInfo {   // the 0x10-byte element: destructor 0x005841e0 (??1SLinkInfo@@QAE@XZ)
    char pad[0x10];
    ~SLinkInfo();
};
struct STable {   // the 0x3c-byte element: destructor 0x00585c30 (??1g_0x00585c30_t@@QAE@XZ)   /* was the placeholder STable -- STable, as the 0x00585c30 / 0x00589bf0 labels name it */
    char pad[0x3c];
    ~STable();
};
struct stub_destroyStyledTextElementsArray {   // the 0x1c-byte element: destructor 0x00589460 (??1stub_destroyStyledTextElementsArray@@QAE@XZ)
    char pad[0x1c];
    ~stub_destroyStyledTextElementsArray();
};

#pragma optimize("t", on)


#include "CXWnd.h"


#include "CXStr.h"




#include "ArrayClass2.h"   // the three paged arrays are the attested ArrayClass2<T> (its inline ~ArrayClass2 -> Reset -> delete[] per page);
                             // VC6's per-site inline choice then matches the original: the history pages' delete[] CALLS the compiler-generated
                             // ??_Estub_0x0058a1c0 (0x0058a0e0, emitted by this file), the other two expand the iterator inline
struct stub_0x0058a1c0 { char pad[0x14]; ~stub_0x0058a1c0(); };   // the 0x14-byte history element: destructor 0x0058a1c0 (??1stub_0x0058a1c0@@QAE@XZ)
// the class is the header's CStmlWnd (vtable 0x005ead00), its members and the small list's layout
// (SmallList_st) now in CStmlWnd.h, included here where this file's local definitions were; the small list's dtor is written
// inline here, as this file's local struct had it (was the local stand-in CStmlWnd_st with these members -- the paged arrays as
// the typedefs PA1_st / PA2_st / PA3_st -- whose own vtable ??_7CStmlWnd_st the dtor stored)
#include "CStmlWnd.h"
inline SmallList_st::~SmallList_st() {
    STable* arr = data;
    delete[] arr;   // ??_M 0x005c64b0 + ~STable 0x00585c30 + operator delete 0x005c63b3
    data = 0;
    alloc = 0;
    count = 0;
}

// 0x00580f90 CStmlWnd_~CStmlWnd
CStmlWnd::~CStmlWnd()   // 0x00580f90
{
}

// (no trailing "#pragma optimize("", on)": the TU ends at /Ot, where VC6 emits the compiler-generated ??_E COMDAT -- its /Ot form is the original's 84 B; at /Os it is 75 B)
