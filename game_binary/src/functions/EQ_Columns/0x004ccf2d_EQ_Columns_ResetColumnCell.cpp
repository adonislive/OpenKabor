#include "EQMisc.h"

// 0x004ccf2d EQ_Columns_ResetColumnCell
#include "EQ_Columns.h"
// 0x004ccf2d
void EQ_Columns::ResetColumnCell(EQ_Cell* cell)   // 0x004ccf2d (does not use this)
{
    cell->Type = -1;
    cell->Falling = 0;
    cell->Replaceable = 0;
    cell->OffsetY = 0;
}
