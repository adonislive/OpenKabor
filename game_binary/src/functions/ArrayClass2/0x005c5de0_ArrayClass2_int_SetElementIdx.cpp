// 0x005c5de0 ArrayClass2<int>::SetElementIdx(int, int const&) (the template's member, ArrayClass2.h, Mac-attested for other element
// types; our earlier stand-in: HT_5c5de0::insertValue(int, int*)): stores the element at the index, first growing the array to
// index + 1 (its page table and pages: ::operator new 0x005c675d, ::operator delete 0x005c63b3; on a failed allocation the array is
// freed and left empty); a negative index does nothing
#include "ArrayClass2.h"


#pragma optimize("t", on)


template<> void ArrayClass2<int>::SetElementIdx(int idx, const int& element)   // 0x005c5de0
{
    if (idx < 0) return;
    if (idx >= Count) {
        int newCount = idx + 1;
        if (Valid == 0) goto after_cleanup;
        if (newCount <= 0) goto after_cleanup;

        {
            int requiredBuckets = ((newCount - 1) >> PageShift) + 1;
            if (requiredBuckets > PageCount) {
                int** newBuffer = (int**)::operator new(requiredBuckets * 4);  // 0x005c675d
                if (newBuffer == 0) {
                    Valid = 0;
                } else {
                    int copyIndex = 0;
                    if (PageCount > 0) {
                        do {
                            copyIndex++;
                            newBuffer[copyIndex - 1] = Pages[copyIndex - 1];
                        } while (copyIndex < PageCount);
                    }

                    int curCount = PageCount;
                    if (curCount < requiredBuckets) {
                        int** slot = newBuffer + curCount;
                        for (; curCount < requiredBuckets; curCount++, slot++) {
                            int* newBucket = (int*)::operator new(PageSize * 4);  // 0x005c675d
                            *slot = newBucket;
                            if (newBucket == 0) {
                                Valid = 0;
                                break;
                            }
                        }
                    }

                    if (Valid != 0) {
                        ::operator delete(Pages);  // 0x005c63b3
                        Pages = newBuffer;
                        PageCount = requiredBuckets;
                    }
                }
            }

            if (Valid == 0) {
                int i = 0;
                if (PageCount > 0) {
                    do {
                        ::operator delete(Pages[i]);  // 0x005c63b3
                        i++;
                    } while (i < PageCount);
                }
                ::operator delete(Pages);  // 0x005c63b3
                Pages = 0;
                PageCount = 0;
                Count = 0;
            }
        }

after_cleanup:
        if (Valid != 0) Count = idx + 1;
    }

    if (Valid != 0) {
        Pages[idx >> PageShift][PageMask & idx] = element;
    }
}
