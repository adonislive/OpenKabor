// Left on purpose: the definer's declaration -- 0x00589390, the line array's copy (ArrayClass<StyledTextElement>; ArrayClass.h
// declares no copy ctor), is defined on StyledTextArray under that link name (name_va.txt; STextLine/0x00589390), so the call goes through it.
struct StyledTextArray { void* CopyFrom(StyledTextArray* source); };   // 0x00589390; definer's declaration (?CopyFrom@StyledTextArray@@QAEPAXPAU1@@Z)
#include "CTextureFont.h"
// 0x00587540 CStmlWnd::HandleLButtonDownLinesInRect (Mac, MMOBUGS (CXPoint, unsigned int, ArrayClass2<STextLine>*, CXRect); was ours,
// HandleMouseClickOnText): walks the lines (and, through table elements, their cells' lines, recursively) and, on the link element under
// the mouse, records it as PressedElementId and makes the window the window manager's ActiveWnd; 1 then, else 0

extern "C" {
    void __stdcall ehVectorDestructorIterator(void* arr, int sz, int n, void* dtor); // 0x005c64b0; destroyArrayElements
}

class CXWndManager;
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#pragma optimize("t", on)
struct StyledTextElement_2d0 { char pad[0x28]; ~StyledTextElement_2d0(); };   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ)

#define CXSTR_H   // this file's own CXStr (its inline ~CXStr is this function's unwind code) stands in for CXStr.h (CStmlWnd.h includes it), as 0x00578a60 does for CUITextureInfo.h
class CXStr { public:
    int rep;
    CXStr() : rep(0) {}                      // CXStr.h's (CUITextureInfo.h's inline default ctor builds one)
    CXStr(const CXStr& src);                 // 0x0040221d CXStr copy ctor (CALL)
    void FreeRep(int);                       // 0x00575dc0, a member
    ~CXStr() { if (rep != 0) FreeRep(rep); rep = 0; }   // 0x00575dc0
};



struct StyledTextElement {                   // 0x28
    int f0, f4, f8, fC, f10;
    CXStr f14;
    int f18, f1C, f20, f24;
    __forceinline StyledTextElement(const StyledTextElement& o)
        : f0(o.f0), f4(o.f4), f8(o.f8), fC(o.fC), f10(o.f10),
          f14(o.f14), f18(o.f18), f1C(o.f1C), f20(o.f20), f24(o.f24) {}
};


struct ClickRect {                           // 16B passed by value
    int offsetX;   // 0x00
    int offsetY;   // 0x04
    int f8;        // 0x08
    int fC;        // 0x0c
};

// Left on purpose: StyledHashTable is the paged array (rows, and a cell's lines) as this function's parameter type, which its link name
// ?HandleLButtonDownLinesInRect@CStmlWnd@@... carries (name_va.txt; CStmlWnd.h declares it).
struct StyledHashTable {                     // 0x1c container (ArrayClass2.h's field names)
    int PageSize;             // 0x00
    unsigned int PageMask;    // 0x04
    int PageShift;            // 0x08
    void** Pages;             // 0x0c  the page table (rows or lines, by the caller: each use casts to its element)
    int Count;                // 0x10
    int PageCount;            // 0x14
    char Valid;               // 0x18
};
// Left on purpose (measured): the file never names STable, but it reads the rows (cont) of CStmlWnd's tables, so
// the type must be complete here: deleting it is a compile error. No header defines STable.
struct STable {                              // the 0x3C-byte table element (CStmlWnd::Tables): its rows array first, as ParseSTMLTable.cpp's STable has it
    StyledHashTable cont;                    // +0x00  the rows (ParseSTMLTable's ContArr cont)
    char rest[0x3c - sizeof(StyledHashTable)];   // the two strings (+0x1C, +0x38): not read here
};

#include "ArrayClass.h"
struct LineEntry {                           // 0x1c: a text line (a page element of the line array)
    ArrayClass<StyledTextElement> Elements;   // 0x00  the line's elements (0x28 each)
    int top;                  // 0x10
    int bottom;               // 0x14
    int height;               // 0x18
};

// Left on purpose (measured): StyledArrayLocal is a copied text line whose ArrayClass<StyledTextElement> (+0x00..+0x0F) is written
// out as fields: the copy 0x00589390 builds it (zeroing data / count / alloc, not the flag) and the dtor below frees it. With an
// ArrayClass<StyledTextElement> member instead, ArrayClass's own ctor and dtor run around those: the function is 1200 bytes, not 1168.
struct StyledArrayLocal {                    // 0x1c -- FULL LineEntry-shaped local
    StyledTextElement* data;  // 0x00
    int count;                // 0x04
    int alloc;                      // 0x08
    int flag;                  // 0x0c
    int top;                  // 0x10
    int bottom;               // 0x14
    int height;               // 0x18
    StyledArrayLocal(LineEntry* src) { ((StyledTextArray*)this)->CopyFrom((StyledTextArray*)(src)); top = src->top; bottom = src->bottom; height = src->height; }   // 0x00589390
    ~StyledArrayLocal() {
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        alloc = alloc;
        delete[] (StyledTextElement_2d0*)data;   /* was data->vectorDeletingDestructor(3) (a hand-written inline copy, removed as never called); with the 83 self-stores above (on the plain int alloc; measured: 81..85 identical, 80 and fewer inline ??_E (+0x20 B), 86 and more drop it; with the one-int wrapper it was 61) a CALL of the compiler-generated ??_EStyledTextElement_2d0 (0x00589e60) */
        data = 0; alloc = 0; count = 0;   // the definer 0x00589460's form
    }
};

#include "CXPoint.h"
#include "CStmlWnd.h"   // was a local view of CStmlWnd (scrollY / scrollX / maxLinkId / childBase / childCount / sel)
#include "CXWndManager.h"
#include "CTextureAnimation.h"   // the link element's icon (its Size)

int CStmlWnd::HandleLButtonDownLinesInRect(CXPoint pt, unsigned int flags, StyledHashTable* container0, ClickRect rect)   // 0x00587540
{
    int newX;
    int zero = 0;
    unsigned int elementIndex = 0;
    StyledHashTable* container = container0;
    int ry1 = rect.offsetY;
    if (zero < container->Count) {
        while (1) {
        if (this->PressedElementId != -1) goto loopEnd;



        {
        LineEntry* entry = &((LineEntry**)container->Pages)[(int)elementIndex >> container->PageShift][container->PageMask & elementIndex];
        StyledArrayLocal arr(entry);
        int tBot = arr.bottom - this->VScrollPos;
        int yBot = tBot + ry1;
        int tTop = arr.top - this->VScrollPos;
        int yTop = tTop + ry1;
        int subIdx;
        if ((yBot <= pt.y) && (yTop >= pt.y)
            && (subIdx = zero, 0 < arr.count)) {
            while (subIdx < arr.count && this->PressedElementId == -1) {

                {
                StyledTextElement* el = arr.data;
                if ((subIdx < arr.count) && (subIdx >= 0) && (arr.data != 0))
                    el = &arr.data[subIdx];
                StyledTextElement local = *el;
                if (local.f20 != -1) {
                    if ((local.f20 < this->Tables.count) && (local.f20 >= 0) && (this->Tables.data != 0))
                        container = &this->Tables.data[local.f20].cont;   // table i's rows
                    else
                        container = &this->Tables.data->cont;
                    {
                    ClickRect r;
                    int curY; int S = arr.bottom + ry1; curY = S;
                    int adjX0 = rect.offsetX - this->HScrollPos;
                    r.fC = zero;
                    r.f8 = zero;
                    r.offsetY = zero;
                    r.offsetX = zero;
                    unsigned int childIdx = zero;
                    if (0 < container->Count) {
                        do {
                            unsigned int cmask = container->PageMask;
                            newX = adjX0;
                            int cshift = container->PageShift;
                            unsigned int k = 0;
                            StyledHashTable* midElemP = &((StyledHashTable**)container->Pages)[(int)childIdx >> cshift][cmask & childIdx];
                            if (0 < midElemP->Count) {
                                // Left on purpose (measured): the row's cells walked through the int alias entry2 (and cq below), as HandleLButtonUpLinesInRect
                                // 0x00587a80 does; typed (the row's 0x2C-byte cells: their lines, then their rect at +0x1C) the function is 1152 bytes
                                // with the cell indexed twice, as here, and 1136 with one cell pointer, not 1168.
                                int entry2 = (int)midElemP;
                                int cnt;
                                do {
                                    int leafBase = *(int*)(*(int*)(entry2 + 0xc)
                                              + ((int)k >> *(int*)(entry2 + 8)) * 4)
                                              + (*(unsigned int*)(entry2 + 4) & k) * 0x2c + 0x1c;
                                    int* leaf = (int*)leafBase;
                                    r.offsetX = leaf[0]; r.offsetY = leaf[1]; r.f8 = leaf[2]; r.fC = leaf[3];
                                    r.offsetX += newX;
                                    r.f8 += newX;
                                    r.fC += curY;
                                    r.offsetY += curY;
                                    int* cq = (int*)(entry2 + 8);
                                    int leafContainer = *(int*)(cq[1] + ((int)k >> cq[0]) * 4)
                                              + ((unsigned int)cq[-1] & k) * 0x2c;
                                    this->HandleLButtonDownLinesInRect(pt, flags,   // 0x00587540
                                        (StyledHashTable*)leafContainer, r);
                                    newX = r.f8;
                                    k = k + 1;
                                    entry2 = (int)&((StyledHashTable**)container->Pages)[(int)childIdx >> container->PageShift][container->PageMask & childIdx];
                                } while ((int)k < ((StyledHashTable*)entry2)->Count);
                            }
                            curY = r.fC + (int)((char*)&curY - (char*)&curY);
                            childIdx = childIdx + 1;
                        } while ((int)childIdx < container->Count);
                    }
                    }
                    container = container0;
                } else {
                    if ((local.f18 >= 0) && (local.f18 < this->LinkElements.Count)) {
                        ((CTextureFont*)local.f0)->GetHeight();
                        CXSize sz;
                        int h;
                        if (local.f1C != 0) {
                            sz = ((CTextureAnimation*)local.f1C)->Size;
                            h = sz.cy;
                        } else
                            h = ((CTextureFont*)local.f0)->GetHeight();
                        int right = (local.f10 - this->HScrollPos) + rect.offsetX;
                        int left = (local.fC - this->HScrollPos) + rect.offsetX;
                        int hTop = yTop - h;
                        if ((pt.x >= left)
                            && (pt.x < right)
                            && (pt.y >= hTop) && (pt.y < yTop)) {
                            this->PressedElementId = local.f18;
                            CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
                            if (mgr->ActiveWnd != this)
                                mgr->ActiveWndCount = 1;
                            else
                                mgr->ActiveWndCount = mgr->ActiveWndCount + 1;
                            mgr->ActiveWnd = this;
                            goto hitExit;
                        }
                    }
                }
                }
                subIdx = subIdx + 1;
            }
        }
        goto iterNext;
hitExit:
        return 1;
        }
iterNext:
        elementIndex = elementIndex + 1;
        if ((int)elementIndex >= container->Count) goto loopEnd;
        }
    }
loopEnd:
    return 0;
}
#pragma optimize("", on)
