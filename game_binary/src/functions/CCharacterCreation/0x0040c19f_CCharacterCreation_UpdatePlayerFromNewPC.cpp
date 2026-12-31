#include <string.h>  // strcpy (the real C runtime header)
#include "CCharacterCreation.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x0040c19f CCharacterCreation_UpdatePlayerFromNewPC
// MMOBUGS's list's name only (EQClasses.h:1076, void UpdatePlayerFromNewPC(void)); ours: SetLoadZonePlayerLocation.
// It copies the new character's name, level and deity to g_pSelf, then calls SetPlayerAppearanceFromNewPC 0x0040c68b,
// CCharacterSelect::SetLoadZonePlayerLocation 0x0040f858 and UpdateScreenZeroButtons 0x0040c21a.
// Callers: WndNotification 0x0040b46f, RandomizeCharacter 0x0040b976, SelectedClassButton 0x0040c654.





void CCharacterCreation::UpdatePlayerFromNewPC()
{
    int self = (int)g_pSelf;
    if (self != 0) {
        ((int)strcpy(((EQPlayer*)self)->Name, this->NewPC->Name));  // 0x005c63c0
        g_pSelf->Level = (char)this->NewPC->Level;
        g_pSelf->Deity = this->NewPC->Deity;
        SetPlayerAppearanceFromNewPC(g_pSelf, this->NewPC, true);
        g_pCharacterSelect->SetLoadZonePlayerLocation(); // 0x0040f858
        UpdateScreenZeroButtons(false); // 0x0040c21a
    }
}
