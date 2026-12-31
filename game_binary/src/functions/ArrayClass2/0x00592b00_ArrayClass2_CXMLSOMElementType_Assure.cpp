// 0x00592b00 ArrayClass2<CXMLSOMElementType>::Assure -- grows the page table / pages to hold n elements
// The shape of ArrayClass2<CXMLSOMAttributeType>::Assure 0x00593130; here the element is 112 bytes (count * 0x70 + 4),
// its ctor 0x00592c90, its dtor 0x0058f9d0.


// The element (112 bytes, CXMLSOMElementType, dtor 0x0058f9d0) with an inline destructor:
// each `delete[] fe` brings its 8 states (the original's unwind entries 1-8 have no action).
#include "CXStr.h"


#pragma optimize("t", on)



#include "CXMLSOMElementType.h"
#include "CXMLSOMAttributeType.h"   // (placement): the element types complete, so the ~ArrayClass2<CXMLSOMAttributeType> / <CXMLSOMElement> copies this file emits for its unwind destroy their elements as the binary's 0x00591cf0 / 0x00591d60 do (incomplete, delete[] freed the pages only)
#include "CXMLSOMElement.h"
#include "ArrayClass2.h"
// the element dtor inline here (the original's states under delete[])
// 0x0058f9d0 ~CXMLSOMElementType, inline as in the original (its out-of-line copy: compiler_generated.txt)
inline CXMLSOMElementType::~CXMLSOMElementType()   // 0x0058f9d0
{
}

template<> void ArrayClass2<CXMLSOMElementType>::Assure(int newSize_)   // 0x00592b00
{
    unsigned int newSize = (unsigned int)newSize_;
    if (this->Valid == 0)
        return;
    if ((int)newSize <= 0)
        return;

    int requiredBuckets = ((int)(newSize - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLSOMElementType** newBuckets = (CXMLSOMElementType**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CXMLSOMElementType** slot = newBuckets + cur;
                for (; cur < requiredBuckets; cur++, slot++) {
                    CXMLSOMElementType* nb = new CXMLSOMElementType[this->PageSize];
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
            CXMLSOMElementType* fe = this->Pages[i];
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
