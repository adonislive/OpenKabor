// Left on purpose: ArrayClass2<ArrayClass2<STableCell>>::Assure (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STableCell has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
// 0x005899c0 ArrayClass2<ArrayClass2<STableCell>>::Assure (Mac Assure(int)), on the stand-in HashTabOfHE28::resizeHashTableForNewIndex:
// grows a table's rows (each an ArrayClass2<STableCell>, 0x1C bytes) to hold newCapacity rows; ParseSTMLTable 0x00584540 and
// STable::operator= 0x0058a610 call it. The row's constructor is 0x005ab670 (ArrayClass2's inline one, made here for the new[]), its
// destructor 0x0058a5a0


#pragma optimize("t", on)
#include "ArrayClass2.h"   // the element ctor 0x005ab670 is ArrayClass2's default ctor (the init inline)

class STableCell;
struct HT_5ab670 {   // ArrayClass2<STableCell> (a table's row of cells) under its ctor / dtor link names
    ArrayClass2<STableCell> Cells;   // ArrayClass2.h's 0x1C bytes
    // 0x005ab670
    HT_5ab670() {}   // Cells' inline ctor (the init 0x00592840 inline); 0x005ab670: emitted here as the original's TU did for its new[]
    ~HT_5ab670();
};

// Left on purpose: HashTabOfHE28 is ArrayClass2<ArrayClass2<STableCell>>, the stand-in this file's function is defined on
// (?resizeHashTableForNewIndex@HashTabOfHE28@@QAEXI@Z, name_va.txt); ParseSTMLTable 0x00584540 calls it under that name (see the note at the top).
struct HashTabOfHE28 {
    int PageSize;          // ArrayClass2.h's field names
    unsigned int PageMask;
    int PageShift;
    HT_5ab670** Pages;
    int Count;
    int PageCount;
    char Valid;

    void resizeHashTableForNewIndex(unsigned int newCapacity);
};

// 0x005899c0
// Left on purpose: defined on the file-local stand-in -- see the note at the top.
void HashTabOfHE28::resizeHashTableForNewIndex(unsigned int newCapacity)
{
    if (this->Valid == 0)
        return;
    if ((int)newCapacity <= 0)
        return;

    int requiredBuckets = ((int)(newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        HT_5ab670** newBucketArray = (HT_5ab670**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBucketArray == 0) {
            this->Valid = 0;
        } else {
            int copyIndex = 0;
            if (this->PageCount > 0) {
                do {
                    copyIndex++;
                    newBucketArray[copyIndex - 1] = this->Pages[copyIndex - 1];
                } while (copyIndex < this->PageCount);
            }

            int currentBucketCount = this->PageCount;
            if (currentBucketCount < requiredBuckets) {
                HT_5ab670** newSlot = newBucketArray + currentBucketCount;
                while (currentBucketCount < requiredBuckets) {
                    HT_5ab670* newBucket = new HT_5ab670[this->PageSize];
                    *newSlot = newBucket;
                    if (newBucket == 0) {
                        this->Valid = 0;
                        break;
                    }
                    currentBucketCount++;
                    newSlot++;
                }
            }

            if (this->Valid != 0) {
                ::operator delete(this->Pages);  // 0x005c63b3
                this->Pages = newBucketArray;
                this->PageCount = requiredBuckets;
            }
        }
    }

    if (this->Valid != 0)
        return;

    int i = 0;
    if (this->PageCount > 0) {
        do {
            HT_5ab670* firstElement = this->Pages[i];
            if (firstElement != 0) {
                delete[] firstElement;
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
// Link-steering item, NOT recovered source (owner helper of the de-define row 0x00589b50; replaces the twin
// dtor_ArrayClass2_StmlElement_t_key): the real ~ArrayClass2<SLinkInfo> 0x00589b50 (ArrayClass2.h, Reset inline), made out of line here
// right after this file's function by the never-called helper below (/OPT:REF drops it). With the copies of 0x00580dd0 /
// 0x00580f90 de-defined, this object's copy is the only one: at eqgame's place, no fold involved.
struct SLinkInfo { char pad[0x10]; ~SLinkInfo(); };   // the 0x10-byte element: dtor 0x005841e0 (??1SLinkInfo@@QAE@XZ)
#pragma inline_depth(0)
void tu_context_005899c0_1(ArrayClass2<SLinkInfo>* p) { p->ArrayClass2<SLinkInfo>::~ArrayClass2(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
