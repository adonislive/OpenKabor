#include "EQ_CharSelS.h"
// 0x005464b6 CEverQuest::MouseMove
#include "EQ_Overlay.h"
#include "EQ_TextIO.h"
#include "EQ_Main.h"
#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQ_HSlider2.h"
#include "EQ_CharCreateS.h"
#include "EQ_HSlider.h"
#include "EQMisc.h"   // g_ScreenMode
void CEverQuest::MouseMove(short mouseX, short mouseY)   // 0x005464b6
{
    if (!g_pDisplay->is_3dON()) return; // 0x004a3ca8
    if (g_pCharCreateS)
        g_pCharCreateS->MouseMove(mouseX, mouseY); // 0x00443be5
    if (g_pCharSelS) return;
    { char mode;
    if (g_pEQMain) {
        if (g_ScreenMode != 1) goto do_default;
        mode = g_pEQMain->CurrentScreen;
        if (mode == 9) {
            g_pEQMain->bbMouseMove(mouseX, mouseY); // 0x0047e909
        } else if (mode == 6) {
            g_pEQMain->MouseMoveGm(mouseX, mouseY); // 0x0047ee7c
            g_pEQMain->MouseMoveMe(mouseX, mouseY); // 0x0047ef09
        } else if (mode != 4 && g_pEQMain->TrackSelectionOpen) {
            goto do_default;
        } else if (mode == 4) {
        do_default:
            g_pEQMain->MouseMove(mouseX, mouseY); // 0x0047e745
        }
    } }
    if (g_pHSlider2 && g_pHSlider2->IsActive()) // 0x0049cdab
        g_pHSlider2->MouseMove(mouseX, mouseY); // 0x00498f1c
    if (g_pHSlider && g_pHSlider->IsActive()) // 0x0049cdab
        g_pHSlider->MouseMove(mouseX, mouseY); // 0x00498147
    if (g_pTextIO && g_pTextIO->IsActive()) // 0x0049cdab
        g_pTextIO->MouseMove(mouseX, mouseY); // 0x00499ec2
}
