#include "CTrackingWnd.h"

// 0x004382a1 CTrackingWnd_Activate
void CTrackingWnd::Activate()   // 0x004382a1
{
    Init(); // 0x00438295
    GenerateTrackingList(); // 0x0043885a
    Show(1, 1); // 0x00572310
    Activated = 1;
}
