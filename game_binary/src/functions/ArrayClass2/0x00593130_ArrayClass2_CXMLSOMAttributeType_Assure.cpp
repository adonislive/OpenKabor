// 0x00593130 ArrayClass2<CXMLSOMAttributeType>::Assure (Mac Assure(int)): grows the page table and its pages (new
// CXMLSOMAttributeType[PageSize], 0x14 bytes each) to hold newSize_ attributes; ArrayClass2<CXMLSOMAttributeType>::SetElementIdx
// 0x00592530 and ArrayClass2<CXMLSOMElementType>::SetElementIdx 0x00592d40 call it. Its body is ArrayClass2<CXMLSOMAttribute>::Assure
// 0x005926a0's with the 0x14-byte element


// Element (20 B, dtor 0x0058fc70) with the members of its definer (5 CXStr) and an INLINE destructor: each
// delete[] brings its 4 states (as eqgame's unwind entries show).
#include "CXStr.h"

#pragma optimize("t", on)



#include "CXMLSOMAttributeType.h"
#include "ArrayClass2.h"
// the element dtor inline here (the original's states under delete[])
// 0x0058fc70 = ??1CXMLSOMAttributeType@@QAE@XZ, this file's out-of-line copy of the inline dtor (compiler_generated.txt)
inline CXMLSOMAttributeType::~CXMLSOMAttributeType()   // 0x0058fc70
{
}

template<> void ArrayClass2<CXMLSOMAttributeType>::Assure(int newSize_)   // 0x00593130
{
    unsigned int newSize = (unsigned int)newSize_;
    if (this->Valid == 0)
        return;
    if ((int)newSize <= 0)
        return;

    int requiredBuckets = ((int)(newSize - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLSOMAttributeType** newBuckets = (CXMLSOMAttributeType**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CXMLSOMAttributeType** slot = newBuckets + cur;
                for (; cur < requiredBuckets; cur++, slot++) {
                    CXMLSOMAttributeType* nb = new CXMLSOMAttributeType[this->PageSize];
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
            CXMLSOMAttributeType* fe = this->Pages[i];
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
