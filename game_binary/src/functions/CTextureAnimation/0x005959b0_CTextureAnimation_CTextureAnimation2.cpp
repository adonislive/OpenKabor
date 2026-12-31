
// 0x005959b0 CTextureAnimation::CTextureAnimation(CXStr) (Mac, MMOBUGS): as the default ctor 0x00595920, with the name from the argument.
// TexRect is zeroed through a local pointer (tp, below): that gives eqgame's order of the code around those stores.
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount

#include "CXStr.h"
#include "CXSize.h"

struct LastGroup_959b0 {   // TexRect (CXRect's left / top / right / bottom), zeroed bottom first
    int left, top, right, bottom;
    LastGroup_959b0() {
        bottom = 0;
        right = 0;
        top = 0;
        left = 0;
    }
};

// +0x08 the array member; the unwind (state 2) calls its destructor 0x00596590 with this + 8
struct TextureCell;   // the 0x30-byte cell (defined below)
struct StrArray_959b0 {   // Cells: ArrayClass<STextureAnimationFrame> with ArrayClass.h's field names
    TextureCell* data;          // +0x08
    int count;          // +0x0c
    int alloc;          // +0x10
    char flag;          // +0x14
    StrArray_959b0() : data(0), count(0), alloc(0), flag(1) {}
    ~StrArray_959b0();   // defined below with 0x00596590's own body (the original's unwind state 2 jumps there with this+8)
};

// LEFT ON PURPOSE (measured): this ctor keeps its own views of CTextureAnimation and the cells array (with CTextureAnimation.h's and ArrayClass.h's field names).
// Its unwind (state 2) must reach 0x00596590 under ??1StrArray_959b0, the copy Preload 0x00596530's link-steering item
// supplies after its main. On the real class the unwind names ArrayClass<STextureAnimationFrame>'s dtor: the link then keeps
// this object's copy after the ctor, and the cell dtor no longer folds onto 0x004043e4 (+0x10 B shift from 0x004043fc).
// Left on purpose: CTextureAnimation -- see the note above.
struct CTextureAnimation {
    CXStr Name;                 // +0x04 (CTextureAnimation.h's field names)
    StrArray_959b0 Cells;       // +0x08 (its valid flag +0x14)
    int TotalTime;              // +0x18
    int CurCell;                // +0x1C
    int LastTick;               // +0x20
    CXSize Size;                // +0x24
    char Paused, Cycle, Grid, Vertical;   // +0x2C
    int CellWidth;              // +0x30
    int CellHeight;             // +0x34
    int GridCell;               // +0x38
    LastGroup_959b0 TexRect;    // +0x3C
    CTextureAnimation(CXStr nameString);
    virtual ~CTextureAnimation();   // 0x00595ae0
};


#pragma optimize("t", on)
// Left on purpose: TextureCell is STextureAnimationFrame (CTextureAnimation.h, 0x30 bytes) under the names its
// out-of-line members are linked by -- ??1TextureCell 0x004043e4, ??_ETextureCell 0x0040424b (compiler_generated.txt). Its default
// ctor is STextureAnimationFrame::STextureAnimationFrame 0x004042d6; CTextureAnimation.h's class declares no dtor.
struct TextureCell {   // the 0x30-byte element: destructor 0x004043e4 (??1TextureCell@@QAE@XZ), as 0x00596590 declares it
    char pad[0x30];
    ~TextureCell();
};
// (placement): the array's dtor with 0x00596590's own body (the original's unwind state 2 jumps there with this+8),
// made under "t" as that definer
inline StrArray_959b0::~StrArray_959b0()   // 0x00596590
{
    TextureCell* d = data;
    delete[] d;   // ??_M 0x005c64b0 + ~TextureCell 0x004043e4 + operator delete 0x005c63b3
    data = 0;
    alloc = 0;
    count = 0;
}
CTextureAnimation::CTextureAnimation(CXStr nameString) : Name(), Cells(), Size(0, 0), TexRect()
{
    CurCell = 0;
    TotalTime = 0;
    LastTick = GetTickCount(); // 0x005e3118
    Paused = (char)0;
    Name = nameString;
    Cycle = 1;
    GridCell = -1;
    Grid = (char)0;
    Vertical = (char)0;
    CellWidth = 0;
    CellHeight = 0;
    LastGroup_959b0* tp = &TexRect;
    tp->left = 0;
    tp->top = 0;
    tp->right = 0;
    tp->bottom = 0;
}
#pragma optimize("", on)
