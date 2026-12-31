// 0x005894a0 ArrayClass2<STempTableCell>::Assure (Mac Assure(int)): grows the page table and its pages (each new STempTableCell[PageSize])
// to hold count cells; ParseSTMLTable 0x00584540 collects a TR's cells in it. A cell is 0x28 bytes, a CXStr and nine ints; its
// constructor STempTableCell::STempTableCell 0x00589630 is defined below

#include "STempTableCell.h"
#include "ArrayClass2.h"

#pragma optimize("t", on)

// 0x005894a0 (was the stand-in HashTab40::resizeHashTableBuckets(unsigned int) with its own copy of the array's fields)
template<> void ArrayClass2<STempTableCell>::Assure(int count)
{
    if (this->Valid == 0)
        return;
    if (count <= 0)
        return;

    int requiredBuckets = ((count - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        STempTableCell** newBucketArray = (STempTableCell**)::operator new(requiredBuckets * 4);  // 0x005c675d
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
                STempTableCell** newSlot = newBucketArray + currentBucketCount;
                while (currentBucketCount < requiredBuckets) {
                    STempTableCell* newBucket = new STempTableCell[this->PageSize];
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
            STempTableCell* firstElement = this->Pages[i];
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

// 0x00589630 -- (in-object order, row 0x00589660): defined after Assure 0x005894a0, as eqgame
// places it (0x005894a0, then 0x00589630, then ~RowArr 0x00589660); was defined first, so its COMDAT came before the main
STempTableCell::STempTableCell()   // 0x00589630
{
    Unknown04 = 0; Unknown08 = 0;
    Unknown0C = 1; Unknown10 = 1;
    Unknown14 = -1; Unknown18 = -1; Unknown1C = -1; Unknown20 = -1; Unknown24 = -1;
}
// Link-steering item, NOT recovered source (owner helper of the de-define row 0x00589660; replaces the twin
// dtor_RowArr_key): ~RowArr as ParseSTMLTable 0x00584540 defines it (its RowArr : SoeArr, here with SoeArr's fields at the same
// offsets; the body unchanged), made out of line right after this file's two functions by the never-called helper below (/OPT:REF
// drops it). With 0x00584540's copy de-defined, this object's copy is the only one: at eqgame's place, no fold involved.
struct HT40 { ArrayClass2<STempTableCell> Cells; int Unknown1C; int BGColor; int Height; ~HT40(); };   // the 0x28-byte table row (its cells, then as 0x005896d0): dtor 0x00589ec0 (??1HT40@@QAE@XZ)
// Link-steering item, NOT recovered source: RowArr is ParseSTMLTable's rows array, made out of line here.
struct RowArr {   // 0x00584540's rows array (RowArr : SoeArr there)
    int PageSize; unsigned int PageMask; int PageShift; HT40** Pages; int Count; int PageCount; int Valid;   // ArrayClass2.h's field names
    ~RowArr() {   // 0x00589660
        int i = 0;
        if (PageCount > 0) do {
            HT40* p = Pages[i];
            delete[] p;
            i++;
        } while (i < PageCount);
        ::operator delete(Pages); Pages = 0; PageCount = 0; Count = 0;
    }
};
#pragma inline_depth(0)
void tu_context_005894a0_1(RowArr* p) { p->RowArr::~RowArr(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
