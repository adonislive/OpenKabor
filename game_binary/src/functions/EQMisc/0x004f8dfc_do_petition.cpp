#include "EQ_PC.h"

// 0x004f8dfc /petition
// Fix: cooldown error first (fallthrough), success behind JNZ

#include <string.h>  // strcpy (the real C runtime header)



#include "StringTable.h"


#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_petition
// 0x004f8dfc
void do_petition(EQPlayer* unused, char* text)
{
    if (text == 0 || *text == 0)
        goto no_text;

    if ((unsigned short)g_pCharInfo->Deity == (unsigned short)DEITY_MNPC) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_MAY_NOT_PETITION_AS_A, 0), 0xF, 1); // 0x007f9490; 0x00550efe
        return;
    }

    strcpy(g_pEverQuest->InputBuffer, text);  // 0x005c63c0
    g_pEverQuest->send_petition(); // 0x0053685c
    return;

no_text:
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_YOU_MAY_NOT_SUBMIT_A_BLANK, 0), 0xF, 1); // 0x007f9490; 0x00550efe
}
