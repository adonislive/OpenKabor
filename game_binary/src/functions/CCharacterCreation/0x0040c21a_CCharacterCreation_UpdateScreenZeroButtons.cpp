#include <stdio.h>  // sprintf (the real C runtime header)
#include "CCharacterCreation.h"
#include "CButtonWnd.h"
#include "CEditWnd.h"
// 0x0040c21a CCharacterCreation_UpdateScreenZeroButtons
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:1077, void UpdateScreenZeroButtons(bool)); ours:
// UpdateCharacterCreationUI_screenzerobuttons. It updates screen 0: the race, class and gender buttons, the
// points-left and stat displays, the stat buttons and, when updateNameField is set, the name field.
// Callers: DoStatButton 0x0040b41c, WndNotification 0x0040b46f (twice), InitStats 0x0040bb75, InitNewPC 0x0040bc96,
// UpdatePlayerFromNewPC 0x0040c19f.
// __thiscall, this=ESI, /Os scheme, EBP-frame=Y, zero cache EBX (7 uses)
// Strategy: deity twin loop pattern + UpdateButtonNames vtable SetWindowText pattern


// EQ_Character::CheckClass -- thiscall method on the pNewPC object (this=pNewPC in ECX).
// Reusing pNewPC as `this` forces it into ECX early and shares the deref for race.
#include "EQ_PC.h"

#include "CXStr.h"





#pragma optimize("y", off)
void CCharacterCreation::UpdateScreenZeroButtons(bool updateNameField)   // 0x0040c21a (bool: Mac, PPC and MMOBUGS's list; ours was char)
{
    char textBuffer[256];

    int selectedRaceIndex = GetRaceButtonIndex((unsigned int)(unsigned short)NewPC->Race); // 0x0040c3f0
    int selectedClassIndex  = GetClassButtonIndex((unsigned int)NewPC->Class); // 0x0040c40e

    int i = 0;
    int walkIdx = 0;
    do {
        if (RaceButton[walkIdx]) {
            (RaceButton[walkIdx])->SetCheck(i == selectedRaceIndex); // 0x00595790
        }
        i++;
        walkIdx++;
    } while (i < 14);

    int r = 0;
    do {
        if (ClassButton[r]) {
            if (((EQ_Character*)NewPC)->CheckClass( // 0x004bc730
                    NewPC->Race - 1,
                    (short)ClassIds[r] - 1)) {
                ClassButton[r]->SetCheck(r == selectedClassIndex); // 0x00595790
                ClassButton[r]->IsEnabled = 1;
            } else {
                ClassButton[r]->IsEnabled = 0;
            }
        }
        r++;
    } while (r < 15);

    if (MaleButton) {
        MaleButton->SetCheck(NewPC->Gender == GENDER_MALE); // 0x00595790
    }
    if (FemaleButton) {
        FemaleButton->SetCheck(NewPC->Gender == GENDER_FEMALE); // 0x00595790
    }

    if (PointsLeftDisplayButton) {
        sprintf(textBuffer, "%d", AvailablePoints);  // 0x005c5f6c
        PointsLeftDisplayButton->SetWindowTextA(CXStr(textBuffer));
    }

    int statIdx = 7;
    int s = 0;
    do {
        if (StatDisplayButton[s]) {
            sprintf(textBuffer, "%d", (int)*StatPtrs[s]);  // 0x005c5f6c
            StatDisplayButton[s]->SetWindowTextA(CXStr(textBuffer));
        }
        CButtonWnd* subBtn = StatButton[s];
        if (subBtn) {
            if (AvailablePoints == 0) {
                subBtn->IsEnabled = 0;
            } else {
                subBtn->IsEnabled = 1;
            }
        }
        s++;
        statIdx--;
    } while (statIdx);

    if (updateNameField && NameInput) {
        NameInput->SetWindowTextA(CXStr(NewPC->Name));
    }
}
#pragma optimize("y", on)
