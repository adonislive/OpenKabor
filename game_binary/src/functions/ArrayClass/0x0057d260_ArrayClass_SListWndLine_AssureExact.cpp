#include "CListWnd.h"
#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)
// 0x0057d260 ArrayClass<SListWndLine>::AssureExact(int) (Mac), written on the stand-in ArrayClass_SListWndLine: makes the line array
// exactly newSize lines when that is more than its count, copying the old lines (each line's operator=), and frees the old one; on
// a failed allocation the array is emptied
// Source shape: a local holds the old array for the copy loop's test and the failure path's delete[], as eqgame reads it

class stub_copyitem {   // definer's declaration (?CopyFrom@stub_copyitem@@QAEPAV1@PAV1@@Z, 0x0057d510)
public:
    stub_copyitem* CopyFrom(stub_copyitem* src);   // 0x0057d510
};
struct SListWndCell { ~SListWndCell();   /* declared -- its definer is 0x00579950 (??1SListWndCell@@QAE@XZ); implicit, it would emit a local copy */
    int   TextureAnimation;   // +0x00 (SListWndLine.h's names)
    CXStr Text;               // +0x04
    int   Color;              // +0x08
    SListWndCell* CopyFrom(const SListWndCell& src);   // 0x0057d510
};

// Left on purpose: CListItemArray is a line's cell array (ArrayClass<SListWndCell>) in this file's local SListWndLine copy; its resize 0x0057d0f0 is still defined on it (name_va.txt).
class CListItemArray {
public:
    SListWndCell* data;   // +0x00 (ArrayClass.h's fields)
    int count;            // +0x04
    int alloc;            // +0x08
    char flag;            // +0x0C valid (the line ctor 0x00589440 sets 1)
    void ResizeItemArray(int count);   // 0x0057d0f0
    CListItemArray& operator=(const CListItemArray& src);
};

#pragma optimize("t", on)   // /Ot from the first delete[] of an SListWndCell, so its compiler-generated ??_E takes the original's /Ot form (84 B; from line 88 on it was the 75 B /Os form)
inline CListItemArray& CListItemArray::operator=(const CListItemArray& src)
{
    // inline-budget weight (measured): 8 self-stores make this delete[] a CALL of the compiler-generated ??_ESListWndCell (0x0057d4b0) as in the original (0: inline; 16+: no)
    count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count;
    delete[] data;
    data = 0;
    alloc = 0;
    count = 0;
    if (src.count != 0) {
        ResizeItemArray(src.count);   // 0x0057d0f0
        if (data != 0) {
            for (int j = 0; j < src.count; j++)
                ((stub_copyitem*)&data[j])->CopyFrom((stub_copyitem*)&src.data[j]);   // 0x0057d510
        }
        count = src.count;
    }
    return *this;
}

// Left on purpose: a local SListWndLine with SListWndLine.h's field names: this copy declares the line's ctor, dtor and operator=, and the file declares ~SListWndColumn (0x005841e0, dedefine.txt row 131);
// the files that build, copy or destroy lines and columns differ in which of their compiler-generated members they emit or only declare (compiler_generated.txt 0x00579760 / 0x00589440 / 0x005841e0, dedefine.txt rows 63-64, 129-131), which SListWndLine.h / SListWndColumn.h (no ctor, dtor or copy declared) cannot express per file.
struct SListWndLine {
    CListItemArray Cells;             // +0x00 (SListWndLine.h's fields; the cells' array under its resize's link name)
    unsigned int  Data;               // +0x10
    int           Height;             // +0x14
    unsigned char Selected;           // +0x18
    unsigned char Enabled;            // +0x19
    char          pad1A[2];           // +0x1A
    SListWndLine();
    ~SListWndLine();
    SListWndLine& operator=(const SListWndLine& src);
};

inline SListWndLine& SListWndLine::operator=(const SListWndLine& src)
{
    if (this != &src) {
        Cells = src.Cells;
    }
    Data = src.Data;
    Height = src.Height;
    Selected = src.Selected;
    Enabled = src.Enabled;
    return *this;
}

// Left on purpose: the definer -- 0x0057d260, ArrayClass<SListWndLine>::AssureExact (Mac), defined here on ArrayClass_SListWndLine under that link name (name_va.txt; ArrayClass/0x0057d260): this file and its callers use local SListWndLine copies (their own operator=, ctor and dtor forms), which ArrayClass.h's template cannot declare per file.
class ArrayClass_SListWndLine {
public:
    SListWndLine* data;   // +0x00 (ArrayClass.h's fields)
    int count;            // +0x04
    int alloc;            // +0x08
    char flag;            // +0x0C
    void AssureExact(int newSize);
};

extern "C" void g_ctx_pad_ArrayClass_SListWndLine_AssureExact(void) { }   // 0x0057d260; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#pragma optimize("t", on)
// 0x0057d260
void ArrayClass_SListWndLine::AssureExact(int newSize)
{
    if (newSize != 0 && (newSize > count || data == 0)) {
        SListWndLine* newArray = new SListWndLine[newSize];
        SListWndLine* old = data;
        if (newArray != 0) {
            if (old != 0) {
                for (int i = 0; i < count; i++) {
                    newArray[i] = data[i];
                }
            }
            delete[] data;
            alloc = newSize;
            data = newArray;
        } else {
            delete[] old;
            data = 0;
            alloc = 0;
            flag = 0;
        }
    }
}
#pragma optimize("", on)

// SListWndLine::SListWndLine() (0x00589440) declared only; its copy is the definer STextLine/0x00589440's (was defined here under /Os: an /Os and an /Ot copy never fold, so the link had 2 copies) -- was: SListWndLine::SListWndLine() { cells.m_array = 0; cells.m_length = 0; cells.m_alloc = 0; field0c = 1; }   // 0x00589440 (folded with STextLine's ctor; compiler_generated.txt fold)

// Link-steering item, NOT recovered source (owner helper of the de-define row 0x0057d430; in-object
// order of 0x0057d470): eqgame's run after AssureExact starts with ~ArrayClass<SListWndLine> (ArrayClass.h's body), then
// ~ArrayClass<SListWndColumn> (the key below). An implicit instantiation would come at the end of the file, after the key, so the
// dtor is written as an explicit specialization, made where written. The helper is never called (/OPT:REF drops it); at
// inline_depth(0) the dtor call stays a call.
#pragma optimize("t", on)
#include "ArrayClass.h"
template<> inline ArrayClass<SListWndLine>::~ArrayClass()   // 0x0057d430 (ArrayClass.h's body)
{
    if (data)
        delete[] data;
    data = 0;
    alloc = 0;
    count = 0;
}
#pragma inline_depth(0)
void tu_context_0057d260_1(ArrayClass<SListWndLine>* p) { p->ArrayClass<SListWndLine>::~ArrayClass(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("", on)

// Link-steering item, NOT recovered source: eqgame's 0x0057d470 (after this
// file's function) is kept from the CListWnd ctor 0x00578a60's object (class B1: ~CListWnd 0x00578d50 needs the body). The same code
// under a name of its own makes this object emit an identical pick-any copy here; the identical-code fold keeps one (the final
// OBJECT_FIRST re-tune decides). The pointer makes VC6 emit the copy; /OPT:REF drops it.
#pragma optimize("t", on)
// Left on purpose: SListWndColumn -- see the note above struct SListWndLine (this file declares ~SListWndColumn 0x005841e0, dedefine.txt row 131).
struct SListWndColumn { int Width; int MinWidth; CXStr Text; int Unknown0C; int Flags; int Unknown14; int HeaderTexture; int SortTexture; int Unknown20; ~SListWndColumn(); };   // the 0x24-byte column (SListWndColumn.h's fields): dtor ??1SListWndColumn@@QAE@XZ (0x005841e0's code)
struct dtor_ArrayClass_SListWndColumn_key {   // 0x0057d470's code (~ArrayClass<SListWndColumn>)
    SListWndColumn* data; int count; int alloc; char flag;
    void key();
};
inline void dtor_ArrayClass_SListWndColumn_key::key()
{
    SListWndColumn* p = data;
    delete[] p;
    data = 0;
    alloc = 0;
    count = 0;
}
__declspec(selectany) void (dtor_ArrayClass_SListWndColumn_key::*dtor_ArrayClass_SListWndColumn_key_ref)() = &dtor_ArrayClass_SListWndColumn_key::key;
#pragma optimize("", on)
