#include "ArrayContainer.h"

// 0x00589ec0 STempTableRow::~STempTableRow (MMOBUGS ~STempTableRow()), on the stand-in HT40::~HT40: a table row's temporary record
// (ParseSTMLTable 0x00584540) frees its cells (Cells' ~ArrayClass2<STempTableCell>: each page's cells, then the page table)

#pragma optimize("t", on)

#include "STempTableCell.h"

#include "ArrayClass2.h"
struct HT40 {   // the table row (STempTableRow, 0x28) under its ctor / dtor link names (??0HT40 0x00589860, ??1HT40 0x00589ec0): its cells, then three ints
    ArrayClass2<STempTableCell> Cells;   // +0x00
    int  Unknown1C;                       // +0x1C (the ctor clears it; ParseSTMLTable does not read it)
    int  BGColor;                         // +0x20 the TR tag's BGCOLOR (ParseSTMLTable)
    int  Height;                          // +0x24 the row's height (ParseSTMLTable)
    ~HT40();
};
// 0x00589ec0
HT40::~HT40()   // 0x00589ec0 (was void ArrayContainer::destroyStyledTextElementArrays()): Cells' ~ArrayClass2 (its Reset) frees the pages
{
}
