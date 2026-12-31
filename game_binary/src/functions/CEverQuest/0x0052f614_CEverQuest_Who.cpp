#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
// 0x0052f614 CEverQuest::Who(char*)

#include <string.h>  // _strnicmp, strcpy, strlen, strcat (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include <ctype.h>  // isdigit (the real C runtime header)
extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (connection)

extern "C" int  UTF8_stricmp(char*, char*);          // 0x00555d15; UTF8_stricmp
extern "C" int  UTF8_strncmp(char*, char*, int);     // 0x00555d60
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
char* GetPlayerGuildName(short);                             // 0x0054c7e1
extern "C" int  UTF8_isdigit(char*, int);            // 0x00556124; UTF8_isdigit
int __cdecl FindGuildIndexName(char* name);   // definer's C++ declaration; 0x0054c56e
extern "C" void send_message(int, int, char*, int, int); // 0x0054e51a; send_message


#include "StringTable.h"

#include "CEverQuest.h"

#define StrTabP   g_pStringTable   // 0x007f9490

#include "EQ_Character.h"
#include "EQWorldData.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"
extern "C" char strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND[];   // 0x0060679c (the block; uses below at offsets into it)
extern "C" char strings_IsNotInAGuild[];   // 0x00612668 (the block; uses below at offsets into it)
void CEverQuest::Who(char* args)   // 0x0052f614
{
    char wordBuf[768];
    char friendsListBuffer[2048];
    char guildNameBuffer[128];
    char zoneNameBuffer[128];
    char guildFormatBuffer[128];
    char outputMessageBuffer[128];
    char counterFormatBuffer[20];
    char afkStatusBuffer[16];
    char linkdeadStatusBuffer[16];
    char lfgStatusBuffer[16];
    char traderStatusBuffer[16];
    char gmStatusBuffer[16];
    msg_who_req wd;   // message 0x40F4: the /who request

    wd.name[0] = 0;
    char maxLevelFilterSet = 0;
    char minLevelFilterSet = 0;
    char classFilterSet = 0;
    int whoFilterMode = 0;
    int matchingPlayerCount = 0;
    wd.gm = -1;
    wd.guild = -1;
    wd.hilvl = -1;
    wd.lolvl = -1;
    wd.cclass = -1;
    wd.race = -1;
    int inputMaxLevel = -1;
    int inputMinLevel = -1;
    char raceFilterSet = 0;
    int filterArgIndex = 0;

    while ((short)filterArgIndex < 6) {
        char* commandArgument = wordBuf + (short)filterArgIndex * 0x80;
        args = g_pEverQuest->GrabFirstWord(args, commandArgument); // 0x00545aae
        if (strlen(commandArgument) < 1) break;  // 0x005c69d0

        if (UTF8_stricmp(commandArgument, StrTabP->getString(STR_CORPSE, 0)) == 0) { // 0x00555d15; 0x00550efe
            whoFilterMode = 2;
        } else if (UTF8_stricmp(commandArgument, StrTabP->getString(STR_ALL, 0)) == 0 || // 0x00555d15; 0x00550efe
                   UTF8_stricmp(commandArgument, "all") == 0) {   // 0x00555d15; 0x0060d004
            whoFilterMode = 3;
        } else if (UTF8_stricmp(commandArgument, StrTabP->getString(STR_GM, 0)) == 0 || // 0x00555d15; 0x00550efe
                   UTF8_stricmp(commandArgument, "GM") == 0) {   // 0x00555d15; 0x005fe5b8
            wd.gm = 1;
        } else if (UTF8_stricmp(commandArgument, StrTabP->getString(STR_NONGM, 0)) == 0) { // 0x00555d15; 0x00550efe
            wd.gm = 0;
        } else if (UTF8_stricmp(commandArgument, StrTabP->getString(STR_FRIEND, 0)) == 0 || // 0x00555d15; 0x00550efe
                   UTF8_stricmp(commandArgument, strings_IsNotInAGuild + 244) == 0) {   // 0x00555d15; 0x0061275c
            wd.guild = -2;
        } else if (UTF8_stricmp(commandArgument, StrTabP->getString(STR_LFG, 0)) == 0) { // 0x00555d15; 0x00550efe
            wd.guild = -3;
        } else if (UTF8_stricmp(commandArgument, strings_IsNotInAGuild + 236) == 0 && (short)whoFilterMode != 3) {   // 0x00555d15; 0x00612754
            wd.guild = -4;
        } else {
            if (UTF8_strncmp(commandArgument, StrTabP->getString(STR_GUILD, 0), 5) == 0 && // 0x00555d60; 0x00550efe
                isdigit((signed char)wordBuf[(short)filterArgIndex * 0x80 + 5]) != 0) {  // 0x005c85a4
                strcpy(guildNameBuffer, wordBuf + (short)filterArgIndex * 0x80 + 5);  // 0x005c63c0
                int gv = atoi(guildNameBuffer);  // 0x005c67f6
                wd.guild = (short)gv;
                EQTRACE(strings_IsNotInAGuild + 216, (short)gv);   // 0x00402314; 0x00612740
                strcpy(wd.name, GetPlayerGuildName(wd.guild));  // 0x0054c7e1; 0x005c63c0
                goto cont;
            }
            if (UTF8_stricmp(commandArgument, StrTabP->getString(STR_GUILD, 0)) == 0) { // 0x00555d15; 0x00550efe
                if (g_pSelf->GuildId == -1) {
                    dsp_chat(StrTabP->getString(STR_YOU_ARENT_IN_A_GUILD_SO, 0), 0x111, 1); // 0x00550efe
                } else {
                    wd.guild = g_pSelf->GuildId;
                    strcpy(wd.name, GetPlayerGuildName(wd.guild));  // 0x0054c7e1; 0x005c63c0
                    goto cont;
                }
            }
            if (classFilterSet == 0) {
                int idx = 1;
                while ((short)idx < 0x21) {
                    if ((short)whoFilterMode == 1) {
                        if (_strnicmp((char*)(GetClassDesc(idx)), commandArgument,  // 0x005d6660
                                         strlen(commandArgument)) == 0) {  // 0x005c69d0
                            classFilterSet = 1;
                            wd.cclass = (short)idx;
                            goto cont;
                        }
                    } else {
                        if (_strnicmp((char*)(g_pCharInfo->GetClassDesc(idx)), commandArgument,  // 0x005d6660
                                         strlen(commandArgument)) == 0) {  // 0x005c69d0
                            classFilterSet = 1;
                            wd.cclass = (short)idx;
                            goto cont;
                        }
                    }
                    idx++;
                }
            }
            if (raceFilterSet == 0) {
                int ridx = 0;
                while ((short)ridx < 0x14b) {
                    if ((short)whoFilterMode == 1) {
                        if (_strnicmp((char*)(GetRaceDesc(ridx)), commandArgument,  // 0x0052db3a; 0x005d6660
                                         strlen(commandArgument)) == 0) {  // 0x005c69d0
                            raceFilterSet = 1;
                            wd.race = (short)ridx;
                            goto cont;
                        }
                    } else {
                        if (_strnicmp(g_pCharInfo->getRaceString(ridx), commandArgument,  // 0x005d6660; 0x004bbd39
                                         strlen(commandArgument)) == 0) {  // 0x005c69d0
                            raceFilterSet = 1;
                            wd.race = (short)ridx;
                            goto cont;
                        }
                    }
                    ridx++;
                }
            }
            if (UTF8_isdigit(commandArgument, 0) != 0) {   // 0x00556124
                if (minLevelFilterSet == 0) {
                    minLevelFilterSet = 1;
                    inputMinLevel = atoi(commandArgument);  // 0x005c67f6
                    goto cont;
                }
                if (maxLevelFilterSet == 0) {
                    maxLevelFilterSet = 1;
                    inputMaxLevel = atoi(commandArgument);  // 0x005c67f6
                    goto cont;
                }
            }
            {
                int gi = FindGuildIndexName(commandArgument);   // 0x0054c56e
                if (gi != -1) {
                    wd.guild = (short)gi;
                    strcpy(wd.name, commandArgument);  // 0x005c63c0
                    EQTRACE(strings_IsNotInAGuild + 164, commandArgument, wd.guild);   // 0x00402314; 0x0061270c
                } else {
                    strcpy(wd.name, commandArgument);  // 0x005c63c0
                }
            }
        }
cont:
        filterArgIndex++;
    }

    {
        short hi = (short)inputMaxLevel;
        short lo = (short)inputMinLevel;
        if (lo > 0 || hi > 0) {
            if (lo < 1) {
                lo = hi;
            } else {
                if (hi < 1) hi = lo;
                if (hi > lo) {
                    wd.lolvl = lo;
                    wd.hilvl = hi;
                    goto afterLevel;
                }
            }
            wd.lolvl = hi;
            wd.hilvl = lo;
        }
    }
afterLevel:

    if ((short)whoFilterMode == 3) {
        if (wd.guild == -2) {
        int n = 0;
        friendsListBuffer[0] = 0;
        char* cur = g_FriendsList[0];
        do {
            if (*cur != 0 && strlen(cur) <= 0xf) {  // 0x005c69d0
                if (strlen(cur) + 2 + strlen(friendsListBuffer) < 0x800) {  // 0x005c69d0
                    if (n == 0) {
                        strcpy(friendsListBuffer, cur);  // 0x005c63c0
                    } else {
                        strcat(friendsListBuffer, strings_THINGSCANTBESTUNNEDFORLESSTHAN1SECOND + 88);  // 0x005c63d0; 0x006067f4
                        strcat(friendsListBuffer, cur);  // 0x005c63d0
                    }
                    n++;
                }
            }
            cur += 0x40;
        } while ((int)cur < (int)g_FriendsList[30]);
        if (n > 0) {
            unsigned int flen = strlen(friendsListBuffer) + 1;  // 0x005c69d0
            send_message((int)&g_world, OP_FriendsWho, friendsListBuffer, flen, 1);   // 0x0054e51a; message 0x41C5: the friends list as text, strlen + 1 bytes; no record (a text message)
            dsp_chat(StrTabP->getString(STR_FRIENDS_CURRENTLY_ON_EVERQUEST, 0), 0x119, 1); // 0x00550efe
            dsp_chat(strings_IsNotInAGuild + 128, 0x119, 1);   // 0x006126e8
        } else {
            dsp_chat(StrTabP->getString(STR_YOU_HAVE_NO_FRIENDS_BUT_YOU, 0), 0x119, 1); // 0x00550efe
        }
        } else {
            send_message((int)&g_world, OP_WhoAllRequest, (char*)&wd, sizeof(wd), 1);   // 0x0054e51a
        }
    } else {
        if (wd.guild == -3)
            dsp_chat(StrTabP->getString(STR_PLAYERS_LOOKING_FOR_GROUPS, 0), 0x119, 1); // 0x00550efe
        else
            dsp_chat(StrTabP->getString(STR_PLAYERS_ON_EVERQUEST, 0), 0x119, 1); // 0x00550efe
        dsp_chat(strings_IsNotInAGuild + 100, 0x119, 1);   // 0x006126cc

        EQPlayer* entity = g_pEntityList;
        char isNPCFlag;
        char matchesFilter;
        EQPMInfo* actor;
        while (entity != 0) {
            isNPCFlag = 1;
            if (wd.cclass != -1 &&
                (entity->Class != wd.cclass || entity->AnonymousState != 0))
                isNPCFlag = 0;
            if (wd.race != -1 &&
                (entity->Race != wd.race || entity->AnonymousState != 0))
                isNPCFlag = 0;
            if (wd.lolvl != -1) {
                short lvl = entity->Level;
                if (lvl < wd.lolvl || lvl > wd.hilvl || entity->AnonymousState != 0)
                    isNPCFlag = 0;
            }
            if (wd.gm != -1 && (char)(char)(entity)->IsGameMaster != wd.gm)
                isNPCFlag = 0;
            short gf = wd.guild;
            if (gf == -3) {
                actor = entity->ActorInfo;
                if (actor == 0) goto checkName;
                if (actor->IsLookingForGroup != 0) goto checkName;
                isNPCFlag = 0;
            }
            if (gf == -4) {
                actor = entity->ActorInfo;
                if (actor == 0) goto checkName;
                if (actor->IsTrader != 0) goto checkName;
                isNPCFlag = 0;
            }
            if (gf > -1) {
                if (entity->GuildId != gf) isNPCFlag = 0;
                goto afterName;
            }
checkName:
            if (wd.name[0] != 0) {
                if (_strnicmp(wd.name, entity->Name, strlen(wd.name)) != 0)  // 0x005c69d0; 0x005d6660
                    isNPCFlag = 0;
            }
afterName:
            if ((char)(entity)->IsGameMaster != 0 && entity->AnonymousState != 0)
                isNPCFlag = 0;
            if (isNPCFlag) {
                if (entity->GuildId == -1 || entity->AnonymousState == 1) {
                    guildFormatBuffer[0] = 0;
                } else {
                    sprintf(guildFormatBuffer, strings_IsNotInAGuild + 92,  // 0x005c5f6c; 0x006126c4
                                 GetPlayerGuildName(entity->GuildId));   // 0x0054c7e1
                }
                if (entity->IsAwayFromKeyboard != 0)
                    strcpy(afkStatusBuffer, StrTabP->getString(STR_WHOALL_AFK, 0));  // 0x005c63c0; 0x00550efe
                else
                    afkStatusBuffer[0] = 0;
                if ((char)(entity)->IsGameMaster != 0)
                    strcpy(gmStatusBuffer, StrTabP->getString(STR_WHOALL_GM_FLAG, 0));  // 0x005c63c0; 0x00550efe
                else
                    gmStatusBuffer[0] = 0;
                if ((char)(entity)->IsLinkDead != 0 && (char)(entity)->IsPlayerKill == 0)
                    strcpy(linkdeadStatusBuffer, StrTabP->getString(STR_WHOALL_LD, 0));  // 0x005c63c0; 0x00550efe
                else
                    linkdeadStatusBuffer[0] = 0;
                if (entity->ActorInfo->IsLookingForGroup == 1)
                    strcpy(lfgStatusBuffer, StrTabP->getString(STR_WHOALL_LFG, 0));  // 0x005c63c0; 0x00550efe
                else
                    lfgStatusBuffer[0] = 0;
                if (entity->ActorInfo->IsTrader == 1)
                    strcpy(traderStatusBuffer, StrTabP->getString(STR_WHOALL_TRADER, 0));  // 0x005c63c0; 0x00550efe
                else
                    traderStatusBuffer[0] = 0;

                if ((short)whoFilterMode == 0) {
                    if ((char)(entity)->Type == 0) {
                        if (entity->AnonymousState != 0) {
                            sprintf(outputMessageBuffer, strings_IsNotInAGuild + 68,  // 0x005c5f6c; 0x006126ac
                                traderStatusBuffer, afkStatusBuffer,
                                linkdeadStatusBuffer, gmStatusBuffer,
                                StrTabP->getString(STR_ANONYMOUS, 0), // 0x00550efe
                                trimName(entity->Name),
                                guildFormatBuffer, lfgStatusBuffer);
                        } else {
                            sprintf(outputMessageBuffer, strings_IsNotInAGuild + 40,  // 0x005c5f6c; 0x00612690
                                traderStatusBuffer, afkStatusBuffer,
                                linkdeadStatusBuffer, gmStatusBuffer,
                                entity->Level,
                                (g_pCharInfo->*(char* (EQ_Character::*)(short, short, int, int))&EQ_Character::KunarkClass)(entity->Class, entity->Level, 0x18c, 0),   // 0x004bc06a (re-typed: the caller's char* result / short / int arguments kept)
                                trimName(entity->Name),
                                g_pCharInfo->getRaceString(entity->Race), // 0x004bbd39
                                guildFormatBuffer, lfgStatusBuffer);
                        }
                        dsp_chat(outputMessageBuffer, 0x119, 1);
                        matchingPlayerCount++;
                    }
                } else if (((short)whoFilterMode != 0x4e20 ||
                            ((short)(entity)->Deity == DEITY_MNPC && (char)(entity)->Type != 1)) &&
                           ((short)whoFilterMode != 1 || (char)(entity)->Type != 1) &&
                           ((short)whoFilterMode == 2 && entity->Type >= 2)) {
                    if (_strnicmp(entity->Name, g_pCharInfo->Name,  // 0x005d6660
                                     strlen(g_pCharInfo->Name)) == 0) {  // 0x005c69d0
                        sprintf(outputMessageBuffer, strings_IsNotInAGuild + 24,  // 0x005c5f6c; 0x00612680
                            entity->Level,
                            (g_pCharInfo->*(char* (EQ_Character::*)(short, short, int, int))&EQ_Character::KunarkClass)(entity->Class, entity->Level, 0x18c, 0),   // 0x004bc06a (re-typed: the caller's char* result / short / int arguments kept)
                            trimName(entity->Name),
                            g_pCharInfo->getRaceString(entity->Race)); // 0x004bbd39
                        dsp_chat(outputMessageBuffer, 0x119, 1);
                        matchingPlayerCount++;
                    }
                }
            }
            entity = entity->Next;
        }

        g_pEQWorldData->GetFullZoneName((int)g_pSelf->ZoneId, zoneNameBuffer); // 0x00523e49
        if ((short)matchingPlayerCount > 1) {
            sprintf(counterFormatBuffer, "%d", (short)matchingPlayerCount);  // 0x005c5f6c; 0x005fb348
            build_token_string_PARAM((char*)(outputMessageBuffer), (int)(STR_THERE_ARE_PLAYERS_IN), (char*)(counterFormatBuffer), (char*)(zoneNameBuffer), 0, 0, 0, 0, 0, 0, 0);
        } else {
            if ((short)matchingPlayerCount == 0)
                build_token_string_PARAM((char*)(outputMessageBuffer), (int)(STR_THERE_ARE_NO_PLAYERS_IN_THAT), (char*)(zoneNameBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
            else
                build_token_string_PARAM((char*)(outputMessageBuffer), (int)(STR_THERE_IS_1_PLAYER_IN), (char*)(zoneNameBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
        }
        dsp_chat(outputMessageBuffer, 0x119, 1);
    }
}
