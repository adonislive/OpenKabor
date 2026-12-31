#include "CXStr.h"
#pragma optimize("t", on)   // /Ot from here: CXStr's array-deleting dtor ??_ECXStr (made at the first delete[] of a CXStr) takes the binary's /Ot form (CXStr checklist item 15)
// 0x00578880 ArrayClass2<CXStr>::Assure -- grows the page table / pages to hold n strings
// (an explicit specialization; the body works on its typed view)
#include "ArrayClass2.h"



#pragma optimize("t", on)


template<> void ArrayClass2<CXStr>::Assure(int newSize_)   // 0x00578880
{
    unsigned int newSize = (unsigned int)newSize_;
    if (this->Valid == 0)
        return;
    if ((int)newSize <= 0)
        return;

    int requiredBuckets = ((int)(newSize - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXStr** newBuckets = (CXStr**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                CXStr** slot = newBuckets + cur;
                for (; cur < requiredBuckets; cur++, slot++) {
                    CXStr* nb = new CXStr[this->PageSize];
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
            CXStr* fe = this->Pages[i];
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
