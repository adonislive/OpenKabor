#include "EQ_Columns.h"
// 0x004cbd20 EQ_Columns_Deactivate
// EQ_Columns vtable slot 2 (PTR_LAB_005e8c58); override of EQ_Overlay_Deactivate (0x0046a4f9).
// Clears Active and pauses the game.


// 0x004cbd20 EQ_Columns_Deactivate
void EQ_Columns::Deactivate()   // 0x004cbd20
{
    Active = 0;
    SetPause(1); // 0x004cbd33
}
