#include "EQ_Requestor.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy, strcpy, _stricmp (the real C runtime header)
#include "CConfirmationDialog.h"
// 0x004e1f5f msg_resurrect

extern "C" unsigned char g_0x008092d8;  // is_new_ui

extern "C" bool IsValidSpellIndex(int);                        // 0x004d79ea; IsValidSpellIndex

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8



#pragma optimize("s", on)

extern "C" void __cdecl msg_resurrect(resurrectMsg* msg)   // 0x004e1f5f; message 0x412A
{
    char confirmationMessage[512];
    char spellLevelStr[64];

    int spellId = msg->spellnum;
    EQ_Spell* spell;
    if (_stricmp(msg->name, g_pCharInfo->Name) != 0)  // 0x005ca3d0
        return;

    if (!IsValidSpellIndex(spellId))   // 0x004d79ea
        goto do_default;
    if (spellId < 0 || spellId >= 0xfa0)
        spell = g_pSpellManager->DefaultSpell;
    else
        spell = g_pSpellManager->Spells[spellId];
    if (spell == 0) {
do_default:
        build_token_string_PARAM((char*)(confirmationMessage), (int)(STR_WANTS_TO_RESURRECT_YOU_DO_YOU), (char*)(g_pEverQuest->trimName(msg->caster)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        goto after_build;
    }
    _itoa(spell->Base[0], spellLevelStr, 10);  // 0x005d65ab
    build_token_string_PARAM((char*)(confirmationMessage), (int)(STR_WANTS_TO_CAST_PERCENT_UPON_YOU), (char*)(g_pEverQuest->trimName(msg->caster)), spell->Name, (char*)(spellLevelStr), 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;

after_build:
    if (g_bNewUI != 0) {
        if (g_pConfirmationDialog->Activated == 0) {   // 0x0063d5d4
            memcpy((void*)&g_pConfirmationDialog->ResurrectPacket, (void*)msg, 0xe4);  // 0x0063d5d4; 0x005c6c50
            g_pConfirmationDialog->Activate(2, 0x36ee80, confirmationMessage); // 0x0063d5d4; 0x00415a80
        }
    } else if (g_pRequestor != 0 && g_pRequestor->Active == 0) {
        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
        memcpy(&g_pRequestor->ResurrectPacket, (void*)msg, 0xe4);  // 0x005c6c50
        g_pRequestor->RequestType = 2;
        g_pRequestor->Activate();
        strcpy(g_pRequestor->Message, confirmationMessage);  // 0x005c63c0
        g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs + 0x36ee80;
    }
}

#pragma optimize("", on)
