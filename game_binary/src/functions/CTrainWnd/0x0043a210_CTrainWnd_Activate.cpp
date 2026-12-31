#include "EqSoundManager.h"
#include "CTrainWnd.h"

// 0x0043a210 CTrainWnd_Activate

#include "CXWnd.h"
void CTrainWnd::Activate()   // 0x0043a210
{
    UpdateTime = 0;
    g_pEqSoundManager->SetMusicSelection(7, 1); // 0x004d54c1
    UpdateAll(false); // 0x0043a738
    Show(1, 1); // 0x00572310
    Activated = 1;
}
