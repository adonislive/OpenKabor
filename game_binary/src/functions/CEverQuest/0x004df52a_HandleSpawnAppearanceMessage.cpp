#include "EQ_PC.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // memcpy, memset (the real C runtime header)
extern int g_0x00798ad0; // best guess: AnonBoolean
extern int g_0x00799784; // best guess: g_campExitCode
#include "CBazaarSearchWnd.h"
// 0x004df52a HandleSpawnAppearanceMessage

#include "EQPlayer.h"
#include "CDisplay.h"
#include "EQ_Character.h"


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"
extern "C" unsigned char g_0x008092d8;         // is_new_ui
extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x007f9c94[];   // guild_dat::name of the guild table's first record (the table is placed as two symbols; see GetPlayerGuildName 0x0054c7e1)

extern "C" void send_message(void*, int, void*, int, int);   // 0x0054e51a; send_message

void __cdecl HandleSpawnAppearanceMessage(int callerContext, int OpCode, int packetDataPtr)   // 0x004df52a
{
    spawnAppearance sa;   // message 0x40F5, copied from the packet
    char guildChatMessage[256];
    bazaarCmd cmd;   // message 0x4211, command 9 (the same request as CBazaarSearchWnd's Welcome button)
    EQPlayer* self;

    memcpy(&sa, (void*)packetDataPtr, sizeof(sa));  // 0x005c6c50
    if (sa.spawn_id == 0)
        self = g_pSelf;
    else if (sa.spawn_id > 0 && sa.spawn_id < 5000)
        self = g_EntityArray[sa.spawn_id];
    else
        self = 0;
    if (self == 0)
        return;

    switch (sa.type) {
    case 0:
        self->Type = 2;
        break;
    case 1:
        self->Level = (char)sa.value;
        break;
    case 2:
        self->HpMax = (short)sa.value;
        break;
    case 3:
        if ((int)self == (int)g_pTarget && (int)self != (int)g_pSelf && sa.value != 0
            && (char)self->VisibilityState == 0 && g_pCharInfo != 0) {
            if (g_pCharInfo->TotalSpellAffects(0xd, 1, 0) < 1) // 0x004c6b6d
                g_pTarget = 0;
        }
        self->VisibilityState = (char)sa.value;
        g_pDisplay->SetInvisible(self, sa.value); // 0x004afb1a
        break;
    case 4:
        self->IsPlayerKill = (char)sa.value;
        if ((int)self == (int)g_pSelf)
            g_pCharInfo->IsPlayerKill = (char)sa.value;
        g_pDisplay->SetNameSpriteTint(self); // 0x004b114d
        break;
    case 5:
        if ((char)self->LightType != (char)sa.value) {
            self->LightType = (char)sa.value;
            g_pDisplay->ChangeLight(self); // 0x004af2a3
        }
        break;
    case 14:
        (self)->ChangeStance(sa.value); // 0x0050be3c
        break;
    case 15:
        self->IsSneaking = (char)sa.value;
        break;
    case 16:
        (self)->SetAndReserveID(sa.value); // 0x00520a3f
        g_pEverQuest->send_update_filters(); // 0x00536c36
        if (g_bNewUI != 0 && g_pCharInfo != 0
            && g_pCharInfo->ZoneId == 0x97) {
            memset(&cmd, 0, sizeof(cmd));  // 0x005c6810
            cmd.type = 9;
            send_message(&g_world, OP_BazaarSearch, (char*)&cmd, sizeof(cmd), 1);   // 0x0054e51a
        }
        break;
    case 17:
        self->HpCurrent = (short)sa.value;
        break;
    case 18:
        self->IsLinkDead = (char)sa.value;
        g_pDisplay->UpdateNameSprite(self); // 0x004b0b8c
        if ((int)self == (int)g_pSelf && (char)self->IsLinkDead == 0 && g_pCharInfo != 0)
            g_pCharInfo->StopSpellCast2(1); // 0x004cb4e8
        break;
    case 19:
        (self)->SetNoGrav(sa.value); // 0x0052094c
        {
            EQPMInfo* p84 = self->ActorInfo;
            EQPlayer* mount = p84->Mount;
            if (mount != 0)
                mount->SetNoGrav(sa.value); // 0x0052094c
        }
        break;
    case 29:
        (self)->ChangeHeight((float)sa.value); // 0x0050c160
        break;
    case 27:
        self->Unknown120 = sa.value;
        break;
    case 31:
        if (self->ActorInfo != 0) {
            self->ActorInfo->IsTrader = sa.value;
            if (g_pBazaarSearchWnd != 0)
                (g_pBazaarSearchWnd)->UpdatePlayerUpdateButton(1); // 0x0040556d
        }
        break;
    case 24:
        (self)->SetAfk(sa.value); // 0x00509951
        break;
    case 22:
        if (g_pSelf != 0 && (int)self == (int)g_pSelf) {
            if (g_pCharInfo != 0 && g_pCharInfo->GuildId != sa.value) {
                if (sa.value >= 0) {
                    build_token_string_PARAM((char*)(guildChatMessage), (int)(STR_YOU_HAVE_JOINED), (char*)((int)((guild_dat*)(g_0x007f9c94 - 4))[sa.value].name), 0, 0, 0, 0, 0, 0, 0, 0);
                    g_pEverQuest->dsp_chat(guildChatMessage, 0x111, 1); // 0x00537f99
                } else {
                    if (((guild_dat*)(g_0x007f9c94 - 4))[g_pCharInfo->GuildId].name[0] == 0)
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_A_MEMBER, 0), 0x111, 1); // 0x007f9490; 0x00550efe
                    else {
                        build_token_string_PARAM((char*)(guildChatMessage), (int)(STR_YOU_ARE_NO_LONGER_A_MEMBER_OF), (char*)((int)((guild_dat*)(g_0x007f9c94 - 4))[g_pCharInfo->GuildId].name), 0, 0, 0, 0, 0, 0, 0, 0);
                        g_pEverQuest->dsp_chat(guildChatMessage, 0x111, 1); // 0x00537f99
                    }
                }
                g_pCharInfo->GuildId = (short)sa.value;
            }
        } else {
            if (g_pCharInfo != 0) {
                short entGuild = self->GuildId;
                if (entGuild != sa.value) {
                    short charGuild = g_pCharInfo->GuildId;
                    if (charGuild == sa.value && sa.value >= 0) {
                        build_token_string_PARAM((char*)(guildChatMessage), (int)(STR_HAS_JOINED_YOUR_GUILD), (char*)((int)(self->Name)), 0, 0, 0, 0, 0, 0, 0, 0);
                        g_pEverQuest->dsp_chat(guildChatMessage, 0x111, 1); // 0x00537f99
                    } else if (charGuild == entGuild && entGuild >= 0) {
                        build_token_string_PARAM((char*)(guildChatMessage), (int)(STR_IS_NO_LONGER_A_MEMBER_OF), (char*)((int)(self->Name)), 0, 0, 0, 0, 0, 0, 0, 0);
                        g_pEverQuest->dsp_chat(guildChatMessage, 0x111, 1); // 0x00537f99
                    }
                }
            }
        }
        self->GuildId = (short)sa.value;
        g_pDisplay->UpdateNameSprite(self); // 0x004b0b8c
        break;
    case 23:
        if (g_pSelf != 0 && (int)self == (int)g_pSelf) {
            if (g_pCharInfo != 0) {
                unsigned char curAnon = g_pCharInfo->GuildStatus;
                if (curAnon != sa.value && sa.value >= 0 && sa.value <= 2) {
                    switch (sa.value) {
                    case 0:
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_YOU_ARE_NOW_A_REGULAR_MEMBER, 0), 0x111, 1); // 0x007f9490; 0x00550efe
                        break;
                    case 1:
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_YOU_ARE_NOW_AN_OFFICER_OF, 0), 0x111, 1); // 0x007f9490; 0x00550efe
                        break;
                    case 2:
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_YOU_ARE_NOW_THE_LEADER_OF, 0), 0x111, 1); // 0x007f9490; 0x00550efe
                        break;
                    }
                    g_pCharInfo->GuildStatus = (char)sa.value;
                }
            }
        } else {
            if (g_pCharInfo != 0) {
                short f14c = (short)(self)->GuildStatus;
                if (f14c != sa.value) {
                    short entGuild = self->GuildId;
                    if (g_pCharInfo->GuildId == entGuild && entGuild >= 0
                        && sa.value >= 0 && sa.value <= 2) {
                        switch (sa.value) {
                        case 0:
                            build_token_string_PARAM((char*)(guildChatMessage), (int)(STR_IS_NOW_A_REGULAR_MEMBER_OF), (char*)((int)(self->Name)), 0, 0, 0, 0, 0, 0, 0, 0);
                            g_pEverQuest->dsp_chat(guildChatMessage, 0x111, 1); // 0x00537f99
                            break;
                        case 1:
                            build_token_string_PARAM((char*)(guildChatMessage), (int)(STR_IS_NOW_AN_OFFICER_OF_YOUR), (char*)((int)(self->Name)), 0, 0, 0, 0, 0, 0, 0, 0);
                            g_pEverQuest->dsp_chat(guildChatMessage, 0x111, 1); // 0x00537f99
                            break;
                        case 2:
                            build_token_string_PARAM((char*)(guildChatMessage), (int)(STR_IS_NOW_THE_LEADER_OF_YOUR_GUILD), (char*)((int)(self->Name)), 0, 0, 0, 0, 0, 0, 0, 0);
                            g_pEverQuest->dsp_chat(guildChatMessage, 0x111, 1); // 0x00537f99
                            break;
                        }
                    }
                }
            }
        }
        self->GuildStatus = (unsigned char)sa.value;
        g_pDisplay->UpdateNameSprite(self); // 0x004b0b8c
        break;
    case 30:
        if ((int)self != (int)g_pSelf) {
            self->Type = 1;
            g_pDisplay->UpdateNameSprite(self); // 0x004b0b8c
        }
        break;
    case 25:
        self->PetOwnerSpawnId = (short)sa.value;
        break;
    case 20:
        self->IsGameMaster = (char)sa.value;
        g_pDisplay->SetNameSpriteTint(self); // 0x004b114d
        g_pDisplay->UpdateNameSprite(self); // 0x004b0b8c
        if ((int)self == (int)g_pSelf && g_pCharInfo != 0) {
            g_pCharInfo->IsGameMaster = (char)g_pSelf->IsGameMaster;
            g_0x00799784 = 0x16;
            g_pEverQuest->SavePC(0, 1, 2); // 0x00535eca
        }
        break;
    case 21:
        self->AnonymousState = (unsigned char)sa.value;
        g_pDisplay->SetNameSpriteTint(self); // 0x004b114d
        g_pDisplay->UpdateNameSprite(self); // 0x004b0b8c
        if ((int)self == (int)g_pSelf && g_pCharInfo != 0) {
            g_pCharInfo->AnonymousState = (char)g_pSelf->AnonymousState;
            g_0x00799784 = 5;
            g_pEverQuest->SavePC(0, 1, 3); // 0x00535eca
            g_AnonymousState = g_pSelf->AnonymousState;   // 0x00798ad0
            g_pEverQuest->saveOptions(); // 0x0053698a
        }
        break;
    }

    g_pDisplay->UpdatePlayerActor(self); // 0x004af76e
}
