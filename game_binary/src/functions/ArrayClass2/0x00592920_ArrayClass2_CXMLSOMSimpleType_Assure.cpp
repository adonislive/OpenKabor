// 0x00592920 ArrayClass2<CXMLSOMSimpleType>::Assure -- grows the page table / pages to hold n elements
// The shape of ArrayClass2<CXMLSOMElementType>::Assure 0x00592b00; here the element is 44 bytes (count * 0x2c + 4),
// its ctor 0x00592ab0, its dtor 0x0058ff40.


// The element (44 bytes, CXMLSOMSimpleType, dtor 0x0058ff40) with an inline destructor:
// each `delete[] fe` brings its 4 states (the original's unwind entries 1-4 have no action).
#include "CXStr.h"


#pragma optimize("t", on)



#include "CXMLSOMSimpleType.h"
#include "ArrayClass2.h"
// the element dtor inline here (the original's states under delete[])
// 0x0058ff40 ~CXMLSOMSimpleType, inline as in the original (its out-of-line copy: compiler_generated.txt, producer 0x0058dc90)
inline CXMLSOMSimpleType::~CXMLSOMSimpleType()   // 0x0058ff40
{
}

template<> void ArrayClass2<CXMLSOMSimpleType>::Assure(int newSize_)   // 0x00592920
{
    unsigned int newSize = (unsigned int)newSize_;
    if (this->Valid == 0)
        return;
    if ((int)newSize <= 0)
        return;

    int requiredBuckets = ((int)(newSize - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLSOMSimpleType** newBuckets = (CXMLSOMSimpleType**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CXMLSOMSimpleType** slot = newBuckets + cur;
                for (; cur < requiredBuckets; cur++, slot++) {
                    CXMLSOMSimpleType* nb = new CXMLSOMSimpleType[this->PageSize];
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
            CXMLSOMSimpleType* fe = this->Pages[i];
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
