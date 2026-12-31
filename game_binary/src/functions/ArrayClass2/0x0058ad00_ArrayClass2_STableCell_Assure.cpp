// Left on purpose: ArrayClass2<STableCell>::Assure (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STableCell has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
// 0x0058ad00 ArrayClass2<STableCell>::Assure (Mac Assure(int)), on the stand-in HashTabOfHT44::resizeHashTableBuckets: grows a table
// row's cells (0x2C bytes each) to hold newCapacity cells; ParseSTMLTable 0x00584540 and STable::operator= 0x0058a610 call it
// Source shape: STableCell's constructor (0x0058ae90) and destructor (0x005898e0) are declared only, so new[] and delete[] call the
// vector constructor / destructor iterators (0x005c6868 / 0x005c64b0), as eqgame


#pragma optimize("t", on)

#include "ArrayClass2.h"
struct stub_destroyStyledTextElementsArray;   // the 0x1c-byte text line
class HT44 {   // the table cell (STableCell, 0x2c): its lines, then four ints (as ArrayClass2/0x0058a5a0)
public:
    HT44();
    ~HT44();
    ArrayClass2<stub_destroyStyledTextElementsArray> Lines;   // +0x00
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
};

struct HashTabOfHT44 {   // ArrayClass2<STableCell> (ArrayClass2.h's field names) under the definer's link name
    int PageSize;        // 0x00
    int PageMask;        // 0x04
    int PageShift;       // 0x08
    HT44** Pages;        // 0x0c
    int Count;           // 0x10
    int PageCount;       // 0x14
    char Valid;          // 0x18

    void resizeHashTableBuckets(int newCapacity);
};

// 0x0058ad00
// Left on purpose: defined on the file-local stand-in -- see the note at the top.
void HashTabOfHT44::resizeHashTableBuckets(int newCapacity)
{
    if (Valid == 0) return;
    if (newCapacity <= 0) return;

    int requiredBuckets = ((newCapacity - 1) >> PageShift) + 1;

    if (requiredBuckets > PageCount) {
        HT44** newBuffer = (HT44**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                HT44** slot = newBuffer + curCount;
                for (; curCount < requiredBuckets; curCount++, slot++) {
                    HT44* newBucket = new HT44[PageSize];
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

    if (Valid != 0) return;

    int i = 0;
    if (PageCount > 0) {
        do {
            HT44* bucket = Pages[i];
            if (bucket != 0) {
                delete[] bucket;
            }
            i++;
        } while (i < PageCount);
    }
    ::operator delete(Pages);  // 0x005c63b3
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
