// 0x00595d40 CTextureAnimation::AddFrame(CUITexturePiece, unsigned int, CXPoint) (Mac, MMOBUGS; our earlier name: AddTextureCell), its
// piece on the stand-in CellCore (the note below): clamps the duration to 1..10000, grows Size to the piece's,
// appends the frame (Cells' Assure 0x005965d0) and adds its duration to TotalTime; returns the new frame's index

#include "CXStr.h"
// (placement): "t" now from after TextureCell, so CellCore's dtor is
// made in the default state: their copies are the binary's 0x004043e4 (and [esi],0)

struct CTexInfo { int x1, y1, x2, y2; };

// Left on purpose: CellCore is CUITexturePiece (CUITextureInfo.h, 0x24 bytes) as AddFrame's by-value
// parameter: CTextureAnimation.h declares AddFrame(CellCore, unsigned int, CXPoint), its link name carries the type
// (name_va.txt 0x00595d40), and its copy ctor 0x00595a70 is linked as ??0CellCore@@QAE@ABU0@@Z; CUITexturePiece's copy is implicit.
struct CellCore {                          // 0x24 bytes
    char type;
    CXStr texName;
    int f08, f0C, f10;
    CTexInfo info;
    CellCore(const CellCore& src);   // 0x00595a70 copy ctor (out-of-line)
    // Left on purpose (measured): the 27 reads below are dead (the optimizer drops them) but count toward VC6's
    // inline budget: with them the temporary CellCore's name is destroyed by a call of ~CXStr, as eqgame does; with an empty
    // body ~CXStr is expanded inline instead and this function's code is 0x10 bytes longer (0 of 4).
    ~CellCore() { (void)(((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15] + ((char*)this)[16] + ((char*)this)[17] + ((char*)this)[18] + ((char*)this)[19] + ((char*)this)[20] + ((char*)this)[21] + ((char*)this)[22] + ((char*)this)[23] + ((char*)this)[24] + ((char*)this)[25] + ((char*)this)[26]); }
};

struct CellRect {
    int a, b;
};

// Left on purpose: TextureCell is STextureAnimationFrame (CTextureAnimation.h, 0x30 bytes) under the names its
// out-of-line members are linked by -- ??1TextureCell 0x004043e4, ??_ETextureCell 0x0040424b (compiler_generated.txt). Its default
// ctor is STextureAnimationFrame::STextureAnimationFrame 0x004042d6; CTextureAnimation.h's class declares no dtor.
struct TextureCell {                        // 0x30 bytes
    char core[0x24];   // the CellCore at +0, held raw: the dtor below frees its name (+4) itself
    unsigned int duration;
    CellRect rect;
    TextureCell(CellCore c, unsigned int dur, int cp2, int cp3);   // 0x00595ee0
    void Assign(const TextureCell& o);                             // inline (below): the frame copy, its temporary piece destroyed inside
    ~TextureCell() { ((CXStr*)(core + 4))->~CXStr(); }   // explicit, default state: its copy is the binary's 0x004043e4
};

#pragma optimize("t", on)
#include "CTextureAnimation.h"   // the real class (object-equal)

struct stub_cr { void CopyFrom(stub_cr* dest, int newA, int newB); };   // 0x00573710; definer's declaration (?CopyFrom@stub_cr@@QAEXPAU1@HH@Z)
inline void TextureCell::Assign(const TextureCell& o)
{
    duration = o.duration;
    CellRect scratch;
    ((stub_cr*)(&rect))->CopyFrom((stub_cr*)(&scratch), o.rect.a, o.rect.b);   // 0x00573710
    ((CUITexturePiece*)this)->operator=(*(const CUITexturePiece*)&CellCore(*(const CellCore*)o.core));   // 0x004043fc
}
// 0x00595d40
int CTextureAnimation::AddFrame(CellCore core, unsigned int duration, CXPoint hotspot)
{
    if (duration > 10000) {
        duration = 10000;
    } else if (duration < 1) {
        duration = 1;
    }

    TextureCell tempCell(core, duration, hotspot.x, hotspot.y);

    int w = core.info.x2 - core.info.x1;
    if (Size.cx > w) w = Size.cx;
    Size.cx = w;
    int h = core.info.y2 - core.info.y1;
    if (Size.cy > h) h = Size.cy;
    Size.cy = h;

    ArrayClass<STextureAnimationFrame>* arr = &Cells;
    int n = arr->count;
    if (n >= 0) {
        arr->Assure(n + 1);   // 0x005965d0 ArrayClass<STextureAnimationFrame>::Assure
        if (arr->data) {
            arr->count = n + 1;
        }
        if (arr->data) {
            TextureCell* newCell = (TextureCell*)&arr->data[n];   // the new frame, as this file's TextureCell (its frame copy Assign)
            newCell->Assign(tempCell);
        }
    }

    TotalTime += duration;
    int count = Cells.count;
    return count - 1;
}
#pragma optimize("", on)
