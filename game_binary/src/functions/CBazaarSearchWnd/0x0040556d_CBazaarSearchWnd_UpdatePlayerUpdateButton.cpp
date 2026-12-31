#include "CButtonWnd.h"

// 0x0040556d CBazaarSearchWnd_UpdatePlayerUpdateButton
#include "CBazaarSearchWnd.h"
void CBazaarSearchWnd::UpdatePlayerUpdateButton(char enabled)   // 0x0040556d
{
    UpdatePlayerButton->IsEnabled = enabled;
}
