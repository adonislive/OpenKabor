#include "CListWnd.h"
#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)
// 0x0057d6c0 ArrayClass<SListWndLine>::Assure(int) (Mac), written on the stand-in ArrayClass_SListWndLine: when newSize passes the
// capacity, makes the line array newSize * 2 + 8 lines, copying the old lines (each line's operator=), and frees the old one; on a
// failed allocation the array is emptied

#pragma optimize("t", on)

struct SListWndCell { ~SListWndCell();   /* declared -- its definer is 0x00579950 (??1SListWndCell@@QAE@XZ); implicit, it would emit a local copy */
    int   TextureAnimation;   // +0x00 (SListWndLine.h's names)
    CXStr Text;               // +0x04
    int   Color;              // +0x08
    SListWndCell* CopyFrom(SListWndCell* src);   // 0x0057d510
};

// Left on purpose: CListItemArray is a line's cell array (ArrayClass<SListWndCell>) in this file's local SListWndLine copy; its resize 0x0057d0f0 is still defined on it (name_va.txt).
class CListItemArray {
public:
    SListWndCell* data;   // +0x00 (ArrayClass.h's fields)
    int count;            // +0x04
    int alloc;            // +0x08
    char flag;            // +0x0C valid (the line ctor 0x00589440 sets 1)
    void ResizeItemArray(int count);   // 0x0057d0f0
};

// Left on purpose: a local SListWndLine with SListWndLine.h's field names: this copy declares the line's ctor, dtor and operator=;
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

class stub_copyitem { public:
 stub_copyitem* CopyFrom(stub_copyitem* src); };   // 0x0057d510; definer's declaration (?CopyFrom@stub_copyitem@@QAEPAV1@PAV1@@Z)
inline SListWndLine& SListWndLine::operator=(const SListWndLine& src)
{
    if (this != &src) {
        // inline-budget weight (measured): 32 self-stores make this delete[] a CALL of the compiler-generated ??_ESListWndCell (0x0057d4b0) as in the original (24: inline; 48: no)
        Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count; Cells.count = Cells.count;
        delete[] Cells.data;
        Cells.data = 0;
        Cells.alloc = 0;
        Cells.count = 0;
        if (src.Cells.count != 0) {
            Cells.ResizeItemArray(src.Cells.count);   // 0x0057d0f0
            if (Cells.data != 0) {
                for (int j = 0; j < src.Cells.count; j++) {
                    SListWndCell* s = &src.Cells.data[j];
                    ((stub_copyitem*)(&Cells.data[j]))->CopyFrom((stub_copyitem*)(s));   // 0x0057d510
                }
            }
            Cells.count = src.Cells.count;
        }
    }
    Data = src.Data;
    Height = src.Height;
    Selected = src.Selected;
    Enabled = src.Enabled;
    return *this;
}

// Left on purpose: the definer -- 0x0057d6c0, ArrayClass<SListWndLine>::Assure (Mac), defined here on ArrayClass_SListWndLine under that link name (name_va.txt; ArrayClass/0x0057d6c0): this file and its callers use local SListWndLine copies (their own operator=, ctor and dtor forms), which ArrayClass.h's template cannot declare per file.
class ArrayClass_SListWndLine {
public:
    SListWndLine* data;   // +0x00 (ArrayClass.h's fields)
    int count;            // +0x04
    int alloc;            // +0x08
    char flag;            // +0x0C
    void Assure(int newSize);
};

extern "C" void g_ctx_pad_ArrayClass_SListWndLine_Assure(void) { }   // 0x0057d6c0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

// 0x0057d6c0
void ArrayClass_SListWndLine::Assure(int newSize)
{
    if (newSize != 0 && (newSize > alloc || data == 0)) {
        int allocatedCapacity = newSize * 2 + 8;
        SListWndLine* newArray = new SListWndLine[allocatedCapacity];
        if (newArray != 0) {
            if (data != 0) {
                for (int i = 0; i < count; i++) {
                    newArray[i] = data[i];
                }
            }
            delete[] data;
            alloc = allocatedCapacity;
            data = newArray;
        } else {
            delete[] data;
            data = 0;
            alloc = 0;
            flag = 0;
        }
    }
}


#pragma optimize("", on)
