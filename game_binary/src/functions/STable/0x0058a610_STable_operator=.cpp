// Left on purpose: STable::operator= (this file's name), still defined on the file-local stand-in below under the link
// name name_va.txt / ui_members.txt give it, which its caller ParseSTMLTable 0x00584540 also declares. STable has no class definition
// in include/ (CStmlWnd.h only forward-declares it), so the table's assignment cannot be written as its member yet.
#include "ArrayContainer.h"
struct HashTabOfHE28 { void resizeHashTableForNewIndex(unsigned int newCapacity); };   // definer's declaration (?resizeHashTableForNewIndex@HashTabOfHE28@@QAEXI@Z)
struct HashTabOfHT44 { void resizeHashTableBuckets(int newCapacity); };   // definer's declaration (?resizeHashTableBuckets@HashTabOfHT44@@QAEXH@Z)
struct HashTabOfHE28b { void resizeHashTableForNewIndex(unsigned int newCapacity); };   // definer's declaration (?resizeHashTableForNewIndex@HashTabOfHE28b@@QAEXI@Z)
// 0x0058a610 STable::operator= (MMOBUGS STable& operator=(const STable&), EQClasses.h:6490), on the stand-in HT_L3::CopyFrom: a table takes src's rows
// (ArrayClass2<ArrayClass2<STableCell>>::operator= inline: Assure 0x005899c0, then each row by ArrayClass2<STableCell>'s operator=
// inline (Assure 0x0058ad00), each cell's lines by ArrayClass2<STextLine>'s operator= 0x0058a9c0, inline (Assure 0x0058ab70, each line by STextLine::operator=
// 0x00589f30) and its four ints), then its two strings and six ints, and returns itself; ParseSTMLTable 0x00584540 copies its tables
// (ArrayClass<STable>) with it

#pragma optimize("t", on)

#include "CXStr.h"
#include "ArrayClass2.h"

// Left on purpose: the definer's declaration -- 0x0058a230 (ArrayClass2/0x0058a230_ArrayClass2_STextLine_GetElementRefIdx.cpp) is still defined on HT_1c_t under that link name (name_va.txt), so the call goes through it.
struct HT_1c_t {   // definer's declaration (0x0058a230_ArrayClass2_STextLine_GetElementRefIdx.cpp: ?GetElementRefIdx@HT_1c_t@@QAEHH@Z)
    int GetElementRefIdx(int idx);   // 0x0058a230
};
class STextLine;
// a table cell (STableCell, 0x2c): its lines, then four ints
struct HT_L1 {
    ArrayClass2<STextLine> Lines;   // +0x00
    int field_1c;                   // +0x1c
    int field_20;                   // +0x20
    int field_24;                   // +0x24
    int field_28;                   // +0x28
};

// Left on purpose: see the note at the top of this file. HT_L3 is the table (0x3c) under the definer's link name: its rows (each an
// ArrayClass2 of cells), then two strings and six ints.
struct HT_L3 {
    ArrayClass2<ArrayClass2<HT_L1> > Rows;   // +0x00
    CXStr cxstr1;                             // +0x1c
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    CXStr cxstr2;                             // +0x38

    void* CopyFrom(void* srcParam);   // 0x0058a610
};


void* HT_L3::CopyFrom(void* srcParam)   // 0x0058a610
{
    HT_L3* src = (HT_L3*)srcParam;
    if (this != src) {
        ((HashTabOfHE28*)&Rows)->resizeHashTableForNewIndex(0); // 0x005899c0
        if (Rows.Pages != 0) {
            Rows.Count = 0;
        }
        if (src->Rows.Count != 0) {
            ((HashTabOfHE28*)&Rows)->resizeHashTableForNewIndex(src->Rows.Count); // 0x005899c0
            if (Rows.Valid) {
                int i = 0;
                if (src->Rows.Count > 0) {
                    do {
                        ArrayClass2<HT_L1>* srcEntry = &src->Rows.Pages[i >> src->Rows.PageShift][src->Rows.PageMask & i];
                        ArrayClass2<HT_L1>* destEntry = &Rows.Pages[i >> Rows.PageShift][Rows.PageMask & i];
                        if (destEntry != srcEntry) {
                            ((HashTabOfHT44*)(destEntry))->resizeHashTableBuckets(0); // 0x0058ad00
                            if (destEntry->Pages != 0) {
                                destEntry->Count = 0;
                            }
                            if (srcEntry->Count != 0) {
                                ((HashTabOfHT44*)(destEntry))->resizeHashTableBuckets(srcEntry->Count); // 0x0058ad00
                                if (destEntry->Valid) {
                                    int j = 0;
                                    if (srcEntry->Count > 0) {
                                        do {
                                            HT_L1* srcSub = &srcEntry->Pages[j >> srcEntry->PageShift][srcEntry->PageMask & j];
                                            HT_L1* destSub = &destEntry->Pages[j >> destEntry->PageShift][destEntry->PageMask & j];
                                            if (destSub != srcSub) {
                                                ((HashTabOfHE28b*)&destSub->Lines)->resizeHashTableForNewIndex(0); // 0x0058ab70
                                                if (destSub->Lines.Pages != 0) {
                                                    destSub->Lines.Count = 0;
                                                }
                                                if (srcSub->Lines.Count != 0) {
                                                    ((HashTabOfHE28b*)&destSub->Lines)->resizeHashTableForNewIndex(srcSub->Lines.Count); // 0x0058ab70
                                                    if (destSub->Lines.Valid) {
                                                        int k = 0;
                                                        if (srcSub->Lines.Count > 0) {
                                                            do {
                                                                ((ArrayContainer*)((((HT_1c_t*)&destSub->Lines)->GetElementRefIdx(k))))->copyStyledTextArray((((HT_1c_t*)&srcSub->Lines)->*(int* (HT_1c_t::*)(int))&HT_1c_t::GetElementRefIdx)(k)); // 0x00589f30; 0x0058a230 (2; definer returns int, the caller's int* kept)
                                                                k++;
                                                            } while (k < srcSub->Lines.Count);
                                                        }
                                                    }
                                                    destSub->Lines.Count = srcSub->Lines.Count;
                                                }
                                            }
                                            j++;
                                            destSub->field_1c = srcSub->field_1c;
                                            destSub->field_20 = srcSub->field_20;
                                            destSub->field_24 = srcSub->field_24;
                                            destSub->field_28 = srcSub->field_28;
                                        } while (j < srcEntry->Count);
                                    }
                                }
                                destEntry->Count = srcEntry->Count;
                            }
                        }
                        i++;
                    } while (i < src->Rows.Count);
                }
            }
            Rows.Count = src->Rows.Count;
        }
    }
    ((CXStr*)(&cxstr1))->operator=(*(CXStr*)(&src->cxstr1)); // 0x00576140
    field_20 = src->field_20;
    field_24 = src->field_24;
    field_28 = src->field_28;
    field_2c = src->field_2c;
    field_30 = src->field_30;
    field_34 = src->field_34;
    ((CXStr*)(&cxstr2))->operator=(*(CXStr*)(&src->cxstr2)); // 0x00576140
    return this;
}

#pragma optimize("", on)
