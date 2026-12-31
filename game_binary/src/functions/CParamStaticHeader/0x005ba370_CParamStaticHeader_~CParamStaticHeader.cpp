class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x005ba370 CParamStaticHeader::~CParamStaticHeader (Mac, MMOBUGS EQClasses.h:3504): empty; the compiler destroys SavedCursors, TextColor
// and TextReference, then the base parts
// Its base chain is the real CParamStaticScreenPiece.h (CParamScreenPiece / CParamRGB / CParamSize / CParamPoint / CParamClass /
// CParam), so the EH unwind calls the real dtors, whose copies here are the binary's; the +0x118 PagedArray stays the file's.
#include "CXMLData.h"
#include "CXMLSOMCursor.h"

// leaf 2D array @ +0x118 -- MEMBER with dtor. Written in the default state (it is always inlined, no copy of its own): its
// delete[] is the file's first of CXMLSOMCursor, so the compiler-generated ??_ECXMLSOMCursor is made here, in the binary's /Os
// form (75 B 0x00402143; made inside Reset under "t" it is 84 B).
// Left on purpose (measured): PagedArray is ArrayClass2<CXMLSOMCursor> (the saved cursor stack) in this file's own form; as ArrayClass2<CXMLSOMCursor> (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct PagedArray {
    int PageSize, PageMask, PageShift;
    CXMLSOMCursor** Pages;               // +0x0c (= +0x124)
    int Count;                           // +0x10 (= +0x128)
    int PageCount;                       // +0x14 (= +0x12c)
    char Valid;
    ~PagedArray() {
        int i = 0;
        if (PageCount > 0) {
            do {
                CXMLSOMCursor* elem = Pages[i];
                delete[] elem;   // ??_M 0x005c64b0 + ~CXMLSOMCursor 0x0040218e + operator delete 0x005c63b3 (the vector delete inlined here)
            } while (++i < PageCount);
        }
        CXMLSOMCursor** arr = Pages;
        ::operator delete(arr);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};

#pragma optimize("t", on)   // the real headers' inline dtors are made here, in the binary's /Ot form (as their ctor files)
#include "ArrayClass2.h"
// ArrayClass2<CXMLSOMCursor>::Reset 0x005922d0: the header's generic body as an explicit specialization (an ordinary inline
// function is made where it is written: here, under "t", the binary's 98 B; the generic template member is made at the end of
// the file instead)
template<> inline void ArrayClass2<CXMLSOMCursor>::Reset()
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];   // 0x00402143 ??_ECXMLSOMCursor
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
#include "CParamStaticScreenPiece.h"

// Left on purpose: this file keeps its own declaration of CParamStaticHeader: its saved cursors are the file's
// PagedArray (see its note). Member names as CParamStaticHeader.h.
struct CParamStaticHeader : CParamStaticScreenPiece {  // vtable 0x5eb9cc
    int        FrameTemplate;            // +0xe0
    CXStr      TextReference;            // +0xe4
    CParamRGB  TextColor;                // +0xe8
    PagedArray SavedCursors;             // +0x118 (member dtor)
    virtual ~CParamStaticHeader();
    virtual int  GetStreamSize();             // 0x005ba530 slot 1 (the vtable emitted here holds eqgame's overrides)
    virtual void ReadFromStream(CMemoryStream&);       // 0x005ba570 slot 2
    virtual void WriteToStream(CMemoryStream&);        // 0x005ba5c0 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);       // 0x005ba610 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);        // 0x005ba8a0 slot 5
};

// 0x005ba370
CParamStaticHeader::~CParamStaticHeader()
{
}

#pragma optimize("", on)
