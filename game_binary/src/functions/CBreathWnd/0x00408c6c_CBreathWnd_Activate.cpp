#include "CBreathWnd.h"

// 0x00408c6c CBreathWnd_Activate
void CBreathWnd::Activate()   // 0x00408c6c
{
    Init(); // 0x00408c5a
    Activated = 1;
}
