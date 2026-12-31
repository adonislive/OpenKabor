// 0x0057d9e0 ArrayClass_StmlElement_57d9e0::resizeArrayBuffer, the stand-in for ArrayClass<SListWndColumn>'s growth AddColumn
// 0x0057a070 calls: when n passes the capacity, makes the column array n * 2 + 8 default columns (0x0057db60), copying the old
// columns, and frees the old one; on a failed allocation the array is emptied
// Source shape: the pad function first in the file keeps this function off the object's start, as in eqgame's file
extern "C" int g_ctx_pad_resizeArrayBuffer(int a, int b) { return a * b + 1; }   // 0x0057d9e0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

extern "C" {
}

#pragma optimize("t", on)

#include "CXStr.h"
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// the column (0x24 bytes) under the link name of the folded element dtor 0x005841e0 (??1SLinkInfo@@QAE@XZ): SListWndColumn.h's fields
struct SLinkInfo {
    int   Width;          // +0x00
    int   MinWidth;       // +0x04
    CXStr Text;           // +0x08
    int   Unknown0C;      // +0x0C
    int   Flags;          // +0x10
    int   Unknown14;      // +0x14
    int   HeaderTexture;  // +0x18
    int   SortTexture;    // +0x1C
    int   Unknown20;      // +0x20
    ~SLinkInfo();
};
struct CXStr_57d9e0 {
    int* rep;
    CXStr_57d9e0& operator=(const CXStr_57d9e0& o) { ((CXStr*)this)->operator=(*(CXStr*)&(o)); return *this; } // 0x00576140
};

struct StmlElement_57d9e0 {   // the column (SListWndColumn.h's fields) under the link names of its ctor 0x0057a1a0 / its dtor's fold as this file calls them
    int   Width;              // +0x00
    int   MinWidth;           // +0x04
    CXStr_57d9e0 Text;        // +0x08
    int   Unknown0C;          // +0x0C
    int   Flags;              // +0x10
    int   Unknown14;          // +0x14
    int   HeaderTexture;      // +0x18
    int   SortTexture;        // +0x1C
    int   Unknown20;          // +0x20

    StmlElement_57d9e0(CXStr text = CXStr(g_0x0062ffe0), int a = 0, int b = 0, int c = 0, int d = 3, int e = 0, int f = 0);   // 0x0057a1a0; all-default, so new[] passes the compiler's default-ctor closure (0x0057db60); 0x0062ffe0
    ~StmlElement_57d9e0();
};

// 0x005841e0's body inline here (the element dtor delete[] passes to ??_M), its out-of-line copy
// made where written (/Ot, as eqgame's); the ordinary definer SLinkInfo/0x005841e0 retired (its copy never folded with the
// fifteen pick-any element dtors of the same code)
inline SLinkInfo::~SLinkInfo()   // 0x005841e0
{
    // Text's ~CXStr runs inline here (0x00575dc0)
}

inline StmlElement_57d9e0::~StmlElement_57d9e0()   // = the element dtor 0x005841e0 (/Ot; the CXStr at +8) -- fold line
{
    if (Text.rep) ((CXStr*)&Text)->FreeRep((int)Text.rep);
    Text.rep = 0;
}

// Left on purpose: the definer -- 0x0057d9e0, the column-array resize (ArrayClass<SListWndColumn>), defined here on ArrayClass_StmlElement_57d9e0 under that link name (name_va.txt), which AddColumn 0x0057a070 calls.
struct ArrayClass_StmlElement_57d9e0 {
    StmlElement_57d9e0* data;   // +0x00 (ArrayClass.h's fields)
    int count;                  // +0x04
    int alloc;                  // +0x08
    char flag;                  // +0x0C

    void resizeArrayBuffer(int n);   // 0x0057d9e0
};

void ArrayClass_StmlElement_57d9e0::resizeArrayBuffer(int n)   // 0x0057d9e0
{
    if (n != 0 && (n > this->alloc || this->data == 0)) {
        StmlElement_57d9e0* newData = new StmlElement_57d9e0[n * 2 + 8];

        if (newData != 0) {
            if (this->data != 0 && this->count > 0) {
                int i = 0;
                do {
                    newData[i] = this->data[i];
                    i++;
                } while (i < this->count);
            }

            StmlElement_57d9e0* firstElement = this->data;
            delete[] (SLinkInfo*)firstElement;   // ??_M 0x005c64b0 + ~SLinkInfo 0x005841e0 + operator delete 0x005c63b3 (the cast names the definer's destructor; the class's own ~StmlElement_57d9e0 has no definer: 0x005841e0 is the fold of two element classes)
            this->data = newData;
            this->alloc = n * 2 + 8;
        } else {
            StmlElement_57d9e0* oldData = this->data;
            delete[] (SLinkInfo*)oldData;   // ??_M 0x005c64b0 + ~SLinkInfo 0x005841e0 + operator delete 0x005c63b3 (the cast names the definer's destructor; the class's own ~StmlElement_57d9e0 has no definer: 0x005841e0 is the fold of two element classes)
            this->data = 0;
            this->alloc = 0;
            this->flag = 0;
        }
    }
}

#pragma optimize("", on)
