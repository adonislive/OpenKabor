#include "CXWnd.h"
#include "CGroupWnd.h"
extern "C" int g_0x007cd964; // best guess: CTRL_WORK_KEY; C, decided for this address
extern "C" int g_0x007cd968;  // best guess: CTRL_DUCK_KEY
extern "C" int g_0x007cdd64;  // best guess: null_00000000h_007cdd64
extern "C" int g_0x007cdd68;  // best guess: null_00000000h_007cdd68

// 0x0041f29c CGroupWnd_KeyMapUpdated
// Calls SetKeyTooltip on 4 child windows with different key bindings
void CGroupWnd::KeyMapUpdated() {   // 0x0041f29c
    if (FollowButton) FollowButton->SetKeyTooltip(g_0x007cd964, g_0x007cdd64);
    if (InviteButton) InviteButton->SetKeyTooltip(g_0x007cd964, g_0x007cdd64);
    if (DeclineButton) DeclineButton->SetKeyTooltip(g_0x007cd968, g_0x007cdd68);
    if (DisbandButton) DisbandButton->SetKeyTooltip(g_0x007cd968, g_0x007cdd68);
}
