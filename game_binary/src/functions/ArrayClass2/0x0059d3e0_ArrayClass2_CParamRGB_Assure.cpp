// (kept-copy check): CParamRGB.h now after #pragma optimize("t", on), as in the producers 0x005b2540 /
// 0x005b2670, so the copies this file emits (??1CParamClass, ??_GCParamClass, ??1CParamRGB) take the binary's forms;
// CXStr.h first, before the pragma, as in 0x005b2540. (Was: #include "CParamRGB.h" first, the pragma at the function.)
#include "CXStr.h"
#pragma optimize("t", on)
#include "CParamRGB.h"   // the real element class
// 0x0059d3e0 ArrayClass2<CParamRGB>::Assure (Mac, PPC; our earlier name: ItemContainer_resizeItemArray)



#include "ArrayClass2.h"   // the real array

#pragma optimize("t", on)

template<> void ArrayClass2<CParamRGB>::Assure(int newSize)   // 0x0059d3e0
{
    if (this->Valid == 0)
        return;
    if (newSize <= 0)
        return;

    int requiredBuckets = ((newSize - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CParamRGB** newBuffer = (CParamRGB**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CParamRGB** newSlot = newBuffer + currentBucketCount;
                for (; currentBucketCount < requiredBuckets; currentBucketCount++, newSlot++) {
                    CParamRGB* newBucket = new CParamRGB[this->PageSize];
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
            CParamRGB* firstElement = this->Pages[i];
            if (firstElement != 0) {
                delete[] firstElement;   // was firstElement->release(3) -- vtable slot 0, the compiler-generated ??_ECParamRGB@@UAEPAXI@Z (0x0059d890, emitted here)
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
