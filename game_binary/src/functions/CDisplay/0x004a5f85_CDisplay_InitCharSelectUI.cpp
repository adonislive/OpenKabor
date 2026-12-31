#include "CFacePick.h"
#include "CConfirmationDialog.h"
#include "CCharacterSelect.h"
#include "CCharacterCreation.h"

// 0x004a5f85 CDisplay_InitCharSelectUI
#include "CDisplay.h"

#include "CXWndManager.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
// 0x004a5f85
void CDisplay::InitCharSelectUI()
{
    CleanGameUI();
    if (!g_pCharacterCreation)   // 0x0063d63c
        g_pCharacterCreation = new CCharacterCreation(0);   // 0x0063d63c
    if (!g_pCharacterSelect)   // 0x0063d5d8
        g_pCharacterSelect = new CCharacterSelect(0);   // 0x0063d5d8
    if (!g_pFacePick)   // 0x0063d5dc
        g_pFacePick = new CFacePick(0);   // 0x0063d5dc
    if (!g_pConfirmationDialog)   // 0x0063d5d4
        g_pConfirmationDialog = new CConfirmationDialog(0);   // 0x0063d5d4
    g_pCXWndManager->UpdateChildAndSiblingInfo(); // 0x00809db4; 0x0059e720
    g_viewport_right = (short)g_mouse_screen_res_x;
    g_viewport_left = 0;
    g_viewport_top = 0;   // 0x0079854a
    g_viewport_bottom = (short)g_mouse_screen_res_y;   // 0x0079854e
    UpdateCameraAfterModeSwitch();
}
