// 0x00596530 CTextureAnimation::Preload (Mac, MMOBUGS int Preload(); our earlier name: SLoadAnimationTextures): loads each frame's
// texture (CUITextureInfo::Preload 0x005a9280) and returns 1; an animation with no frames but a size returns 0

#pragma optimize("t", on)
#include "CTextureAnimation.h"
int CTextureAnimation::Preload()   // 0x00596530
{
    int cellCount = Cells.count;
    if (cellCount == 0 && Size.cx != 0 && Size.cy != 0) {
        return cellCount;
    }
    int textureIndex = 0;
    if (cellCount > 0) {
        do {
            Cells[textureIndex].Piece.Texture.Preload();   // 0x005a9280
            textureIndex = textureIndex + 1;
        } while (textureIndex < Cells.count);
    }
    return 1;
}

// Link-steering item, NOT recovered source: eqgame's
// ~StrArray_959b0 (0x00596590) follows this main. Today 0x005959b0 (its user, loading first) keeps it; once the de-define
// takes that object's copy out, this owner's copy (the same body, under "t" as 0x005959b0 makes it) is the one kept, here.
// The helper is never called (/OPT:REF drops it). The views are 0x005959b0's.
// Left on purpose: TextureCell is STextureAnimationFrame (CTextureAnimation.h, 0x30 bytes) under the names its
// out-of-line members are linked by -- ??1TextureCell 0x004043e4, ??_ETextureCell 0x0040424b (compiler_generated.txt). Its default
// ctor is STextureAnimationFrame::STextureAnimationFrame 0x004042d6; CTextureAnimation.h's class declares no dtor.
struct TextureCell {   // the 0x30-byte element: destructor 0x004043e4, as 0x005959b0 declares it
    char pad[0x30];
    ~TextureCell();
};
struct StrArray_959b0 {   // CTextureAnimation's Cells at +0x08 (ArrayClass<STextureAnimationFrame>, ArrayClass.h's field names), as 0x005959b0 declares it
    TextureCell* data;
    int count;
    int alloc;
    char flag;
    ~StrArray_959b0();
};
inline StrArray_959b0::~StrArray_959b0()   // 0x00596590
{
    TextureCell* d = data;
    delete[] d;   // ??_M 0x005c64b0 + ~TextureCell 0x004043e4 + operator delete 0x005c63b3
    data = 0;
    alloc = 0;
    count = 0;
}
#pragma inline_depth(0)
void tu_context_00596530_1(StrArray_959b0* p) { p->StrArray_959b0::~StrArray_959b0(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("", on)
