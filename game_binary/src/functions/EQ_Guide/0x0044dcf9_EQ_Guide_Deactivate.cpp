#include "EQMisc.h"

// 0x0044dcf9 EQ_Guide_Deactivate
#include "EQ_Overlay.h"
#include "EQ_Guide.h"
void EQ_Guide::Deactivate()   // 0x0044dcf9
{
    DelButtons(); // 0x0046a4a6
    Buttons = 0;
    Active = 0;
}
