// Left on purpose: ArrayClass2<STempTableRow>::Assure (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STempTableRow has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
// 0x005896d0 ArrayClass2<STempTableRow>::Assure (Mac Assure(int)), on the stand-in HashTabOfHT40::resizeHashTableForNewSize: grows
// ParseSTMLTable 0x00584540's rows (the page table, then pages of new STempTableRow[PageSize]) to hold count rows; the row's
// constructor STempTableRow::STempTableRow 0x00589860 is defined below as HT40's (its cells, Unknown1C 0, BGColor and Height -1)

// Left on purpose: HT40 is STempTableRow (0x28 bytes), a stand-in under its link names: its ctor 0x00589860 is defined below as
// ??0HT40@@QAE@XZ and its dtor 0x00589ec0 as ??1HT40@@QAE@XZ (name_va.txt); ParseSTMLTable 0x00584540 deletes rows as HT40 (see the note at the top).
#include "ArrayClass2.h"
class STempTableCell;
struct HT40 {
    ArrayClass2<STempTableCell> Cells;   // +0x00 the row's cells (ArrayClass2.h's inline ctor: pages of 0x20)
    int  Unknown1C;                       // +0x1C (the ctor clears it; ParseSTMLTable does not read it)
    int  BGColor;                         // +0x20 the TR tag's BGCOLOR (ParseSTMLTable)
    int  Height;                          // +0x24 the row's height (ParseSTMLTable)
    HT40();
    ~HT40();
};

#pragma optimize("t", on)

// Left on purpose: HashTabOfHT40 is ArrayClass2<STempTableRow>, the stand-in this file's function is defined on
// (?resizeHashTableForNewSize@HashTabOfHT40@@QAEXI@Z, name_va.txt); ParseSTMLTable 0x00584540 calls it under that name (see the note at the top).
struct HashTabOfHT40 {   // ArrayClass2.h's field names
    int PageSize;
    unsigned int PageMask;
    int PageShift;
    HT40** Pages;
    int Count;
    int PageCount;
    char Valid;

    void resizeHashTableForNewSize(unsigned int newCapacity);
};

// 0x005896d0
// Left on purpose: defined on the file-local stand-in -- see the note at the top.
void HashTabOfHT40::resizeHashTableForNewSize(unsigned int newCapacity)
{
    if (this->Valid == 0)
        return;
    if ((int)newCapacity <= 0)
        return;

    int requiredBuckets = ((int)(newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        HT40** newBucketArray = (HT40**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                HT40** newSlot = newBucketArray + currentBucketCount;
                while (currentBucketCount < requiredBuckets) {
                    HT40* newBucket = new HT40[this->PageSize];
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
            HT40* firstElement = this->Pages[i];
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

// 0x00589860   (defined after the resize so its section follows it in the object, as eqgame)
HT40::HT40()
{
    Unknown1C = 0;
    BGColor = -1;
    Height = -1;
}

#pragma optimize("", on)
