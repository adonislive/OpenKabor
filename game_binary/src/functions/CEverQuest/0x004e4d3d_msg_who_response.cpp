#include "EQ_PC.h"
#include "Packets.h"   // who_response, message 0x200B
#include <stdlib.h>  // _itoa, _ltoa (the real C runtime header)
#include <string.h>  // memcpy, strcpy, strlen (the real C runtime header)
extern "C" int g_0x00799770; // languageId; C, decided for this address
// 0x004e4d3d msg_who_response
// GL: pin gMIS at 0x760 by bundling it with levelTextBuffer (warm anchor, 9 refs ->
// keeps the struct from demoting, like PP did). lastName/guildName/playerName stay SEPARATE.
// gMIS is not in any clear chain; levelTextBuffer's deferral partner (guildName) is a separate
// local -> member-vs-separate = disjoint -> ZERO deferral breaks. Struct GL declared between
// guildName and playerName -> lands 0x760..0x7f8 (gMIS 0x760, levelTextBuffer 0x794).

extern "C" char g_0x0062ffe0[]; // EmptyStringValue

void __cdecl formatStringWithParameters(char* output, int stringId, char* param1, char* param2, char* param3, char* param4, char* param5, char* param6, char* param7, char* param8, char* param9);   // definer's C++ declaration; 0x004e547a

extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)


#include "StringTable.h"
#include "EQ_Character.h"
#include "EQWorldData.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_LocaleIndex

struct GL {
    char guildMemberIdString[52];    // 0x760
    char levelTextBuffer[100];       // 0x794
    char playerName[64];             // 0x7f8
};

struct S {
    char fourthCountString[12];      // 0x838 (S+0x00)
    char thirdCountString[12];       // 0x844 (S+0x0c)
    int  guildMemberId;              // 0x850 (S+0x18)
    char secondCountString[12];      // 0x854 (S+0x1c)
    int  playerClass;                // 0x860 (S+0x28)
    int  race;                       // 0x864
    int  deity;                      // 0x868
    int  playerLevel;                // 0x86c
    int  playerIndex;                // 0x870
    int  zoneId;                     // 0x874
    char countString[4];             // 0x878
    char levelString[8];             // 0x87c
    char* guildStatusString;         // 0x884
    char _pad1[2];                   // 0x888
    unsigned short zoneStringId;     // 0x88a
    int  stringLength;               // 0x88c
    char _pad2[2];                   // 0x890
    unsigned short guildStatusId;    // 0x892
    unsigned short guildId;          // 0x894
    unsigned short level;            // 0x896
};

void __cdecl msg_who_response(who_response* msg)   // 0x004e4d3d; message 0x200B
{
    char outputBuffer[1024];         // 0x000
    char summaryText[256];           // 0x400
    char simpleZoneNameBuffer[120];  // 0x500
    char zoneInfoText[120];          // 0x578
    char zoneNameBuffer[120];        // 0x5f0
    char guildInfoText[120];         // 0x668
    char lastName[64];               // 0x6e0
    char guildName[64];              // 0x720
    GL gl;                           // 0x760 (gMIS 0x760, levelTextBuffer 0x794, playerName 0x7f8)
    S s;
    unsigned short formatStringId;
    int  currentOffset;
    who_response* p = msg;

    currentOffset = 0;
    if (p->beginTextToken != 0xffff) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(p->beginTextToken, 0)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(p->separator); // 0x005380fd
    }
    s.playerIndex = 0;
    if (p->totalLines > 0) {
        do {
            outputBuffer[0] = 0;
            memset(outputBuffer + 1, 0, 1023);
            memcpy(&formatStringId, p->lines + currentOffset, 2);  // 0x005c6c50
            currentOffset += 2;
            if (formatStringId == STR_ZONE_IS_UP || formatStringId == STR_ZONE_ISNT_READY_YET) {
                memcpy(&s.zoneId, p->lines + currentOffset, 4);  // 0x005c6c50
                currentOffset += 4;
                simpleZoneNameBuffer[0] = 0;
                memset(simpleZoneNameBuffer + 1, 0, 119);
                g_pEQWorldData->GetZoneNameFromIndex(s.zoneId, simpleZoneNameBuffer); // 0x00523f73
                formatStringWithParameters(outputBuffer, formatStringId, simpleZoneNameBuffer,   // 0x004e547a
                    0, 0, 0, 0, 0, 0, 0, 0);
            } else {
                gl.playerName[0] = 0;
                memset(gl.playerName + 1, 0, 63);
                lastName[0] = 0;
                memset(lastName + 1, 0, 63);
                guildName[0] = 0;
                memset(guildName + 1, 0, 63);
                gl.levelTextBuffer[0] = 0;
                memset(gl.levelTextBuffer + 1, 0, 99);
                s.guildStatusString = g_0x0062ffe0;
                memcpy(&s.guildId, p->lines + currentOffset, 2);  // 0x005c6c50
                currentOffset += 2;
                s.stringLength = strlen(p->lines + currentOffset);  // 0x005c69d0
                strcpy(gl.playerName, p->lines + currentOffset);  // 0x005c63c0
                currentOffset += s.stringLength + 1;
                memcpy(&s.level, p->lines + currentOffset, 2);  // 0x005c6c50
                currentOffset += 2;
                s.stringLength = strlen(p->lines + currentOffset);  // 0x005c69d0
                strcpy(lastName, p->lines + currentOffset);  // 0x005c63c0
                currentOffset += s.stringLength + 1;
                memcpy(&s.guildMemberId, p->lines + currentOffset, 4);  // 0x005c6c50
                currentOffset += 4;
                memcpy(&s.guildStatusId, p->lines + currentOffset, 2);  // 0x005c6c50
                currentOffset += 2;
                memcpy(&s.zoneStringId, p->lines + currentOffset, 2);  // 0x005c6c50
                currentOffset += 2;
                memcpy(&s.zoneId, p->lines + currentOffset, 4);  // 0x005c6c50
                currentOffset += 4;
                memcpy(&s.playerClass, p->lines + currentOffset, 2);  // 0x005c6c50
                currentOffset += 2;
                memcpy(&s.playerLevel, p->lines + currentOffset, 2);  // 0x005c6c50
                currentOffset += 2;
                memcpy(&s.race, p->lines + currentOffset, 2);  // 0x005c6c50
                currentOffset += 2;
                s.stringLength = strlen(p->lines + currentOffset);  // 0x005c69d0
                strcpy(guildName, p->lines + currentOffset);  // 0x005c63c0
                currentOffset += s.stringLength + 1;
                memcpy(&s.deity, p->lines + currentOffset, 2);  // 0x005c6c50
                currentOffset += 2;
                if (s.guildStatusId != 0xffff) {
                    s.guildStatusString = g_pStringTable->getString(s.guildStatusId, 0); // 0x007f9490; 0x00550efe
                }
                switch (formatStringId) {
                case STR_WHOALL_GM:
                case STR_WHOALL_ALL:
                    guildInfoText[0] = 0;
                    memset(guildInfoText + 1, 0, 119);
                    zoneInfoText[0] = 0;
                    memset(zoneInfoText + 1, 0, 119);
                    s.levelString[0] = 0;
                    memset(s.levelString + 1, 0, 4);
                    zoneNameBuffer[0] = 0;
                    memset(zoneNameBuffer + 1, 0, 119);
                    if (s.guildId != 0xffff) {
                        if (s.guildId == 0x138b) {
                            gl.guildMemberIdString[0] = 0;
                            memset(gl.guildMemberIdString + 1, 0, 49);
                            _ltoa(s.guildMemberId, gl.guildMemberIdString, 10);  // 0x005d6634
                            formatStringWithParameters(guildInfoText, s.guildId, gl.guildMemberIdString, guildName,   // 0x004e547a
                                0, 0, 0, 0, 0, 0, 0);
                        } else if (s.guildId == 0x138c) {
                            formatStringWithParameters(guildInfoText, STR_WHOALL_USERPID, guildName,   // 0x004e547a
                                0, 0, 0, 0, 0, 0, 0, 0);
                        }
                    }
                    if (s.level != 0xffff)
                        _itoa(s.level, gl.levelTextBuffer, 10);  // 0x005d65ab
                    if (s.zoneStringId != 0xffff) {
                        if (g_LocaleIndex == 1)
                            g_pEQWorldData->GetFullZoneName(s.zoneId, zoneNameBuffer); // 0x00523e49
                        else
                            g_pEQWorldData->GetZoneNameFromIndex(s.zoneId, zoneNameBuffer); // 0x00523f73
                        formatStringWithParameters(zoneInfoText, s.zoneStringId, zoneNameBuffer,   // 0x004e547a
                            0, 0, 0, 0, 0, 0, 0, 0);
                    }
                    _itoa((short)s.playerLevel, s.levelString, 10);  // 0x005d65ab
                    if (formatStringId == STR_WHOALL_GM) {
                        formatStringWithParameters(outputBuffer, formatStringId, gl.levelTextBuffer, s.levelString,   // 0x004e547a
                            (char*)(g_pCharInfo->KunarkClass(s.playerClass, s.playerLevel, s.deity, 0)), // 0x004bc06a
                            gl.playerName,
                            g_pCharInfo->getRaceString(s.race), // 0x004bbd39
                            zoneInfoText, guildInfoText, s.guildStatusString, 0);
                    } else {
                        formatStringWithParameters(outputBuffer, formatStringId, gl.levelTextBuffer, s.levelString,   // 0x004e547a
                            (char*)(g_pCharInfo->KunarkClass(s.playerClass, s.playerLevel, s.deity, 0)), // 0x004bc06a
                            gl.playerName,
                            g_pCharInfo->getRaceString(s.race), // 0x004bbd39
                            lastName, zoneInfoText, guildInfoText, s.guildStatusString);
                    }
                    break;
                case STR_WHOALL_ROLE:
                    if (s.level != 0xffff)
                        _itoa(s.level, gl.levelTextBuffer, 10);  // 0x005d65ab
                    formatStringWithParameters(outputBuffer, formatStringId, gl.levelTextBuffer, gl.playerName,   // 0x004e547a
                        lastName, s.guildStatusString, 0, 0, 0, 0, 0);
                    break;
                case STR_WHOALL_ANON:
                    if (s.level != 0xffff)
                        _itoa(s.level, gl.levelTextBuffer, 10);  // 0x005d65ab
                    formatStringWithParameters(outputBuffer, formatStringId, gl.levelTextBuffer, gl.playerName,   // 0x004e547a
                        s.guildStatusString, 0, 0, 0, 0, 0, 0);
                    break;
                default:
                    break;
                }
            }
            g_pEverQuest->dsp_chat(outputBuffer, 0xa, 1); // 0x00537f99
            s.playerIndex++;
        } while (s.playerIndex < p->totalLines);
    }

    if (p->endTextToken == 0xffff)
        return;
    switch (p->endTextToken) {
    case STR_WHOALL_SINGLE:
    case STR_THERE_IS_ZONE_SERVER_UP:
    case STR_THERE_ARE_ZONE_SERVERS_UP:
    case STR_WHOALL_COUNT:
        _itoa(p->count, s.countString, 10);  // 0x005d65ab
        formatStringWithParameters(summaryText, p->endTextToken, s.countString,   // 0x004e547a
            0, 0, 0, 0, 0, 0, 0, 0);
        break;
    case STR_WHOALL_NO_RESULTS:
    case STR_WHOALL_CUT_SHORT:
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(p->endTextToken, 0)); // 0x007f9490; 0x00550efe
        return;
    case STR_THERE_ARE_PLAYERS_IN_EVERQUEST_COUNT_NO_ACTIVE_CHAR:
        _itoa(p->count, s.countString, 10);  // 0x005d65ab
        _itoa(p->totalPlayers, s.secondCountString, 10);  // 0x005d65ab
        _itoa(p->noActiveCharCount, s.thirdCountString, 10);  // 0x005d65ab
        formatStringWithParameters(summaryText, p->endTextToken, s.secondCountString, s.countString,   // 0x004e547a
            s.thirdCountString, 0, 0, 0, 0, 0, 0);
        break;
    case STR_THERE_ARE_PLAYERS_IN_EVERQUEST_COUNT_FILTERED:
        _itoa(p->count, s.countString, 10);  // 0x005d65ab
        _itoa(p->totalPlayers, s.secondCountString, 10);  // 0x005d65ab
        _itoa(p->filteredCount, s.fourthCountString, 10);  // 0x005d65ab
        formatStringWithParameters(summaryText, p->endTextToken, s.secondCountString, s.countString,   // 0x004e547a
            s.fourthCountString, 0, 0, 0, 0, 0, 0);
        break;
    case STR_THERE_ARE_PLAYERS_IN_EVERQUEST_COUNT_NO_ACTIVE_CHAR_FILTERED:
        _itoa(p->count, s.countString, 10);  // 0x005d65ab
        _itoa(p->totalPlayers, s.secondCountString, 10);  // 0x005d65ab
        _itoa(p->filteredCount, s.fourthCountString, 10);  // 0x005d65ab
        _itoa(p->noActiveCharCount, s.thirdCountString, 10);  // 0x005d65ab
        formatStringWithParameters(summaryText, p->endTextToken, s.secondCountString, s.countString,   // 0x004e547a
            s.thirdCountString, s.fourthCountString, 0, 0, 0, 0, 0);
        break;
    default:
        return;
    }
    g_pEverQuest->dsp_chat(summaryText); // 0x005380fd
}
#pragma function(memset)
