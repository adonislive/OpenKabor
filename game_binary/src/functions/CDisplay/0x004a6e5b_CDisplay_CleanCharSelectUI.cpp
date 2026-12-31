#include "CFacePick.h"
#include "CCharacterSelect.h"
#include "CDisplay.h"
#include "CCharacterCreation.h"
#include "CConfirmationDialog.h"
// 0x004a6e5b CDisplay_CleanCharSelectUI
// 0x004a6e5b
void CDisplay::CleanCharSelectUI() {
    if (g_pCharacterCreation) { delete g_pCharacterCreation; g_pCharacterCreation = 0; }
    if (g_pCharacterSelect) { delete g_pCharacterSelect; g_pCharacterSelect = 0; }
    if (g_pFacePick) { delete g_pFacePick; g_pFacePick = 0; }
    if (g_pConfirmationDialog) { delete g_pConfirmationDialog; g_pConfirmationDialog = 0; }   // 0x0063d5d4
}
