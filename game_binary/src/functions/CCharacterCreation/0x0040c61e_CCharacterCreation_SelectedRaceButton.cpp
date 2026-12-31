#include "CCharacterCreation.h"
#include "EQ_PC.h"

// 0x0040c61e CCharacterCreation_SelectedRaceButton
// MMOBUGS's list's name only (EQClasses.h:1071, void SelectedRaceButton(int)); ours: SetRaceAndRandomizeCharacter.
// It sets the race from race button n (RaceIds), then calls RandomizeCharacter 0x0040b976 (0, 0) and
// IsLackingExpansion 0x0040c42c (1, 0). Caller: WndNotification 0x0040b46f.


void CCharacterCreation::SelectedRaceButton(int raceIndex)
{
    ((EQ_PC*)(void*)NewPC)->Race = (short)RaceIds[raceIndex];
    RandomizeCharacter(0, 0); // 0x0040b976
    IsLackingExpansion(1, 0); // 0x0040c42c
}
