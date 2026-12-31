// Left on purpose: the definer's declaration -- 0x00589390, the line array's copy (ArrayClass<StyledTextElement>; ArrayClass.h
// declares no copy ctor), is defined on StyledTextArray under that link name (name_va.txt; STextLine/0x00589390), so the call goes through it.
struct StyledTextArray { void* CopyFrom(StyledTextArray* source); };   // 0x00589390; definer's declaration (?CopyFrom@StyledTextArray@@QAEPAXPAU1@@Z)
#include "CTextureFont.h"
// Left on purpose: the definer's declaration -- 0x00589bc0 (ArrayClass2/0x00589bc0_ArrayClass2_SLinkInfo_GetElementRefIdx.cpp) is still defined on stub_0x00589bc0 under that link name (name_va.txt), so the call goes through it.
struct stub_0x00589bc0 { int GetElementRefIdx(int key); };   // definer's declaration (?GetElementRefIdx@stub_0x00589bc0@@QAEHH@Z)
// 0x00587a80 CStmlWnd::HandleLButtonUpLinesInRect (Mac, MMOBUGS (CXPoint, unsigned int, ArrayClass2<STextLine>*, CXRect); was ours,
// HandleMouseClickInStyledText): walks the lines (and table cells, recursively) and, when the release is over the pressed link element
// (PressedElementId), activates the link (ActivateLink 0x00588410), releases the window manager's ActiveWnd and clears PressedElementId;
// 1 then, else 0
#include "Interlocked.h"
#pragma optimize("t", on)
struct StyledTextElement_2d0 { char pad[0x28]; ~StyledTextElement_2d0(); };   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ)

class CXWndManager;
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
extern "C" void __stdcall ehVectorDestructorIterator(void*, int, int, void*);         // 0x005c64b0; destroyArrayElements

// out-of-line copy ctor CXStr (elementText)
#define CXSTR_H   // this file's own CXStr (its inline ~CXStr is this function's unwind code) stands in for CXStr.h (CStmlWnd.h includes it), as 0x00578a60 does for CUITextureInfo.h
class CXStr { public:
    int rep;
    CXStr() : rep(0) {}
    CXStr(const CXStr& s);              // 0x0040221d
    void FreeRep(int);                  // 0x00575dc0
    ~CXStr() { if (rep) FreeRep(rep); rep = 0; }   // 0x00575dc0
};

// inline refcount CXStr (ActivateLink cmd)
struct CXStrInc {
    int rep;
    CXStrInc() : rep(0) {}
    CXStrInc(const CXStrInc& o) {
        int r = o.rep;
        if (r) { int zero; int* volatile vp = (int*)r; INTERLOCKED_INCREMENT(vp, zero); }
        rep = o.rep;
    }
    ~CXStrInc() { if (rep) ((CXStr*)this)->FreeRep(rep); }   // 0x00575dc0
};

struct StmlCmd { int f0; int f4; CXStrInc text; int fC; };
struct ActionArgs_588410 { int type; int param; CXStrInc str; int userData; };   // definer's type (0x00588410)

class CTextureAnimation;
struct StyledSubElem {                  // 0x28
    int font;       // +0
    int f4;         // +4
    int f8;         // +8
    int xLeft;      // +0xc
    int xRight;     // +0x10
    CXStr text;     // +0x14
    int elementId;  // +0x18
    CTextureAnimation* anim;   // +0x1c  the link's icon (DrawInRect's anim)
    int childIndex; // +0x20
    int f24;        // +0x24
};

#include "ArrayClass.h"
struct StyledElement;

// Left on purpose (measured): STextLine here is a copied text line whose ArrayClass of elements (+0x00..+0x0F) is written out as
// fields: the copy 0x00589390 builds it (zeroing data / count / alloc, not the flag) and the dtor below frees it. With an
// ArrayClass<StyledSubElem> member instead, ArrayClass's own ctor and dtor run around those: the function is 1200 bytes, not 1184.
struct STextLine {   // was StyledArray: the source's name at the dtor 0x00589460 (DrawInRect 0x005862d0's STextLine); the link keeps that 62 B copy
    StyledSubElem* data;  // +0
    int count;            // +4
    int alloc;              // +8
    int flag;           // +0xc never referenced
    int ytTop;            // +0x10
    int ytBottom;         // +0x14
    int ytF18;            // +0x18
    STextLine(StyledElement* entry);  // ctor == CopyFrom CopyStyledTextElements
    void destroyElements() {   // free only; the zero stores are emitted at the call site
        int* ptr = (int*)data;
        delete[] (StyledTextElement_2d0*)ptr;   /* 0x005c64b0; operator delete(base); } -- the compiler's own ??_M expansion */
    }
    ~STextLine() {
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
        if (data != 0) {
            delete[] (StyledTextElement_2d0*)data;   /* was data->vectorDeletingDestructor(3) (a hand-written inline copy, removed as never called); with the 72 self-stores above (on the plain int alloc; measured: 72 identical, 96 / 144 not; with the one-int wrapper it was 48) a CALL of the compiler-generated ??_EStyledTextElement_2d0 (0x00589e60) */
            data = 0; alloc = 0; count = 0;   // Source shape: the zero stores in both arms, as eqgame has them
        } else {
            data = 0; alloc = 0; count = 0;
        }
    }
};

struct YTriple { int topY, bottomY, f18; };

struct StyledElement {      // 0x1c: a text line (a page element of the line array)
    ArrayClass<StyledSubElem> Elements;   // +0x00  the line's elements (0x28 each)
    YTriple yt;             // +0x10
};
inline STextLine::STextLine(StyledElement* entry) {
    ((StyledTextArray*)this)->CopyFrom((StyledTextArray*)(entry));   // 0x00589390
    ytTop = entry->yt.topY;
    ytBottom = entry->yt.bottomY;
    ytF18 = entry->yt.f18;
}




#include "CXPoint.h"
#define CXRECT_H   // this file's own CXRect (x1 / y1 / x2 / y2, a plain struct) stands in for CXRect.h, as above
struct CXRect { int x1, y1, x2, y2; };

// paged container header: pages[(int)idx >> (shift & 0x1f)] + (mask & idx)*STRIDE
inline CXRect MK4(int a, int b, int c, int d) { CXRect v; v.x1 = a; v.y1 = b; v.x2 = c; v.y2 = d; return v; }

// Left on purpose: PagedContainer is a cell's lines (an ArrayClass2 of 0x1c-byte lines) as this function's parameter type, which its link name
// ?HandleLButtonUpLinesInRect@CStmlWnd@@QAEHUCXPoint@@IPAUPagedContainer@@UCXRect@@@Z carries (name_va.txt, CStmlWnd.h).
struct PagedContainer {   // ArrayClass2.h's field names
    int PageSize;       // +0
    int PageMask;       // +4
    int PageShift;      // +8
    void** Pages;       // +0xc  the page table (rows or lines, by the caller: each use casts to its element)
    int Count;          // +0x10
    int PageCount;      // +0x14
    bool Valid;         // +0x18
};

#include "ArrayClass2.h"
struct STableCell;
// Left on purpose (measured): the file never names STable, but it reads the rows (cont) of CStmlWnd's tables, so
// the type must be complete here: deleting it is a compile error. No header defines STable.
struct STable {         // the 0x3C-byte table element (CStmlWnd::Tables): its rows array first, as ParseSTMLTable.cpp's STable has it
    ArrayClass2<ArrayClass2<STableCell> > cont;    // +0x00  the rows (ParseSTMLTable's ContArr cont)
    char rest[0x3c - 0x1c];   // the two strings (+0x1C, +0x38): not read here
};

#include "CStmlWnd.h"   // was a local view of CStmlWnd (VScrollPos / HScrollPos / hashTable / (int)Tables.data / Tables.count / PressedElementId)
#include "CXWndManager.h"
#include "CTextureAnimation.h"   // the element's icon (its Size)

int CStmlWnd::HandleLButtonUpLinesInRect(CXPoint pt, unsigned int flags, PagedContainer* container, CXRect rect)   // 0x00587a80
{
    CXRect acc;
    int zero = 0;
    int zeroB = 0;
    PagedContainer* cp = container;
    int elementIndex = 0;

    if (zero < cp->Count) {
        while (1) {
        if (PressedElementId == -1) goto loopEnd;
        {
        StyledElement* entry = &((StyledElement**)cp->Pages)[elementIndex >> cp->PageShift][cp->PageMask & elementIndex];
        STextLine styledElements(entry);
        int botAdj = styledElements.ytBottom - VScrollPos;
        int ry1 = rect.y1;
        int botY = botAdj + ry1;
        int topAdj = styledElements.ytTop - VScrollPos;
        int adjustedTopY = topAdj + ry1;

        int subElementIndex;
        if ((botY <= pt.y) && (adjustedTopY >= pt.y) &&
            (subElementIndex = zero,
             zeroB < styledElements.count)) {
            StyledSubElem* dbase = 0;
            while (subElementIndex < styledElements.count) {
                if (PressedElementId == -1) break;
                {
                StyledSubElem* p;
                dbase = styledElements.data;
                if (subElementIndex < styledElements.count) {
                    if (subElementIndex >= zeroB) {
                        if (dbase != 0) {
                            p = &dbase[subElementIndex];
                            goto haveP;
                        }
                    }
                }
                p = dbase;
                haveP: ;
                StyledSubElem elem = *p;

                if (elem.childIndex != -1) {
                    ArrayClass2<ArrayClass2<STableCell> >* blockBase;
                    if ((elem.childIndex < Tables.count) && (elem.childIndex >= 0) && (Tables.data != 0)) {
                        blockBase = &Tables.data[elem.childIndex].cont;   // table i's rows
                    } else {
                        blockBase = &Tables.data->cont;
                    }
                    int local2c = ry1 + styledElements.ytBottom;
                    ArrayClass2<ArrayClass2<STableCell> >* local28 = blockBase;
                    int local38 = rect.x1 - HScrollPos;
                    acc.y2 = zero; acc.x2 = zero; acc.y1 = zero; acc.x1 = zero;
                    int childElementIndex = zero;
                    if (local28->Count > zero) {
                        do {
                            unsigned int cmask = local28->PageMask;
                            int local14 = local38;
                            unsigned int index = 0;
                            ArrayClass2<STableCell>* midElemP = &local28->Pages[childElementIndex >> local28->PageShift][cmask & childElementIndex];
                            if (0 < midElemP->Count) {
                                // Left on purpose (measured): the row's cells walked through the int alias container3 (and cq below); typed through
                                // ArrayClass2<STableCell> (cell lines, then rect) the function is 1152 bytes, not 1184.
                                int container3 = (int)midElemP;
                                int leafBound;
                                do {
                                    int leafBase = *(int*)(*(int*)(container3 + 0xc) +
                                        ((int)index >> *(int*)(container3 + 8)) * 4) +
                                        (*(unsigned int*)(container3 + 4) & index) * 0x2c + 0x1c;
                                    int* leaf = (int*)leafBase;
                                    acc.x1 = leaf[0]; acc.y1 = leaf[1]; acc.x2 = leaf[2]; acc.y2 = leaf[3];
                                    acc.x1 += local14;
                                    acc.x2 += local14;
                                    acc.y2 += local2c;
                                    acc.y1 += local2c;

                                    int* cq = (int*)(container3 + 8); int leafContainer = *(int*)(cq[1] +
                                        ((int)index >> cq[0]) * 4) +
                                        ((unsigned int)cq[-1] & index) * 0x2c;
                                    HandleLButtonUpLinesInRect(pt, flags, (PagedContainer*)leafContainer, acc);   // 0x00587a80
                                    if (PressedElementId == -1) {
                                        goto bail;
                                    }
                                    local14 = acc.x2;
                                    index++;
                                    ArrayClass2<STableCell>* nextElemP = &local28->Pages[childElementIndex >> local28->PageShift][local28->PageMask & childElementIndex];
                                    leafBound = nextElemP->Count;
                                    container3 = (int)nextElemP;
                                } while ((int)index < leafBound);
                            }
                            local2c = acc.y2;
                            childElementIndex++;
                        } while (childElementIndex < local28->Count);
                    }
                } else {
                    if (elem.elementId == (unsigned int)PressedElementId) {
                        ((CTextureFont*)elem.font)->GetHeight();
                        int h;
                        if (elem.anim != 0) {
                            h = elem.anim->Size.cy;
                            int fpF24 = elem.anim->Size.cx +
                                        (int)((char*)&fpF24 - (char*)&fpF24);
                        } else {
                            h = ((CTextureFont*)elem.font)->GetHeight();
                        }
                        int rightAdj = (elem.xRight - HScrollPos) + rect.x1;
                        int leftAdj  = (elem.xLeft  - HScrollPos) + rect.x1;
                        int topLimit = adjustedTopY - h;
                        if ((pt.x >= leftAdj) && (pt.x < rightAdj) &&
                            (pt.y >= topLimit) && (pt.y < adjustedTopY)) {
                            StmlCmd* e2 = (StmlCmd*)((stub_0x00589bc0*)&LinkElements)->GetElementRefIdx(elem.elementId);   // 0x00589bc0
                            ActivateLink(*(ActionArgs_588410*)e2);   // 0x00588410
                            CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
                            mgr->ActiveWndCount = mgr->ActiveWndCount - 1;
                            
                            if (mgr->ActiveWndCount <= zero) mgr->ActiveWnd = (CXWnd*)zero;
                            PressedElementId = -1;
                            goto hitExit;
                        }
                    }
                }
                }
                subElementIndex++;
            }
        }
        goto iterNext;
hitExit:
        return 1;
bail:
        return 0;
        }
iterNext:
        elementIndex++;
        if (elementIndex >= cp->Count) goto loopEnd;
        }
    }
loopEnd:
    return 0;
}
