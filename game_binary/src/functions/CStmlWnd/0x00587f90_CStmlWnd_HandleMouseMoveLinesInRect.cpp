// Left on purpose: the definer's declaration -- 0x00589390, the line array's copy (ArrayClass<StyledTextElement>; ArrayClass.h
// declares no copy ctor), is defined on StyledTextArray under that link name (name_va.txt; STextLine/0x00589390), so the call goes through it.
struct StyledTextArray { void* CopyFrom(StyledTextArray* source); };   // 0x00589390; definer's declaration (?CopyFrom@StyledTextArray@@QAEPAXPAU1@@Z)
#include "CTextureFont.h"
// 0x00587f90 CStmlWnd::HandleMouseMoveLinesInRect (Mac, MMOBUGS (CXPoint, unsigned int, ArrayClass2<STextLine>*, CXRect); was ours,
// HandleTextElementClick): walks the lines (and table cells, recursively) and records the link element under the mouse as HoverElementId; 0
#include "Interlocked.h"

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

#pragma optimize("t", on)

#include "CXStr.h"

struct StyledTextElement_587f90 {   // 0x28 bytes
    int* font;     // +0
    int f4;        // +4
    int f8;        // +8
    int fC;        // +0xc
    int f10;       // +0x10
    CXStr text;  // +0x14
    int f18;       // +0x18
    int f1C;       // +0x1c
    int f20;       // +0x20
    int f24;       // +0x24
};

struct StyleRect_587f90 {   // 16-byte by-value arg
    int offsetX;   // +0
    int offsetY;   // +4
    int m2;        // +8
    int m3;        // +0xc
};

#include "ArrayClass2.h"
struct STableCell;
// Left on purpose (measured): the file never names STable, but it reads the rows (cont) of CStmlWnd's tables, so
// the type must be complete here: deleting it is a compile error. No header defines STable.
struct STable {         // the 0x3C-byte table element (CStmlWnd::Tables): its rows array first, as ParseSTMLTable.cpp's STable has it
    ArrayClass2<ArrayClass2<STableCell> > cont;   // +0x00  the rows (ParseSTMLTable's ContArr cont)
    char rest[0x3c - 0x1c];   // the two strings (+0x1C, +0x38): not read here
};

struct OuterRect_587f90 { int bottom; int top; int third; };
#include "ArrayClass.h"
struct OuterElem_587f90 {   // the 0x1c text line (a page element of the line array); rc sub-object at +0x10
    ArrayClass<StyledTextElement_587f90> Elements;   // +0x00..+0x0c  the line's elements (0x28 each)
    OuterRect_587f90 rc;    // +0x10 bottom, +0x14 top, +0x18 third
};
//   -> the compiler's own ??_M + ~StyledTextElement_2d0 (0x00584200) through delete[] in ~StyledArray_587f90
struct StyledTextElement_2d0 {   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ), constructor 0x0058a450
    char pad[0x28];
    ~StyledTextElement_2d0();
};

// Left on purpose (measured): StyledArray_587f90 is a copied text line whose ArrayClass of elements (+0x00..+0x0F) is written
// out as fields: the copy 0x00589390 builds it (zeroing data / count / alloc, not the flag) and the dtor below frees it. With an ArrayClass
// member instead, ArrayClass's own ctor and dtor run around those: the function is 1008 bytes, not 992.
struct StyledArray_587f90 {   // CopyStyledTextElements out object
    StyledTextElement_587f90* data;  // +0
    int count;                       // +4
    int getCount() const { return count; }
    int alloc;                      // +8
    int flag;                      // +0xc -- never written
    int rcBottom;                    // +0x10
    int rcTop;                       // +0x14
    int rcThird;                     // +0x18
    StyledArray_587f90(OuterElem_587f90* src) { ((StyledTextArray*)this)->CopyFrom((StyledTextArray*)((int*)src)); rcBottom = src->rc.bottom; rcTop = src->rc.top; rcThird = src->rc.third; }   // 0x00589390
    ~StyledArray_587f90() {
        delete[] (StyledTextElement_2d0*)data;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3
        data = 0; alloc = 0; count = 0;
    }
};



#include "CStmlWnd.h"
#include "CTextureAnimation.h"   // the link element's icon (its Size)

int CStmlWnd::HandleMouseMoveLinesInRect(CXPoint pt, unsigned int flags, ArrayClass2<stub_destroyStyledTextElementsArray>* lines, StyleRect_587f90 rect)   // 0x00587f90
{
    StyleRect_587f90 cr;
    int elementIndex = 0;
    int ry1 = rect.offsetY;
    for (; elementIndex < lines->Count; elementIndex = elementIndex + 1) {
        {
            if (this->HoverElementId != -1)
                return 0;
            OuterElem_587f90* outerElem = &((OuterElem_587f90**)lines->Pages)[elementIndex >> lines->PageShift]
                                                                            [(unsigned int)lines->PageMask & elementIndex];   // line i: its page, then its slot
            StyledArray_587f90 styled(outerElem);
            int diffTop = styled.rcTop - this->VScrollPos;
            int adjustedTop = diffTop + ry1;
            int adjustedBottom = (styled.rcBottom - this->VScrollPos) + ry1;
            int subIdx;
            int readIdx;   // the same index counted a second time for the bounds-checked read: with subIdx alone the cell walk's code changes (measured)
            if ((adjustedTop <= pt.y) && (adjustedBottom >= pt.y)
                && (subIdx = 0, 0 < styled.count)) {
                readIdx = 0;
                while (subIdx < styled.count && this->HoverElementId == -1) {
                    {
                    StyledTextElement_587f90 local =
                        ((subIdx < styled.count) && (readIdx >= 0) && (styled.data != 0))
                            ? styled.data[readIdx]
                            : *styled.data;
                    if (local.f20 != -1) {
                        ArrayClass2<ArrayClass2<STableCell> >* childData;
                        if ((local.f20 < this->Tables.count) && (local.f20 >= 0) && (this->Tables.data != 0)) {
                            childData = &this->Tables.data[local.f20].cont;   // table i's rows
                        } else {
                            childData = &this->Tables.data->cont;
                        }
                        {
                        int curY; int S = styled.rcTop + ry1;
                        ArrayClass2<ArrayClass2<STableCell> >* cd = childData;
                        int baseX = rect.offsetX - this->HScrollPos;
                        curY = S;
                        cr.m3 = 0;
                        cr.m2 = 0;
                        cr.offsetY = 0;
                        cr.offsetX = 0;
                        int childIndex = 0;
                        if (cd->Count > 0) {
                            int n;
                            do {
                                unsigned int cmask = cd->PageMask;
                                int currentX = baseX;
                                unsigned int k = 0;
                                ArrayClass2<STableCell>* midElemP = &cd->Pages[childIndex >> cd->PageShift][cmask & childIndex];
                                if (0 < midElemP->Count) {
                                    // Left on purpose (measured): the row's cells walked through the int alias container3 (and cq below), as
                                    // HandleLButtonUpLinesInRect 0x00587a80 does; typed through ArrayClass2<STableCell> (a cell's lines, then its rect at +0x1C) the function is
                                    // 944 bytes, not 992, with the cell indexed twice or through one cell pointer.
                                    int container3 = (int)midElemP;
                                    int leafBound;
                                    do {
                                        int leafBase = *(int*)(*(int*)(container3 + 0xc) +
                                            ((int)k >> *(int*)(container3 + 8)) * 4) +
                                            (*(unsigned int*)(container3 + 4) & k) * 0x2c + 0x1c;
                                        int* leaf = (int*)leafBase;
                                        cr.offsetX = leaf[0]; cr.offsetY = leaf[1]; cr.m2 = leaf[2]; cr.m3 = leaf[3];
                                        cr.offsetX += currentX;
                                        cr.m2 += currentX;
                                        cr.m3 += curY;
                                        cr.offsetY += curY;
                                        int* cq = (int*)(container3 + 8); int leafContainer = *(int*)(cq[1] +
                                            ((int)k >> cq[0]) * 4) +
                                            ((unsigned int)cq[-1] & k) * 0x2c;
                                        this->HandleMouseMoveLinesInRect(pt, flags, (ArrayClass2<stub_destroyStyledTextElementsArray>*)leafContainer, cr);   // 0x00587f90; the table cell's own lines
                                        currentX = cr.m2;
                                        k++;
                                        ArrayClass2<STableCell>* nextElemP = &cd->Pages[childIndex >> cd->PageShift][cd->PageMask & childIndex];
                                        leafBound = nextElemP->Count;
                                        container3 = (int)nextElemP;
                                    } while ((int)k < leafBound);
                                }
                                n = cd->Count;
                                curY = cr.m3;
                                childIndex++;
                            } while (childIndex < n);
                        }
                        }
                    } else {
                        if ((local.f18 >= 0) && (local.f18 < this->LinkElements.Count)) {
                            ((CTextureFont*)local.font)->GetHeight();
                            CXSize sz;
                            int h;
                            if (local.f1C != 0) {
                                sz = ((CTextureAnimation*)local.f1C)->Size;
                                h = sz.cy;
                            } else
                                h = ((CTextureFont*)local.font)->GetHeight();
                            int right = (local.f10 - this->HScrollPos) + rect.offsetX;
                            int left = (local.fC - this->HScrollPos) + rect.offsetX;
                            int hTop = adjustedBottom - h;
                            if ((pt.x >= left)
                                && (pt.x < right)
                                && (pt.y >= hTop) && (pt.y < adjustedBottom)) {
                                this->HoverElementId = local.f18;
                            }
                        }
                    }
                    }
                    subIdx = subIdx + 1;
                    readIdx = readIdx + 1;
                }
            }
        }
    }
    return 0;
}
