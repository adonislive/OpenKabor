// 0x0059cee0 ArrayClass2<int>::operator= (Mac's ArrayClass2<unsigned int>::operator=, PPC's ArrayClass2<unsigned long>): the copy of a
// 4-byte id array (CParamScreen / CParamPage Pieces, CParamTabBox Pages, in XMLParamAlloc 0x005ae160): Assure(0) 0x005706f0,
// then the source's elements page by page and its count; returns this. On the stand-in ArrayClass2_b (the note below).

#pragma optimize("t", on)

#include "ArrayClass2.h"   // the real template (object-equal; was a local declaration of it: 0x005706f0)
// Left on purpose: 0x0059cee0 is an ArrayClass2 copy (our earlier name: copyArrayClassData) with the shape of
// ArrayClass2.h's ArrayClass2<int>::operator= (Assure(0), then the element copy); ArrayClass2.h defines that specialization
// inline (the Screen / TabBox / Page ctors inline it), so this out-of-line copy keeps its stand-in and the link name name_va.txt
// gives it.
// Left on purpose: see the note above.
struct ArrayClass2_b {
    int PageSize;
    unsigned int PageMask;
    int PageShift;
    int** Pages;
    int Count;
    int PageCount;
    char Valid;

    void* copyArrayClassData(ArrayClass2_b* srcArray);   // 0x0059cee0
};

void* ArrayClass2_b::copyArrayClassData(ArrayClass2_b* srcArray)   // 0x0059cee0
{
    ArrayClass2_b* src = srcArray;
    int index;
    int** newBuckets;
    int requiredSize;
    int i;
    int destIndex;

    if (this == srcArray) goto LAB_0059d05c;

    ((ArrayClass2<int>*)this)->Assure(0);   // 0x005706f0
    if (Pages != 0) {
        Count = 0;
    }
    requiredSize = srcArray->Count;
    if (requiredSize == 0) goto LAB_0059d05c;

    if (Valid == 0) goto LAB_0059d04c;
    if (requiredSize <= 0) {
LAB_0059cffe:
        if (Valid == 0) goto LAB_0059d04c;
    }
    else {
        int requiredBuckets = ((requiredSize - 1) >> PageShift) + 1;

        if (requiredBuckets > PageCount) {
            newBuckets = (int**)::operator new(requiredBuckets * 4);  // 0x005c675d
            if (newBuckets == 0) {
                Valid = 0;
                goto LAB_0059cfc0;
            }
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
                goto LAB_0059cfc0;
            }
LAB_0059cfc7:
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
            goto LAB_0059cffe;
        }
LAB_0059cfc0:
        if (Valid == 0) goto LAB_0059cfc7;
    }

    i = 0;
    if (0 < src->Count) {
        while (i < src->Count) {
            destIndex = PageMask & (unsigned int)i;
            index = src->PageMask & (unsigned int)i;
            Pages[i >> PageShift][destIndex] =
                src->Pages[i >> src->PageShift][index];
            i++;
        }
    }
LAB_0059d04c:
    Count = src->Count;
LAB_0059d05c:
    return this;
}

