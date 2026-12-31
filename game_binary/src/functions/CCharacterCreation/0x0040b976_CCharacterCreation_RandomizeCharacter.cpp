#include "CCharacterCreation.h"
// 0x0040b976 CCharacterCreation_RandomizeCharacter
// verify with --name "RandomizeCharacter" or g_0x0040b976

#include "EQMisc.h"

#include "EQ_Character.h"


#pragma optimize("y", off)
// 0x0040b976 CCharacterCreation_RandomizeCharacter
#include "EQ_PC.h"
void CCharacterCreation::RandomizeCharacter(bool randomizeRace, bool randomizeGender)   // 0x0040b976 (bool: Mac, PPC and MMOBUGS's list; ours was char, char)
{
    int validClassCount = 0;
    if (randomizeRace) {
        int r = RandNbr();
        ((EQ_PC*)(void*)NewPC)->Race = (short)RaceIds[r % 14];
    }
    if (randomizeGender) {
        int r = RandNbr();
        ((EQ_PC*)(void*)NewPC)->Gender = (char)(r % 2);
    }
    RandomizeFacialFeatures(); // 0x0040ba4e
    int validClasses[15];
    int* vcp = validClasses;
    int walkIdx = 0;
    int counter = 15;
    do {
        char valid = ((EQ_Character*)(void*)NewPC)->CheckClass( // 0x004bc730
            ((EQ_PC*)(void*)NewPC)->Race - 1,
            (short)ClassIds[walkIdx] - 1);
        if (valid) {
            validClassCount++;
            *vcp = ClassIds[walkIdx];
            vcp++;
        }
        walkIdx++;
        counter--;
    } while (counter != 0);
    int selectedIndex;
    if (validClassCount <= 0)
        goto L_zero;
    --validClassCount;
    if (validClassCount <= 0) {
L_zero:
        selectedIndex = 0;
    } else {
        selectedIndex = RandNbr() % (validClassCount + 1);
    }
    ((EQ_PC*)(void*)NewPC)->Class = *((char*)&validClasses[selectedIndex]);
    UpdatePlayerFromNewPC(); // 0x0040c19f
    InitNewPC(); // 0x0040bc96
}
#pragma optimize("y", on)
