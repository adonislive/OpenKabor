#include "CCharacterSelect.h"
#include "CCharacterCreation.h"

// 0x0040b240 CCharacterCreation_Activate

#include "CXWnd.h"
#include "CEverQuest.h"


void CCharacterCreation::Activate()   // 0x0040b240
{
    Init(); // 0x0040b19d
    RandomizeCharacter(1, 1); // 0x0040b976
    ((CXWnd*)(this))->Show(1, 1); // 0x00572310
    IsInitialized = 1;
    int i = 0;
    int count = 4;
    do {
        if (CharacterCreationScreen[i] != 0) {
            CharacterCreationScreen[i]->Show(0, 1); // 0x00572310
        }
        i++;
        count--;
    } while (count != 0);
    if (g_pCharacterSelect->LocationByClass != 0) {
        g_pEverQuest->LoadSwitchesNonAvatar(0xb9); // 0x005472a3
    }
    ActivateScreen(CurrentScreen); // 0x0040b6ae
}
