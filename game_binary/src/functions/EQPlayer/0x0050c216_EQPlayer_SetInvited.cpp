#include "CGroupWnd.h"
extern "C" unsigned char g_0x008092d8;

// 0x0050c216 EQPlayer_SetInvited
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI
void EQPlayer::SetInvited(bool isInvited)   // 0x0050c216
{
    ActorInfo->IsInvited = isInvited;
    if (g_bNewUI) {
        g_pGroupWnd->SetInvited(isInvited); // 0x0041f05c
    }
}
