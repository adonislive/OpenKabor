// ArrayClass2<CXMLDataPtr>::Assure (0x005aac10) -- grows the page table and adds pages to hold newSize data pointers; when an
// allocation fails, frees every page and empties the array (Valid 0). Its array new emits the element ctor's out-of-line copy
// 0x005aad90 (CXMLDataPtr's ctor is inline)
// (Mac ArrayClass2<CXMLDataPtr>::Assure(int); an explicit specialization of ArrayClass2.h's template)
#pragma optimize("t", on)
#include "CXMLDataPtr.h"
#include "ArrayClass2.h"
template<> void ArrayClass2<CXMLDataPtr>::Assure(int newSize)   // 0x005aac10
{
    if (this->Valid == 0)
        return;
    if (newSize <= 0)
        return;
    int requiredBuckets = ((newSize - 1) >> this->PageShift) + 1;
    if (requiredBuckets > this->PageCount) {
        CXMLDataPtr** newBuffer = (CXMLDataPtr**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
            int currentBucketCount = this->PageCount;
            if (currentBucketCount < requiredBuckets) {
                CXMLDataPtr** newSlot = newBuffer + currentBucketCount;
                for (; currentBucketCount < requiredBuckets; currentBucketCount++, newSlot++) {
                    CXMLDataPtr* newBucket = new CXMLDataPtr[this->PageSize];
                    *newSlot = newBucket;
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
    if (this->Valid != 0)
        return;
    int i = 0;
    if (this->PageCount > 0) {
        do {
            CXMLDataPtr* firstElement = this->Pages[i];
            if (firstElement != 0) {
                delete[] firstElement;   // the vector deleting dtor 0x005ab330, through the vtable
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
