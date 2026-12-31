// 0x0058aee0 ArrayClass2<SLinkInfo>::Assure (Mac Assure(int); was ArrayClass2<StmlElement_t>, our earlier name for the link
// element): grows CStmlWnd's LinkElements (the page table, then pages of new link elements, 0x10 bytes each) to hold newSize_ links;
// ParseSTML 0x005826a0 and ParseSTMLTable 0x00584540 call it. Its body is ArrayClass2<CXStr>::Assure 0x00578880's with the 0x10-byte
// element


struct StmlPageEntry_0x588fa0 {
    int a, b, c, d;   // 16 bytes
    StmlPageEntry_0x588fa0();
    ~StmlPageEntry_0x588fa0();
};

#pragma optimize("t", on)
#include "CXStr.h"
#include "ArrayClass2.h"
struct SLinkInfo;   // the link element (CStmlWnd.h; 0x10 B)
inline StmlPageEntry_0x588fa0::~StmlPageEntry_0x588fa0()   // = the element dtor 0x005841e0 (/Ot; the CXStr at +8) -- fold line
{
    if (c) ((CXStr*)&c)->FreeRep(c);
    c = 0;
}

// Left on purpose (measured): the body reads this through ElemArray, whose page table holds this file's local element
// StmlPageEntry_0x588fa0 (SLinkInfo's layout; CStmlWnd.h only forward-declares SLinkInfo); on this->Pages (SLinkInfo**) the element
// pointers do not convert (the compile stops at the first one).
struct ElemArray {   // ArrayClass2.h's field names
    int      PageSize;     // 0x00
    int      PageMask;     // 0x04
    int      PageShift;    // 0x08
    StmlPageEntry_0x588fa0** Pages;        // 0x0c
    int      Count;        // 0x10
    int      PageCount;    // 0x14
    char     Valid;        // 0x18
};

// 0x0058aee0
template<> void ArrayClass2<SLinkInfo>::Assure(int newSize_)   // 0x0058aee0: the body on its typed view ElemArray, as ArrayClass2<CXStr>::Assure 0x00578880
{
    ElemArray* const self_ = (ElemArray*)this;
    unsigned int newSize = (unsigned int)newSize_;
    if (self_->Valid == 0)
        return;
    if ((int)newSize <= 0)
        return;

    int requiredBuckets = ((int)(newSize - 1) >> self_->PageShift) + 1;

    if (requiredBuckets > self_->PageCount) {
        StmlPageEntry_0x588fa0** newBuckets = (StmlPageEntry_0x588fa0**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBuckets == 0) {
            self_->Valid = 0;
        } else {
            int copyIndex = 0;
            if (self_->PageCount > 0) {
                do {
                    copyIndex++;
                    newBuckets[copyIndex - 1] = self_->Pages[copyIndex - 1];
                } while (copyIndex < self_->PageCount);
            }

            int cur = self_->PageCount;
            if (cur < requiredBuckets) {
                StmlPageEntry_0x588fa0** slot = newBuckets + cur;
                for (; cur < requiredBuckets; cur++, slot++) {
                    StmlPageEntry_0x588fa0* nb = new StmlPageEntry_0x588fa0[self_->PageSize];
                    *slot = nb;
                    if (nb == 0) {
                        self_->Valid = 0;
                        break;
                    }
                }
            }

            if (self_->Valid != 0) {
                ::operator delete(self_->Pages);  // 0x005c63b3
                self_->Pages = newBuckets;
                self_->PageCount = requiredBuckets;
            }
        }
    }

    if (self_->Valid != 0)
        return;

    int i = 0;
    if (self_->PageCount > 0) {
        do {
            StmlPageEntry_0x588fa0* fe = self_->Pages[i];
            if (fe != 0) {
                delete[] fe;
            }
            i++;
        } while (i < self_->PageCount);
    }
    ::operator delete(self_->Pages);  // 0x005c63b3
    self_->Pages = 0;
    self_->PageCount = 0;
    self_->Count = 0;
}
