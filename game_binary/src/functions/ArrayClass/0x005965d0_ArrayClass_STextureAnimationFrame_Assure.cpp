// 0x005965d0 ArrayClass<STextureAnimationFrame>::Assure (Mac names the pair for ArrayClass<SListWndLine>: Assure 0x0057d6c0,
// AssureExact 0x0057d260; our earlier name: CTexAnim::resizeTextureCellArray): when newCapacity passes the allocated count (or there is no
// array), makes newCapacity * 2 + 8 frames, copies the old ones over and frees the old array; on a failed allocation the array
// is emptied. The frame append 0x00595d40 calls it; AssureExact 0x00404155 is the exact-size form.

extern "C" int g_ctx_pad_ArrayClass_STextureAnimationFrame_Assure(int a, int b) { return a * b + 1; }   // 0x005965d0; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

extern "C" {
}

#include "CXStr.h"
#include "CTextureAnimation.h"   // STextureAnimationFrame, the array's element (object-equal)

// Left on purpose: the definer's declaration -- 0x005967c0 (CUITextureInfo/0x005967c0_CUITextureInfo_operator=.cpp) is still defined on ObjProp_t under that link name (name_va.txt), so the call goes through it.
struct ObjProp_t {
    char    field_0;
    CXStr str;
    int     field_8;
    int     field_C;
    int     field_10;
    ObjProp_t(const ObjProp_t& src);
    ObjProp_t* copyObjectProperties(ObjProp_t* src);   // 0x005967c0 (definer's declaration: non-const src)
};

// Left on purpose: see the note above.
struct TexProp_t {
    int f0, f4, f8, fC;
    TexProp_t* copyTextureProperties(const TexProp_t* src);   // 0x005967a0
};

// Left on purpose (measured): TempCell is the frame's CUITexturePiece copied into a temporary (ObjProp_t =
// CUITextureInfo, TexProp_t = CXRect), as eqgame copies it: the texture through the out-of-line copy 0x00595cf0 (linked as
// ??0ObjProp_t, name_va.txt). As a real CUITexturePiece temporary the copy is expanded inline instead and 0x00595cf0 is no
// longer called, so the function's code changes.
struct TempCell {
    ObjProp_t obj;
    TexProp_t tex;
    TempCell(const ObjProp_t& o, const TexProp_t& t) : obj(o) { tex = t; }
    ~TempCell() {}   // (placement): explicit, defined here in the default state -- the implicit one was made at its first use under "t" (its copy then ended in mov [esi],0 where the binary's 0x004043e4 has and [esi],0)
};

// Left on purpose: TextureCell is STextureAnimationFrame (CTextureAnimation.h, 0x30 bytes) under the names its
// out-of-line members are linked by -- ??1TextureCell 0x004043e4, ??_ETextureCell 0x0040424b (compiler_generated.txt). Its default
// ctor is STextureAnimationFrame::STextureAnimationFrame 0x004042d6; CTextureAnimation.h's class declares no dtor.
struct TextureCell {   // the 0x30-byte cell: destructor 0x004043e4 (??1TextureCell@@QAE@XZ)
    char pad[0x30];
    TextureCell();   // no body here: dedefine.txt's rename line points new TextureCell[n]'s reference at STextureAnimationFrame::STextureAnimationFrame 0x004042d6
    ~TextureCell();
};

// The element copy goes through the cell helpers 0x005967c0 / 0x005967a0 under their own stand-in names (their files).

#pragma optimize("t", on)
// Left on purpose: the definer's declaration -- 0x005967a0 (CXRect/0x005967a0_CXRect_operator=.cpp) is still defined on TexProps under that link name (name_va.txt), so the call goes through it.
struct TexProps { TexProps* copyTextureProperties(TexProps* src); };   // 0x005967a0; definer's declaration (?copyTextureProperties@TexProps@@QAEPAU1@PAU1@@Z)
template<> void ArrayClass<STextureAnimationFrame>::Assure(int newCapacity)   // 0x005965d0
{
    if (newCapacity != 0 && (newCapacity > alloc || data == 0)) {
        STextureAnimationFrame* newArr = (STextureAnimationFrame*)new TextureCell[newCapacity * 2 + 8];   // 0x004042d6 / 0x004043e4

        if (newArr != 0) {
            if (data != 0) {
              int i = 0;
              if (count > 0) {
                for (; i < count; i++) {
                    STextureAnimationFrame* sourceCell = &data[i];
                    ObjProp_t* dstObj = (ObjProp_t*)&newArr[i].Piece.Texture;
                    TexProp_t* dstTex = (TexProp_t*)&newArr[i].Piece.Rect;

                    newArr[i].Duration = sourceCell->Duration;
                    int hotspotX = sourceCell->Hotspot.x;
                    int hotspotY = sourceCell->Hotspot.y;
                    newArr[i].Hotspot.y = hotspotY;
                    newArr[i].Hotspot.x = hotspotX;

                    TempCell tmp(*(const ObjProp_t*)&sourceCell->Piece.Texture, *(const TexProp_t*)&sourceCell->Piece.Rect);
                    dstObj->copyObjectProperties(&tmp.obj);   // 0x005967c0
                    ((TexProps*)(dstTex))->copyTextureProperties((TexProps*)(&tmp.tex));   // 0x005967a0
                }
              }
            }
            STextureAnimationFrame* firstElement = data;
            delete[] (TextureCell*)firstElement;   // ??_M 0x005c64b0 + ~TextureCell 0x004043e4 + operator delete 0x005c63b3 (cast: the frame's dtor is linked as ~TextureCell)
            data = newArr;
            alloc = newCapacity * 2 + 8;
        } else {
            STextureAnimationFrame* oldData = data;
            delete[] (TextureCell*)oldData;   // ??_M 0x005c64b0 + ~TextureCell 0x004043e4 + operator delete 0x005c63b3 (cast: the frame's dtor is linked as ~TextureCell)
            data = 0;
            alloc = 0;
            flag = 0;
        }
    }
}
#pragma optimize("", on)
