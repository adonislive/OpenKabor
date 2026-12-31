extern int g_0x007f9480; // best guess: g_bCallingRenderWorldSpecial
int __cdecl ProcessInput();   // definer's C++ declaration; 0x0052437f
// 0x005243e2 SpecialRenderWorldAndHandleKeyboardMouse
// PPC SpecialRenderWorldAndHandleKeyboardMouse__Fv (in this function's slot, between printf_eq and bazaarlog); Mac has no such name.
// Ours was ProcessInputAndRenderWorld (C name), and the label and file name Render_World2. A free function (not a CDisplay member)
// that WaitForDisconnectAndProcessMessages 0x00524474 and CEverQuest::MoveToZone 0x005460b5 call.
#include "CDisplay.h"
extern "C" void SpecialRenderWorldAndHandleKeyboardMouse() {   // 0x005243e2
    if (g_pDisplay == 0) return;
    g_0x007f9480 = 1;
    ProcessInput();   // 0x0052437f
    g_pDisplay->Render_World(); // 0x004aa8bc
    g_0x007f9480 = 0;
}
