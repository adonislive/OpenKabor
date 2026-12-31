// 0x0059d560 ArrayClass2<CParamFrame>::Assure (Mac, PPC; our earlier name: ItemContainer_resizeItemArray): as
// ArrayClass2<CParamRGB>::Assure 0x0059d3e0, for the 0xE8-byte CParamFrame elements


#include "CParamFrame.h"   // the real element class

#include "ArrayClass2.h"   // the real array

#pragma optimize("t", on)

template<> void ArrayClass2<CParamFrame>::Assure(int newSize)   // 0x0059d560
{
    if (this->Valid == 0)
        return;
    if (newSize <= 0)
        return;

    int requiredBuckets = ((newSize - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CParamFrame** newBuffer = (CParamFrame**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CParamFrame** newSlot = newBuffer + currentBucketCount;
                for (; currentBucketCount < requiredBuckets; currentBucketCount++, newSlot++) {
                    CParamFrame* newBucket = new CParamFrame[this->PageSize];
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
            CParamFrame* firstElement = this->Pages[i];
            if (firstElement != 0) {
                delete[] firstElement;   // was firstElement->release(3) -- vtable slot 0, the compiler-generated ??_ECParamFrame@@UAEPAXI@Z (0x0059d8f0, emitted here)
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
