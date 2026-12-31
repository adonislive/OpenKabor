#include "CInspectWnd.h"

// 0x00421238 CInspectWnd_PlayerBeingDeleted
void CInspectWnd::PlayerBeingDeleted(EQPlayer* player)   // 0x00421238
{
    if (player == TargetEntity)
        Deactivate();
}
