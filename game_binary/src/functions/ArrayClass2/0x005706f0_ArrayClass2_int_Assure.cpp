// 0x005706f0 ArrayClass2<int>::Assure

#pragma optimize("t", on)

#include "ArrayClass2.h"

// 0x005706f0
template<> void ArrayClass2<int>::Assure(int requiredSize)   // 0x005706f0 (int: the 4-byte element types whose copies the linker folded here)
{
    int index;
    int** newBuckets;

    if (Valid == 0) return;
    if (requiredSize <= 0) return;

    int requiredBuckets = ((requiredSize - 1) >> PageShift) + 1;

    if (requiredBuckets > PageCount) {
        newBuckets = (int**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBuckets == 0) {
            Valid = 0;
        } else {
            index = 0;
            if (PageCount > 0) {
                do {
                    index++;
                    newBuckets[index - 1] = Pages[index - 1];
                } while (index < PageCount);
            }

            index = PageCount;
            if (index < requiredBuckets) {
                int** p = newBuckets + index;
                while (index < requiredBuckets) {
                    int* nb = (int*)::operator new(PageSize << 2);  // 0x005c675d
                    *p = nb;
                    if (nb == 0) {
                        Valid = 0;
                        break;
                    }
                    index++;
                    p++;
                }
            }
            if (Valid != 0) {
                ::operator delete(Pages);  // 0x005c63b3
                Pages = newBuckets;
                PageCount = requiredBuckets;
            }
        }
    }

    if (Valid != 0) return;

    index = 0;
    if (PageCount > 0) {
        do {
            ::operator delete(Pages[index]);  // 0x005c63b3
            index++;
        } while (index < PageCount);
    }
    ::operator delete(Pages);  // 0x005c63b3
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
