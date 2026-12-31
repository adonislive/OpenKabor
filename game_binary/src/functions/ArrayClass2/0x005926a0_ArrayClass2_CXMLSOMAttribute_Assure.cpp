// 0x005926a0 ArrayClass2<CXMLSOMAttribute>::Assure -- grows the page table / pages to hold n attributes
// The shape of ArrayClass2<CXStr>::Assure 0x00578880 and ArrayClass2<SLinkInfo>::Assure 0x0058aee0; here the element is
// 8 bytes (count * 8 + 4).


#include "CXStr.h"
#include "CXMLSOMAttribute.h"
#include "ArrayClass2.h"
// the element dtor inline here (the original's state under delete[])
// 0x00402574 = ??1CXMLSOMAttribute@@QAE@XZ, this file's out-of-line copy of the inline dtor (compiler_generated.txt)
inline CXMLSOMAttribute::~CXMLSOMAttribute()   // 0x00402574
{
}

#pragma optimize("t", on)



template<> void ArrayClass2<CXMLSOMAttribute>::Assure(int newSize_)   // 0x005926a0
{
    unsigned int newSize = (unsigned int)newSize_;
    if (this->Valid == 0)
        return;
    if ((int)newSize <= 0)
        return;

    int requiredBuckets = ((int)(newSize - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLSOMAttribute** newBuckets = (CXMLSOMAttribute**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBuckets == 0) {
            this->Valid = 0;
        } else {
            int copyIndex = 0;
            if (this->PageCount > 0) {
                do {
                    copyIndex++;
                    newBuckets[copyIndex - 1] = this->Pages[copyIndex - 1];
                } while (copyIndex < this->PageCount);
            }

            int cur = this->PageCount;
            if (cur < requiredBuckets) {
                CXMLSOMAttribute** slot = newBuckets + cur;
                for (; cur < requiredBuckets; cur++, slot++) {
                    CXMLSOMAttribute* nb = new CXMLSOMAttribute[this->PageSize];
                    *slot = nb;
                    if (nb == 0) {
                        this->Valid = 0;
                        break;
                    }
                }
            }

            if (this->Valid != 0) {
                ::operator delete(this->Pages);  // 0x005c63b3
                this->Pages = newBuckets;
                this->PageCount = requiredBuckets;
            }
        }
    }

    if (this->Valid != 0)
        return;

    int i = 0;
    if (this->PageCount > 0) {
        do {
            CXMLSOMAttribute* fe = this->Pages[i];
            if (fe != 0) {
                delete[] fe;
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
// Link-steering item, NOT recovered source: eqgame's run after
// Assure holds ArrayClass2<CXStr>::Init (0x00592840, ArrayClass2.h's inline init). The helper is never called (/OPT:REF drops
// it); at inline_depth(0) the call stays a call; the template member is instantiated at the end of the file ("t", as the file).
#pragma inline_depth(0)
void tu_context_005926a0_1(ArrayClass2<CXStr>* p, int n) { p->Init(n); }   // 0x00592840; Link-steering item, NOT recovered source
#pragma inline_depth()
