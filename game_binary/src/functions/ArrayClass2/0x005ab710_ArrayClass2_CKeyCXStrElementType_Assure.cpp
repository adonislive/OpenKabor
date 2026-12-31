// 0x005ab710 ArrayClass2<HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType>::Assure -- grows a bin's page table and adds
// pages to hold newCapacity entries; when an allocation fails, frees every page and empties the array (Valid 0)
// (Mac ArrayClass2<HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType>::Assure(int); an explicit specialization)
#include "CXMLDataManager.h"
#pragma optimize("t", on)
template<> void ArrayClass2<HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType>::Assure(int newCapacity)   // 0x005ab710
{
    if (this->Valid == 0) return;
    if (newCapacity <= 0) return;
    int requiredBuckets = ((newCapacity - 1) >> this->PageShift) + 1;
    if (requiredBuckets > this->PageCount) {
        HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType** newBuffer = (HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType** slot = newBuffer + curCount;
                for (; curCount < requiredBuckets; curCount++, slot++) {
                    HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType* newBucket = new HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType[this->PageSize];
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
            HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType* bucket = this->Pages[i];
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
