
// 0x004cbe13 EQ_Columns_GetNextBlock
#include "EQMisc.h"
#include "EQ_Columns.h"
int EQ_Columns::GetNextBlock()   // 0x004cbe13
{
    int m = ActiveSpecial;
    if(m == 0x824 || m == 0x7E3) { CurrentGem = m; return m; }
    int r = number_percent();
    int idx;
    if(r < 0x1A) {
        idx = RandNbr() % 6;
    } else {
        idx = RandNbr() % 6 + 6;
    }
    return GemTypes[idx];
}
