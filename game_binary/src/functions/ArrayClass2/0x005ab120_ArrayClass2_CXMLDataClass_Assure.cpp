// 0x005ab120 ArrayClass2<CXMLDataClass>::Assure -- grows the page table and adds pages (of 0x2C-byte classes) to hold newCapacity
// classes; when an allocation fails, frees every page and empties the array (Valid 0)
// (Mac ArrayClass2<CXMLDataClass>::Assure(int); an explicit specialization of ArrayClass2.h's template)
#pragma optimize("t", on)

// The element (0x2C bytes, dtor 0x0059d280) has an inline destructor here: each delete[] brings its two EH states, as in the original.
#include "CXMLDataClass.h"
#include "ArrayClass2.h"
// the element dtor inline here (the original's states under delete[])
// 0x0059d280 = ??1CXMLDataClass@@QAE@XZ, this file's out-of-line copy of the inline dtor (compiler_generated.txt)
inline CXMLDataClass::~CXMLDataClass()   // 0x0059d280
{
}

template<> void ArrayClass2<CXMLDataClass>::Assure(int newCapacity)   // 0x005ab120
{
    if (this->Valid == 0) return;
    if (newCapacity <= 0) return;

    int requiredBuckets = ((newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLDataClass** newBuffer = (CXMLDataClass**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CXMLDataClass** slot = newBuffer + curCount;
                for (; curCount < requiredBuckets; curCount++, slot++) {
                    CXMLDataClass* newBucket = new CXMLDataClass[this->PageSize];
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
            CXMLDataClass* bucket = this->Pages[i];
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
