#include <string.h>  // strcpy (the real C runtime header)
#include "CFacePick.h"
#include "CCharacterCreation.h"
// 0x0040b46f CCharacterCreation_WndNotification

char* CreateName(short raceId, unsigned char gender);   // definer's C++ declaration; 0x0050585c

#include "CXWnd.h"
#include "EQ_PC.h"


int CCharacterCreation::WndNotification(CXWnd* controlId, unsigned int notificationType, void* data)   // 0x0040b46f
{
    int zero = 0;
    int cid = (int)controlId;
    char* generatedName;
    CButtonWnd** pDec;
    int statIndex;
    int loopIndex;
    int screen;
    short currentStatValue;
    short statValue;

    if (WaitingForNameApproval != zero) {
        return 0;
    }
    int one = 1;
    if (notificationType != one) {
        return 0;
    }
    if (cid == (int)BackButton) {
        DoBackButton(); // 0x0040b2e4
        return 0;
    }
    if (cid == (int)NextButton) {
        DoNextButton();   // 0x0040b30a (definer returns void; result unused)
        return 0;
    }
    if (cid == (int)RotateButton) {
        Rotate ^= one;
        return 0;
    }
    screen = CurrentScreen;
    if (screen == zero) {
        if (cid == (int)GetNameButton) {
            generatedName = CreateName(NewPC->Race, NewPC->Gender);   // 0x0050585c
            strcpy(NewPC->Name, generatedName);  // 0x005c63c0
            UpdateScreenZeroButtons(one); // 0x0040c21a
            return 0;
        }
        if (cid == (int)FaceButton) {
            Show(zero, one); // 0x00572310
            g_pFacePick->Activate(); // 0x0041a316
            return 0;
        }
        if (cid == (int)MaleButton) {
            NewPC->Gender = GENDER_MALE;
        }
        else if (cid == (int)FemaleButton) {
            NewPC->Gender = one;
        }
        else {
            {
                if (cid == (int)PointsLeftButton) {
                    InitStats(one); // 0x0040bb75
                    return 0;
                }
                statIndex = 0;
                pDec = &StatDownButton[0];   // pDec[-7]: StatUpButton, pDec[14]: StatButton
                for ( ; statIndex < 7; statIndex++, pDec++) {
                    if (cid == (int)pDec[-7]) goto LAB_0040b5c6;
                    if (cid == (int)pDec[0]) goto LAB_0040b5f9;
                    if (cid == (int)pDec[14]) goto LAB_0040b628;
                }
                for (loopIndex = 0; loopIndex < 0xe; loopIndex++) {
                    if (cid == (int)RaceButton[loopIndex]) goto LAB_0040b632;
                }
                for (screen = 0; screen < 0xf; screen++) {
                    if (cid == (int)ClassButton[screen]) goto LAB_0040b653;
                }
                return 0;
LAB_0040b5c6:
                if (AvailablePoints <= zero) {
                    return 0;
                }
                currentStatValue = *StatPtrs[statIndex];
                if (currentStatValue + 1 > StatMaxValues[statIndex]) {
                    return 0;
                }
                *StatPtrs[statIndex] = currentStatValue + 1;
                AvailablePoints = AvailablePoints - 1;
                goto LAB_0040b61e;
LAB_0040b5f9:
                statValue = *StatPtrs[statIndex];
                if (statValue - 1 < StatMin[statIndex]) {
                    return 0;
                }
                *StatPtrs[statIndex] = statValue - 1;
                AvailablePoints = AvailablePoints + 1;
LAB_0040b61e:
                UpdateScreenZeroButtons(zero); // 0x0040c21a
                return 0;
LAB_0040b628:
                DoStatButton(statIndex);   // 0x0040b41c
                return 0;
LAB_0040b632:
                SelectedRaceButton(loopIndex);   // 0x0040c61e
                return 0;
LAB_0040b653:
                SelectedClassButton(screen);   // 0x0040c654
                return 0;
            }
        }
        RandomizeFacialFeatures(); // 0x0040ba4e
        UpdatePlayerFromNewPC();   // 0x0040c19f
        return 0;
    }
    if (screen == one) {
        for (loopIndex = 0; loopIndex < 0x11; loopIndex++) {
            if (cid == (int)DeityButton[loopIndex]) {
                SetNewPCDeityFromBtnIndex(loopIndex); // 0x0040bf14
                return 0;
            }
        }
        return 0;
    }
    if (screen == 2) {
        for (loopIndex = 0; loopIndex < 0xe; loopIndex++) {
            if (cid == (int)CityButton[loopIndex]) {
                SelectStartingCity(loopIndex); // 0x0040c4e3
                return 0;
            }
        }
    }
    return 0;
}
