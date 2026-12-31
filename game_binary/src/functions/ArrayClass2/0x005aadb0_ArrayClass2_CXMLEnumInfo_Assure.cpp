// 0x005aadb0 ArrayClass2<CXMLEnumInfo>::Assure -- grows the page table and adds pages (of 0x20-byte enumerations) to hold newCapacity
// enumerations; when an allocation fails, frees every page and empties the array (Valid 0)
// (Mac ArrayClass2<CXMLEnumInfo>::Assure(int); an explicit specialization of ArrayClass2.h's template)
#pragma optimize("t", on)

// The element (0x20 bytes, dtor 0x0059d1e0) has an inline destructor here: each delete[] brings its one EH state, as in the original.
#include "CXMLEnumInfo.h"
#include "ArrayClass2.h"
// the element dtor inline here (the original's states under delete[])
// 0x0059d1e0 = ??1CXMLEnumInfo@@QAE@XZ, this file's out-of-line copy of the inline dtor (compiler_generated.txt)
inline CXMLEnumInfo::~CXMLEnumInfo()   // 0x0059d1e0
{
}

template<> void ArrayClass2<CXMLEnumInfo>::Assure(int newCapacity)   // 0x005aadb0
{
    if (this->Valid == 0) return;
    if (newCapacity <= 0) return;

    int requiredBuckets = ((newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLEnumInfo** newBuffer = (CXMLEnumInfo**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CXMLEnumInfo** slot = newBuffer + curCount;
                for (; curCount < requiredBuckets; curCount++, slot++) {
                    CXMLEnumInfo* newBucket = new CXMLEnumInfo[this->PageSize];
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
            CXMLEnumInfo* bucket = this->Pages[i];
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
