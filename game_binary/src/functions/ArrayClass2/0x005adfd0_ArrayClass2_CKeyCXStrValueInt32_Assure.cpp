#include "CHashCXStrInt32.h"   // first, before the optimize pragma: its CKeyCXStrValueInt32 dtor copy takes the binary's /Os form (= ~CXStr 0x00402247, fold; CXStr checklist item 15)
// 0x005adfd0 ArrayClass2<CKeyCXStrValueInt32>::Assure -- grows a bin's page table and adds pages (of 8-byte entries) to hold
// newCapacity entries; when an allocation fails, frees every page and empties the array (Valid 0)
// (Mac ArrayClass2<CKeyCXStrValueInt32>::Assure(int); an explicit specialization)
#pragma optimize("t", on)




template<> void ArrayClass2<CKeyCXStrValueInt32>::Assure(int newCapacity)   // 0x005adfd0
{
    if (this->Valid == 0) return;
    if (newCapacity <= 0) return;

    int requiredBuckets = ((newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CKeyCXStrValueInt32** newBuffer = (CKeyCXStrValueInt32**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CKeyCXStrValueInt32** slot = newBuffer + curCount;
                for (; curCount < requiredBuckets; curCount++, slot++) {
                    CKeyCXStrValueInt32* newBucket = new CKeyCXStrValueInt32[this->PageSize];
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
            CKeyCXStrValueInt32* bucket = this->Pages[i];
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
