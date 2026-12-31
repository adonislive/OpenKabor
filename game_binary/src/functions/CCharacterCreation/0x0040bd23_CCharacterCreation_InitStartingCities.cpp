#include "CCharacterCreation.h"
#include "CButtonWnd.h"
// 0x0040bd23 CCharacterCreation_InitStartingCities
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:1066, void InitStartingCities(void)); ours:
// UpdateCitySelectionButtons. It clears the city (SelectStartingCity 0x0040c4e3 with -1), enables each city button
// that EQ_Character::CityCanStart 0x004bcbe9 allows and selects the first; a human or half elf who can start in
// several cities then gets one at random. Callers: ActivateScreen 0x0040b6ae, InitNewPC 0x0040bc96.
// Test file for byte-matching reconstruction.

#include "EQMisc.h"

#include "EQ_PC.h"


void CCharacterCreation::InitStartingCities()   // 0x0040bd23
{
    int zero = 0;
    SelectStartingCity(-1); // 0x0040c4e3

    int cityIndex = zero;
    do {
        char canStart = ((EQ_Character*)(NewPC))->CityCanStart( // 0x004bcbe9
            (short)cityIndex,
            (short)NewPC->Race - 1,
            (short)Deity,
            (short)NewPC->Class - 1);
        if (canStart) {
            if (CityButton[cityIndex] != (CButtonWnd*)zero) {
                CityButton[cityIndex]->IsEnabled = 1;
            }
            if (PreviousCityId == -1) {
                SelectStartingCity(cityIndex); // 0x0040c4e3
            }
        } else {
            if (CityButton[cityIndex] != (CButtonWnd*)zero) {
                CityButton[cityIndex]->IsEnabled = (char)zero;
            }
        }
        cityIndex++;
    } while (cityIndex < 14);

    short race = NewPC->Race;
    int r;
    if (race == RACE_HUMAN) {
        if (!((EQ_Character*)(NewPC))->CityCanStart(1, 0, (short)Deity, (short)NewPC->Class - 1)) goto done; // 0x004bcbe9
        if (!((EQ_Character*)(NewPC))->CityCanStart(4, (short)NewPC->Race - 1, (short)Deity, (short)NewPC->Class - 1)) goto done; // 0x004bcbe9
        r = RandNbr() % 100 + 1;
        if (r < 0x33) { SelectStartingCity(1); goto done; } // 0x0040c4e3
        SelectStartingCity(4); // 0x0040c4e3
        goto done;
    }
    if (race != RACE_HALF_ELF) goto done;
    if (!((EQ_Character*)(NewPC))->CityCanStart(1, 6, (short)Deity, (short)NewPC->Class - 1)) goto done; // 0x004bcbe9
    if (!((EQ_Character*)(NewPC))->CityCanStart(4, (short)NewPC->Race - 1, (short)Deity, (short)NewPC->Class - 1)) goto done; // 0x004bcbe9
    if (!((EQ_Character*)(NewPC))->CityCanStart(9, (short)NewPC->Race - 1, (short)Deity, (short)NewPC->Class - 1)) goto done; // 0x004bcbe9
    if (!((EQ_Character*)(NewPC))->CityCanStart(10, (short)NewPC->Race - 1, (short)Deity, (short)NewPC->Class - 1)) goto done; // 0x004bcbe9
    r = RandNbr() % 100 + 1;
    if (r < 0x1a) { SelectStartingCity(1); goto done; } // 0x0040c4e3
    if (r < 0x33) { SelectStartingCity(4); goto done; } // 0x0040c4e3
    if (r < 0x4c) { SelectStartingCity(9); goto done; } // 0x0040c4e3
    SelectStartingCity(0xa); // 0x0040c4e3

done:
    CButtonWnd* selBtn = (CButtonWnd*)CityButton[PreviousCityId];
    if (selBtn != (CButtonWnd*)zero) {
        selBtn->SetCheck(1); // 0x00595790
    }
}
