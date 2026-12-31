#include "EQPlayer.h"
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
#include "EQ_PC.h"
// 0x004fb5eb do_hidecorpses
// Mac __Z14do_hidecorpsesP8EQPlayerPc, PPC do_hidecorpses__FP8EQPlayerPc; the old label was EQ::_hidecorpses (no class EQ
// in our code), the /hidecorpses command handler.

#include "CEverQuest.h"

extern "C" int   __cdecl UTF8_stricmp(const char*, const char*);   // 0x00555d15; UTF8_stricmp
#include "EQGfx_Dx8.h"   // t3dSetActorInvisible


#include "StringTable.h"
#include "EQPMInfo.h"







class EQPlayer;   // Mac / PPC parameter type of do_hidecorpses
// 0x004fb5eb
void do_hidecorpses(EQPlayer* unused_param, char* command_args)
{
    char buf[64];

    if (*command_args == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_PLEASE_SPECIFY_WHAT_CORPSES_YOU_WANT, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_NOTE_YOUR_OWN_CORPSE_S_WILL, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_WARNING_ALL_AND_ALLBUTGROUP_HIDE_NPC, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
        return;
    }

    EQPlayer* entity = g_pEntityList;
    if (UTF8_stricmp(command_args, g_pStringTable->getString(STR_ALL, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
        // ALL
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_HIDING_ALL_EXISTING_CORPSES_EXCEPT_YOURS, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        for (; entity != 0; entity = entity->Next) {
            if (entity->Type == 2 || entity->Type == 3) {
                strcpy(buf, g_pEverQuest->stripName(entity->Name));  // 0x005c63c0; 0x00537e4b
                if (_stricmp(buf, g_pSelf->Name) != 0) {  // 0x005ca3d0
                    EQPMInfo* a = (EQPMInfo*)entity->ActorInfo;
                    if (a != 0 && (int)(int)(int)(int)a->ActorInstance != 0) {
                        a->IsCorpseHidden = 1;
                        t3dSetActorInvisible((int)entity->ActorInfo->ActorInstance, 1);   // 0x007f9ac0
                    }
                }
            }
        }
    } else if (UTF8_stricmp(command_args, g_pStringTable->getString(STR_ALLBUTGROUP, 0)) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
        // ALLBUTGROUP
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_HIDING_ALL_EXISTING_CORPSES_EXCEPT_YOURS_AND, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        if (entity != 0) {
            do {
                if (entity->Type == 2 || entity->Type == 3) {
                    strcpy(buf, g_pEverQuest->stripName(entity->Name));  // 0x005c63c0; 0x00537e4b
                    if (_stricmp(buf, g_pSelf->Name) != 0) {  // 0x005ca3d0
                        int n = 6;
                        do {
                            if (_stricmp(buf, g_pSelf->Name) != 0) {  // 0x005ca3d0
                                if (g_pCharInfo->IsAGroupMember(buf) == 0) { // 0x004ce9d6
                                    EQPMInfo* a = (EQPMInfo*)entity->ActorInfo;
                                    if (a != 0 && (int)(int)(int)(int)a->ActorInstance != 0) {
                                        a->IsCorpseHidden = 1;
                                        t3dSetActorInvisible((int)entity->ActorInfo->ActorInstance, 1);   // 0x007f9ac0
                                    }
                                } else {
                                    EQPMInfo* a = (EQPMInfo*)entity->ActorInfo;
                                    if (a != 0 && (int)(int)(int)(int)a->ActorInstance != 0) {
                                        a->IsCorpseHidden = 0;
                                        t3dSetActorInvisible((int)entity->ActorInfo->ActorInstance, 0);   // 0x007f9ac0
                                    }
                                }
                            }
                        } while (--n != 0);
                    }
                }
                entity = entity->Next;
            } while (entity != 0);
        }
    } else {
        // NONE
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_MAKING_ALL_EXISTING_CORPSES_VISIBLE, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        for (; entity != 0; entity = entity->Next) {
            if (entity->Type == 2 || entity->Type == 3) {
                EQPMInfo* a = (EQPMInfo*)entity->ActorInfo;
                if (a != 0 && (int)(int)(int)(int)a->ActorInstance != 0) {
                    a->IsCorpseHidden = 0;
                    t3dSetActorInvisible((int)entity->ActorInfo->ActorInstance, 0);   // 0x007f9ac0
                }
            }
        }
    }
}
