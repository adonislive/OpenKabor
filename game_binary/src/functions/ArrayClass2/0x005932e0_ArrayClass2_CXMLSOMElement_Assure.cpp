// 0x005932e0 ArrayClass2<CXMLSOMElement>::Assure (Mac Assure(int)): grows the page table and its pages (new CXMLSOMElement[PageSize],
// 0x2C bytes each) to hold newCapacity_ elements; ArrayClass2<CXMLSOMElement>::SetElementIdx 0x005925c0 and
// ArrayClass2<CXMLSOMElementType>::SetElementIdx 0x00592d40 call it


#pragma optimize("t", on)

// Element (44 B, dtor 0x0058fb50) with the members of its definer (8 CXStr) and an INLINE destructor: each
// delete[] brings its 7 states (as eqgame's unwind entries show).
#include "CXStr.h"


#include "CXMLSOMElement.h"
#include "ArrayClass2.h"
// the element dtor inline here (the original's states under delete[])
// 0x0058fb50 = ??1CXMLSOMElement@@QAE@XZ, this file's out-of-line copy of the inline dtor (compiler_generated.txt)
inline CXMLSOMElement::~CXMLSOMElement()   // 0x0058fb50
{
}

template<> void ArrayClass2<CXMLSOMElement>::Assure(int newCapacity_)   // 0x005932e0
{
    int newCapacity = newCapacity_;
    if (this->Valid == 0) return;
    if (newCapacity <= 0) return;

    int requiredBuckets = ((newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLSOMElement** newBuffer = (CXMLSOMElement**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBuffer == 0) {
            this->Valid = 0;
        } else {
            int copyIndex = 0;
            if (this->PageCount > 0) {
                do {
                    copyIndex++;
                    newBuffer[copyIndex - 1] = this->Pages[copyIndex - 1];
                } while (copyIndex < this->PageCount);
            }

            int curCount = this->PageCount;
            if (curCount < requiredBuckets) {
                CXMLSOMElement** slot = newBuffer + curCount;
                for (; curCount < requiredBuckets; curCount++, slot++) {
                    CXMLSOMElement* newBucket = new CXMLSOMElement[this->PageSize];
                    *slot = newBucket;
                    if (newBucket == 0) {
                        this->Valid = 0;
                        break;
                    }
                }
            }

            if (this->Valid != 0) {
                ::operator delete(this->Pages);  // 0x005c63b3
                this->Pages = newBuffer;
                this->PageCount = requiredBuckets;
            }
        }
    }

    if (this->Valid != 0) return;

    int i = 0;
    if (this->PageCount > 0) {
        do {
            CXMLSOMElement* bucket = this->Pages[i];
            if (bucket != 0) {
                delete[] bucket;
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
