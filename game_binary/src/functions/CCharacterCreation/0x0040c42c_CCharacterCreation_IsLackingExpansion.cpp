#include <string.h>  // strcpy (the real C runtime header)
#include "EQMisc.h"   // gLuclinEnabled, gKunarkEnabled
extern int g_0x007cf1e8; // best guess: g_buffsNeedRefresh
extern int g_0x007cf1f0; // best guess: g_skillsNeedRefresh
// 0x0040c42c CCharacterCreation_IsLackingExpansion
#include "CConfirmationDialog.h"


#include "StringTable.h"



#include "CCharacterCreation.h"
#include "EQ_PC.h"
bool CCharacterCreation::IsLackingExpansion(bool checkRace, bool checkClass)   // 0x0040c42c (bool arguments: Mac, PPC and MMOBUGS's list; bool return: MMOBUGS's list only; ours was char (char, char))
{
    int zero = 0;
    char errorBuffer[512];
    errorBuffer[0] = (char)zero;
    char* str;

    if (checkRace) {
        EQ_PC* pcA = NewPC;
        if (pcA->Race == RACE_IKSAR && gKunarkEnabled == zero) {   // 0x007cf1e8
            str = g_pStringTable->getString(STR_YOU_WILL_NOT_BE_ABLE_TO_CREATE_AN, (bool*)(zero)); // 0x007f9490; 0x00550efe
            goto shared_strcpy;
        }
        EQ_PC* pcB = NewPC;
        if (pcB->Race == RACE_VAH_SHIR && gLuclinEnabled == zero) {   // 0x007cf1f0
            str = g_pStringTable->getString(STR_YOU_WILL_NOT_BE_ABLE_TO_CREATE_A_VAH, (bool*)(zero)); // 0x007f9490; 0x00550efe
            goto shared_strcpy;
        }
    }
    if (checkClass) {
        EQ_PC* pc = NewPC;
        if (pc->Class == CLASS_BEASTLORD && gLuclinEnabled == zero) {   // 0x007cf1f0
            str = g_pStringTable->getString(STR_YOU_WILL_NOT_BE_ABLE_TO_CREATE_A_BEASTLORD, (bool*)(zero)); // 0x007f9490; 0x00550efe
            goto shared_strcpy;
        }
    }
    return (char)zero;

shared_strcpy:
    strcpy(errorBuffer, str);  // 0x005c63c0
    if (errorBuffer[0] == (char)zero)
        return (char)zero;
    g_pConfirmationDialog->Activate(0x1d, 5000, errorBuffer); // 0x0063d5d4; 0x00415a80
    return 1;
}
