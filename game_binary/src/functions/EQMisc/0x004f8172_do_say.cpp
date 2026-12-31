#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_PC.h"
// 0x004f8172 /say
// Pattern: malloc->strcpy->target check->FLD Z + race adjust->CastRay->success path (Send/Spell/strcpy/DoPC/build_token/print_chat) OR fallback send_chat

#include <string.h>  // strcpy (the real C runtime header)

int __cdecl CastRay(EQPlayer* sourceEntity, float targetY, float targetX, float targetZ);   // definer's C++ declaration; 0x004f20db

#include "EQ_Character.h"
typedef int  (__cdecl *CastRayFn_SY)(int, float, float, float);



#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

void __cdecl do_say(EQPlayer* speaker, char* messageText)   // 0x004f8172
{
    char formattedBuf[2144];   // [EBP-0x860]
    char processedBuf[4096];   // [EBP-0x1860]
    int zero = 0;

    strcpy(g_pEverQuest->InputBuffer, messageText);  // 0x005c63c0

    EQPlayer* tgt = g_pTarget;
    if (tgt != (EQPlayer*)zero && tgt->Type == 1) {
        float z = tgt->Z;
        unsigned short race = tgt->Race;
        if (race == RACE_HALFLING || race == RACE_GNOME || race == RACE_DWARF) {
            z += 1.0f;
        }
        if (!((CastRayFn_SY)CastRay)((int)g_pSelf, tgt->Y, tgt->X, z)) {   // 0x004f20db; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            g_pEverQuest->send_chat(); // 0x0053859a
            return;
        }
        g_pEverQuest->SendNewText(8, (char*)((int)(g_pTarget->Name)), g_pEverQuest->InputBuffer); // 0x00538a4f
        if (g_pCharInfo->TotalSpellAffects(0x4b, 1, (short*)(zero))) return; // 0x004c6b6d
        strcpy(processedBuf, g_pEverQuest->InputBuffer);  // 0x005c63c0
        g_pEverQuest->DoPercentConvert(processedBuf, 1); // 0x00538110
        build_token_string_PARAM((char*)(formattedBuf), (int)(STR_YOU_SAY_COMMAND), (char*)(processedBuf), 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(formattedBuf, 0x133, 1); // 0x00537f99
        return;
    }
    g_pEverQuest->send_chat(); // 0x0053859a
}
