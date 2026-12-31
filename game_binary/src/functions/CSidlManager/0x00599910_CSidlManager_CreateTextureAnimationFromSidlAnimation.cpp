// Left on purpose: TextureCell is STextureAnimationFrame (CTextureAnimation.h, 0x30 bytes) under the names its
// out-of-line members are linked by -- ??1TextureCell 0x004043e4, ??_ETextureCell 0x0040424b (compiler_generated.txt). Its default
// ctor is STextureAnimationFrame::STextureAnimationFrame 0x004042d6; CTextureAnimation.h's class declares no dtor.
struct TextureCell { char pad[0x30]; TextureCell(); ~TextureCell(); };   // the 0x30-byte element: destructor 0x004043e4 (??1TextureCell@@QAE@XZ)
// TextureCell() has no body here: dedefine.txt's rename line points new TextureCell[n]'s reference at STextureAnimationFrame::STextureAnimationFrame 0x004042d6.
#include "Interlocked.h"

// was extern "C" int* g_0x00597180(int* dest, int* src) copyPointFromStruct -- now the definer's static CSidlManager::GetPointFromParamPoint (0x00597180), declared in CSidlManager.h (included below; GetSizeFromParamSize is folded onto the same code)


#include "CXStr.h"
#include "CXPoint.h"   // the hotspot of AddBlankFrame 0x00595f90 and AddFrame 0x00595b70

#include "CSidlManager.h"
#include "CParamUi2DAnimation.h"   // the parameter's class (its Frames: CParamFrame)
struct P2p { int x, y; };
struct Rect4 { P2p a, b; };

// The frame copies below call STextureAnimationFrame's assignment 0x00404347. CTextureAnimation.h, which declares the class, is not
// included here (see the note above Cell), so the class is declared here with that member only.
class STextureAnimationFrame { public: STextureAnimationFrame& operator=(const STextureAnimationFrame& src); };   // 0x00404347
// Left on purpose: Cell is STextureAnimationFrame, opaque here (no field is read: each frame is copied by its
// assignment 0x00404347, declared above), and CellArray is CTextureAnimation's Cells (ArrayClass<STextureAnimationFrame>)
// as the local CTextureAnimation below holds it. STextureAnimationFrame is declared in CTextureAnimation.h, which this file does
// not include: it needs that local copy (measured, see its note).
struct Cell {
    char data[0x30];
};

struct CellArray {
    Cell* data;    // +0x00
    int   count;   // +0x04
    int   alloc;     // +0x08
    char  flag;    // +0x0c

    CellArray() {}
    __forceinline CellArray(const CellArray& src) {
        data = 0; count = 0; alloc = 0;
        if (src.count) *this = src;
    }
    inline CellArray& operator=(const CellArray& src) {
        // inline-budget weight (measured; plain inline, not __forceinline, which ignores it): 28 self-stores (on the real member with its casts: 26-32 give the binary's bytes, 22 and 40 do not) make both delete[] below CALLS of the compiler-generated vector deleting dtor 0x0040424b as in the original (12: one site; 40: the copy ctor stops inlining)
        flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag; flag = flag;
        int n = src.count;
        Cell* ne = (Cell*)new TextureCell[n];   // 0x004042d6 / 0x004043e4 (with Cell's flag Cell() / ~Cell() declared in struct Cell)
        if (ne) {
            if (data) {
                for (int i = 0; i < count; i++)
                    ((STextureAnimationFrame*)&ne[i])->operator=(*(STextureAnimationFrame*)&data[i]);   // 0x00404347
            }
            delete[] (TextureCell*)data;   /* the compiler-generated ??_ETextureCell (0x0040424b) */
            data = ne;
            alloc = n;
        } else {
            delete[] (TextureCell*)data;   /* the compiler-generated ??_ETextureCell (0x0040424b) */
            data = 0; alloc = 0; flag = 0;
        }
        if (data) {
            for (int i = 0; i < src.count; i++)
                ((STextureAnimationFrame*)&data[i])->operator=(*(STextureAnimationFrame*)&src.data[i]);   // 0x00404347
        }
        count = src.count;
        return *this;
    }
};

// Left on purpose (measured): CTextureAnimation is a local copy of CTextureAnimation.h with its field names, for the
// by-value return: this file emits its implicit copy ctor, which copies Cells by CellArray's tuned copy above. On CTextureAnimation.h
// (with this ctor declared) the function is 624 bytes instead of 848; with CXSize / CXRect for Size / TexRect it is 864.
struct CTextureAnimation {
    virtual ~CTextureAnimation();   // 0x00595ae0 (+0x00 vptr)
    CXStr Name;                    // +0x04
    CellArray Cells;               // +0x08 (the header's ArrayClass<STextureAnimationFrame>)
    int TotalTime;                 // +0x18
    int CurCell;                   // +0x1C
    int LastTick;                  // +0x20
    int Size[2];                   // +0x24 the header's CXSize Size (cx, cy)
    char Paused, Cycle, Grid, Vertical;   // +0x2C..+0x2F
    int CellWidth, CellHeight, GridCell;  // +0x30, +0x34, +0x38
    Rect4 TexRect;                 // +0x3C (the header's CXRect)
    CTextureAnimation(CXStr nm);                 // 0x005959b0
    // data close-out: the copy ctor is the compiler's implicit one (was a hand-written copy with the
    // vtable stored as g_0x005eb000 and 24 m18 self-stores) -- measured identical, its vptr store where the original has it
    int AddFrame(const CUITextureInfo* texture, CXRect rect, unsigned int duration, CXPoint hotspot);   // 0x00595b70 (CTextureAnimation.h's declaration)
    void SetCurCell(int);                                     // 0x00596430 (CTextureAnimation.h's declaration)

    int AddBlankFrame(unsigned int duration, CXPoint hotspot);   // 0x00595f90 (CTextureAnimation.h's declaration)
};



// the frame array's shift, pages and count read through inline helpers (as the original's accessors: the direct reads change the code)
inline int FramesPageShift(const CParamUi2DAnimation* a) { return a->Frames.PageShift; }
inline CParamFrame** FramesPages(const CParamUi2DAnimation* a) { return a->Frames.Pages; }
inline int FramesCount(const CParamUi2DAnimation* a) { return a->Frames.Count; }

// 0x00599910 CSidlManager::CreateTextureAnimationFromSidlAnimation (MMOBUGS EQClasses.h:3979 and Mac:
// CreateTextureAnimationFromSidlAnimation(const CParamUi2DAnimation*) const): the animation the parameter describes: its name, Cycle /
// Grid / Vertical and cell size, then a frame for each of its frames (the frame's texture found by name, FindTexture 0x0059b8e0:
// AddFrame 0x00595b70 with the location + size rectangle, the duration and the hotspot; no texture: AddBlankFrame 0x00595f90), from
// the first cell (SetCurCell 0x00596430); returned by value
#pragma optimize("t", on)
CTextureAnimation CSidlManager::CreateTextureAnimationFromSidlAnimation(const CParamUi2DAnimation* xml) const   // 0x00599910
{
    CTextureAnimation local(xml->ItemName);
    char cb = xml->Cycle;
    int n0 = xml->Frames.Count;
    local.Cycle = cb;
    char cb2 = xml->Grid;
    local.Grid = cb2;
    char cb3 = xml->Vertical;
    local.Vertical = cb3;
    int dw = xml->CellHeight;
    local.CellHeight = dw;
    int dw2 = xml->CellWidth;
    local.CellWidth = dw2;
    int* hotspot = 0;
    int mk = 0;
    int i = 0;

    if (n0 > 0) do {
        mk = xml->Frames.PageMask;
        int bkt = i >> FramesPageShift(xml);
        int idx = i & mk;
        CParamFrame* entry = &FramesPages(xml)[bkt][idx];
        CUITextureInfo* res = FindTexture(entry->Texture);   // 0x0059b8e0
        if (res == 0) {
            local.AddBlankFrame(entry->Duration, CXPoint(0, 0));   // 0x00595f90 (Mac, MMOBUGS AddBlankFrame(unsigned int, CXPoint))
            if (FramesCount(xml)) goto NEXTI;
        } else {
            P2p t1, t2, t3;
            // Left on purpose (measured): the location, size and hotspot come from GetPointFromParamPoint 0x00597180 in this
            // file's own int* (__cdecl*)(int*, int*) form; as MMOBUGS's CXPoint / CXSize calls (initialized, assigned or bound to a
            // const reference) the object's bytes differ
            P2p location = *(P2p*)((int* (__cdecl*)(int*, int*))&CSidlManager::GetPointFromParamPoint)(&t1.x, (int*)&entry->Location);   // 0x00597180
            P2p size = *(P2p*)((int* (__cdecl*)(int*, int*))&CSidlManager::GetPointFromParamPoint)(&t2.x, (int*)&entry->Size);   // 0x00597180
            CXRect rc;
            rc.bottom = location.y + size.y;
            rc.right = size.x + location.x;
            hotspot = (int*)&entry->Hotspot;
            rc.left = location.x;
            rc.top = location.y;
            local.AddFrame(res, rc, entry->Duration, *(CXPoint*)((int* (__cdecl*)(int*, int*))&CSidlManager::GetPointFromParamPoint)(&t3.x, hotspot));   // 0x00595b70 (Mac, MMOBUGS AddFrame(const CUITextureInfo*, CXRect, unsigned int, CXPoint)); the hotspot by 0x00597180 (the note above)
        }
NEXTI:
        i++;
    } while (i < FramesCount(xml));
    ((CTextureAnimation*)(&local))->SetCurCell(0);
    return local;
}
#pragma optimize("", on)
