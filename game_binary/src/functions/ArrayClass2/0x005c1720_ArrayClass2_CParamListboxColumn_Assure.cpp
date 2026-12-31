// 0x005c1720 ArrayClass2<CParamListboxColumn>::Assure (ArrayClass2.h's template member): grows the page table to hold n columns,
// each new page a vector new of PageSize columns (0x34 bytes each); on a failed allocation frees every page and empties the array.
// Its object also gives ??_ECParamListboxColumn 0x005c1950 (compiler_generated.txt).


#pragma optimize("t", on)

#include "ArrayClass2.h"
#include "CParamListboxColumn.h"   // the real class

template<> void ArrayClass2<CParamListboxColumn>::Assure(int newItemCount)   // 0x005c1720
{
    if (Valid == 0) return;
    if (newItemCount <= 0) return;

    int requiredArraySize = ((newItemCount - 1) >> PageShift) + 1;

    if (requiredArraySize > PageCount) {
        CParamListboxColumn** newBuffer =
            (CParamListboxColumn**)::operator new(requiredArraySize * 4);  // 0x005c675d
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

            int cur = PageCount;
            if (cur < requiredArraySize) {
                CParamListboxColumn** slot = newBuffer + cur;
                for (; cur < requiredArraySize; cur++, slot++) {
                    CParamListboxColumn* p = new CParamListboxColumn[PageSize];
                    *slot = p;
                    if (p == 0) {
                        Valid = 0;
                        break;
                    }
                }
            }

            if (Valid != 0) {
                ::operator delete(Pages);  // 0x005c63b3
                Pages = newBuffer;
                PageCount = requiredArraySize;
            }
        }
    }

    if (Valid == 0) {
        int i = 0;
        if (PageCount > 0) {
            do {
                CParamListboxColumn* e = Pages[i];
                if (e != 0) {
                    delete[] e;
                }
                i++;
            } while (i < PageCount);
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
}
#pragma optimize("", on)
