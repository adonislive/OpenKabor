#include "CCharacterCreation.h"
// 0x0040bb75 CCharacterCreation_InitStats
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:1067, void InitStats(bool)); ours: InitializeCharacterStats.
// It sets the new character's seven stats from its race and class bases, their minimums and maximums and the points
// left; when updateUI is set it then calls UpdateScreenZeroButtons 0x0040c21a.
// Callers: WndNotification 0x0040b46f, InitNewPC 0x0040bc96.

#include "EQ_Character.h"
#include "CButtonWnd.h"


#pragma optimize("y", off)
#include "EQ_PC.h"
void CCharacterCreation::InitStats(bool updateUI)   // 0x0040bb75
{
    unsigned char baseValue;
    int classMinValue;
    int statIndex;
    int mappedStatIndex;
    short currentStatValue;
    short** statPointer;

    statIndex = 0;
    AvailablePoints = 0x32;
    do {
        switch (statIndex) {
        case 1: mappedStatIndex = 3; break;
        case 2: mappedStatIndex = 2; break;
        case 3: mappedStatIndex = 1; break;
        case 4: mappedStatIndex = 5; break;
        case 5: mappedStatIndex = 4; break;
        default: mappedStatIndex = statIndex; break;
        }
        classMinValue = ((EQ_Character*)(void*)NewPC)->ClassMin( // 0x004bc677
            ((EQ_PC*)(void*)NewPC)->Class - 1,
            ((EQ_PC*)(void*)NewPC)->Race - 1,
            mappedStatIndex);
        statPointer = &StatPtrs[statIndex];
        baseValue = ((EQ_Character*)(void*)NewPC)->BaseAttr( // 0x004bcdf1
            ((EQ_PC*)(void*)NewPC)->Race - 1,
            mappedStatIndex);
        **statPointer = (short)((unsigned short)baseValue + (short)classMinValue);
        StatMin[statIndex] = (int)**statPointer;
        currentStatValue = **statPointer;
        StatMaxValues[statIndex] = currentStatValue + 0x19;
        if (0x96 < currentStatValue + 0x19) {
            StatMaxValues[statIndex] = 0x96;
        }
        if (classMinValue > 0) {
            AvailablePoints -= classMinValue;
            if ((void*)StatDisplayButton[statIndex] != 0) {
                StatDisplayButton[statIndex]->TextColor = 0xff00ff00;
            }
        } else {
            if ((void*)StatDisplayButton[statIndex] != 0) {
                StatDisplayButton[statIndex]->TextColor |= 0xffffffff;
            }
        }
        statIndex++;
    } while (statIndex < 7);
    if (updateUI) {
        UpdateScreenZeroButtons(0); // 0x0040c21a
    }
}
#pragma optimize("y", on)
