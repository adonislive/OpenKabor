#include "CSpellGemWnd.h"
// 0x005a5d50 CSpellGemWnd::Init (Mac, MMOBUGS; our earlier name: initializeGaugeAnimation): textureIcon, a new copy of the
// "A_SpellGems" animation (CSidlManager::FindAnimation 0x0059b270). How the copy is written here:
//   * CTextureAnimation is POLYMORPHIC and has NO user operator= -> the compiler-generated
//     memberwise operator= copies name, cells and the PODs but NOT the vptr.
//   * cells is a real ArrayClass {T* Array; int Count; int Alloc; char valid;} = 0x10 bytes,
//     so offset 0x14 is cells.valid, which is why the original never copies it.
//   * the dealloc/zero/reserve/loop block lives in CellArray::operator=.


#include "CXStr.h"
#include "CUITextureInfo.h"   // CUITexturePiece::operator= 0x004043fc
#include "ArrayClass.h"   // ArrayClass<STextureAnimationFrame>::AssureExact 0x00404155


// Left on purpose (measured): TC_base is CUITextureInfo, AnimProp_t the CUITexturePiece built from it (Rect4 is its
// CXRect) and Cell is STextureAnimationFrame. CellArray::operator= below copies each frame's piece into a temporary as eqgame
// does, the texture through the out-of-line copy ctor 0x00595cf0, which this file calls as ??0TC_base@@QAE@ABU0@@Z (name_va.txt).
// With a real CUITexturePiece temporary the copy is expanded inline instead: Init compiles to 0x1F0 bytes, not 0x210, and
// 0x00595cf0 is not called. CUITextureInfo's copy ctor cannot be declared out of line in CUITextureInfo.h (measured, see
// 0x00595cf0's note). Cell stays a view because STextureAnimationFrame is declared in CTextureAnimation.h, which this file does
// not include: Init needs the local CTextureAnimation below (measured, see its note).
struct Rect4 {
    int field_0;
    int field_4;
    int field_8;
    int field_C;
};

struct TC_base {
    char field_0;
    char pad[3];
    CXStr sub;
    int field_8;
    int field_C;
    int field_10;
    TC_base(const TC_base&) throw();
    ~TC_base() { }   // empty on purpose: with operator='s 32 self-stores below, eqgame's form needs no dead reads here (8 to 50 of them move the temporary's slot, +0x13f)
};

struct AnimProp_t : TC_base {
    Rect4 rect;
    AnimProp_t(const TC_base& b, const Rect4& r) : TC_base(b) { rect = r; }
};


struct Cell {
    char field_0;
    char pad[3];
    CXStr name;
    int field_8;
    int field_C;
    int field_10;
    Rect4 rect;
    int field_24;
    int field_28;
    int field_2C;
};

struct CellArray {
    Cell* data;
    int count;
    int alloc;
    char flag;

    CellArray& operator=(const CellArray& other);
};

// Left on purpose: TextureCell is STextureAnimationFrame (CTextureAnimation.h, 0x30 bytes) under the names its
// out-of-line members are linked by -- ??1TextureCell 0x004043e4, ??_ETextureCell 0x0040424b (compiler_generated.txt). Its default
// ctor is STextureAnimationFrame::STextureAnimationFrame 0x004042d6; CTextureAnimation.h's class declares no dtor.
struct TextureCell { char pad[0x30]; ~TextureCell(); };   // the 0x30-byte element: destructor 0x004043e4 (??1TextureCell@@QAE@XZ)
class STextureAnimationFrame;   // CTextureAnimation.h's class (that header is not included here, see the note above): its array's AssureExact 0x00404155
inline CellArray& CellArray::operator=(const CellArray& oc)
{
    // on purpose (measured): 32 self-stores make delete[] below a call of the compiler-generated vector deleting dtor 0x0040424b, as in eqgame (31 and fewer: inline, 552 B; 36 and more: operator= itself stops inlining)
    count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count; count = count;
    CellArray* self = this;
    if (self != &oc) {
        delete[] (TextureCell*)self->data;   /* the compiler-generated ??_ETextureCell (0x0040424b) */
        self->data = 0;
        self->alloc = 0;
        self->count = 0;
        if (oc.count != 0) {
            ((ArrayClass<STextureAnimationFrame>*)(self))->AssureExact(oc.count); // 0x00404155
            int i;
            Cell *src, *dst;
            if (self->data != 0 && (i = 0, 0 < oc.count)) {
                do {
                    src = &oc.data[i];
                    dst = &self->data[i];
                    int t = src->field_24;
                    dst->field_24 = t;
                    int s28 = src->field_28;
                    t = src->field_2C;
                    dst->field_2C = t;
                    dst->field_28 = s28;
                    {
                        AnimProp_t tempCell(*(TC_base*)src, src->rect);
                        ((CUITexturePiece*)dst)->operator=(*(const CUITexturePiece*)&tempCell);   // 0x004043fc
                    }
                    i++;
                } while (i < oc.count);
                ;
            } else {
                ;
            }
            self->count = oc.count;
        }
    }
    return *this;
}

// Left on purpose (measured): CTextureAnimation is a local copy with the header's field names: its compiler-generated
// operator= (the *tex = **pa copy) copies Cells by CellArray's operator= above. On CTextureAnimation.h Init compiles to 176 bytes
// instead of 528. Size and TexRect stay separate ints, named for the header's Size.cx / .cy and TexRect's sides (measured):
// as CXSize Size, Init is 0x200 bytes instead of 0x210; with TexRect a CXRect too, 0x210 bytes with other code; as int arrays (or
// TexRect as a Rect4) the operator= changes.
class CTextureAnimation { public:   // class, as CTextureAnimation.h / CSidlManager.h declare it (the key is part of FindAnimation's decorated result type)
    CXStr Name;                    // +0x04
    CellArray Cells;               // +0x08 (the header's ArrayClass<STextureAnimationFrame>)
    int TotalTime;                 // +0x18
    int CurCell;                   // +0x1C
    int LastTick;                  // +0x20
    int SizeCx;                    // +0x24 the header's Size.cx
    int SizeCy;                    // +0x28 the header's Size.cy
    char Paused;                   // +0x2C
    char Cycle;                    // +0x2D
    char Grid;                     // +0x2E
    char Vertical;                 // +0x2F
    int CellWidth;                 // +0x30
    int CellHeight;                // +0x34
    int GridCell;                  // +0x38
    int TexRectLeft;                  // +0x3C the header's TexRect (CXRect: left
    int TexRectTop;                  // +0x40   top
    int TexRectRight;                  // +0x44   right
    int TexRectBottom;                  // +0x48   bottom)

    CTextureAnimation();
    virtual void g_vf0();
};




#pragma optimize("g", on)
#pragma optimize("t", on)
#include "CSidlManager.h"
// 0x005a5d50
void CSpellGemWnd::Init()
{
    CTextureAnimation* anim;
    CTextureAnimation** pa = &anim;
    *pa = (CTextureAnimation*)(g_pSidlManager->FindAnimation(CXStr("A_SpellGems")));  // 0x00809dbc; 0x005fcff0
    CTextureAnimation* tex = new CTextureAnimation();
    textureIcon = tex;
    *tex = **pa;

    spellstate = 0;
    gemTintStage = 0;
    Unknown104 = 0;
    BrightnessBoost = 0;
    StoredColor = 0;
}
#pragma optimize("", on)
