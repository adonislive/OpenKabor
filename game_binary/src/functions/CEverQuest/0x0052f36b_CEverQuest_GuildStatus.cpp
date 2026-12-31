#include "EQPlayer.h"
// 0x0052f36b CEverQuest_GuildStatus

#include <stdio.h>  // sprintf (the real C runtime header)
#include "StringTable.h"

struct GuildParams_GS { char* trimmedName; char* guildName; };

extern "C" void __cdecl orderedStringExpansion(char*, const char*, char**, int, int);   // 0x004f7ea2
extern "C" EQPlayer* __cdecl GetPlayerFromName(const char*);   // 0x005081db
char* __cdecl GetPlayerGuildName(short);   // 0x0054c7e1

#include "CEverQuest.h"
extern "C" char strings_IsNotInAGuild[];   // 0x00612668
void CEverQuest::GuildStatus(char* targetName)   // 0x0052f36b
{
    GuildParams_GS params;
    char outBuf[0x100];

    int target;
    if (*targetName == '\0') {
        target = (int)g_pTarget;
        if (target) goto has_target;
    }
    if (*targetName == '\0') goto error;
    target = (int)GetPlayerFromName(targetName);   // 0x005081db
    if (!target) goto error;

has_target:
    if ((char)((EQPlayer*)target)->Type == 0 && (char)((EQPlayer*)target)->IsGameMaster == 0) {
        if (((EQPlayer*)target)->GuildId == -1) {
            target = (int)((EQPlayer*)target)->Name;
            sprintf(outBuf, strings_IsNotInAGuild, trimName((char*)target));  // 0x005c5f6c; 0x00612668
        } else {
            params.trimmedName = trimName(((EQPlayer*)target)->Name);
            params.guildName = GetPlayerGuildName(((EQPlayer*)target)->GuildId);   // 0x0054c7e1
            switch ((short)((EQPlayer*)target)->GuildStatus) {
                case 0: orderedStringExpansion(outBuf, g_pStringTable->getString(STR_IS_A_MEMBER_OF, 0), &params.trimmedName, -1, 0); break; // 0x004f7ea2; 0x007f9490; 0x00550efe
                case 1: orderedStringExpansion(outBuf, g_pStringTable->getString(STR_IS_AN_OFFICER_OF, 0), &params.trimmedName, -1, 0); break; // 0x004f7ea2; 0x007f9490; 0x00550efe
                case 2: orderedStringExpansion(outBuf, g_pStringTable->getString(STR_IS_THE_LEADER_OF, 0), &params.trimmedName, -1, 0); break; // 0x004f7ea2; 0x007f9490; 0x00550efe
                default: orderedStringExpansion(outBuf, g_pStringTable->getString(STR_IS_NOT_IN_A_GUILD, 0), &params.trimmedName, -1, 0); break; // 0x004f7ea2; 0x007f9490; 0x00550efe
            }
        }
        dsp_chat(outBuf, 0x111, 1);
        goto done;
    }
error:
    dsp_chat(g_pStringTable->getString(STR_YOU_MUST_TARGET_A_LIVING_PLAYER, 0), 0x111, 1); // 0x007f9490; 0x00550efe
done:
    ;
}
