#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x00798ad0; // AnonBoolean
extern int g_0x00799784; // campExitCode
// 0x004fc5d1 /anonymous command handler
// Pattern model: /roleplay (0x004fc433) — same TU EverQuest.cpp
// __cdecl, callee-saved EBX/ESI/EDI, EBX = zero cache, EBP frame, 0x108 locals

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"
#include "CDisplay.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8



#include "Packets.h"   // spawnAppearance

extern "C" int  __cdecl UTF8_strnicmp(char*, char*, int);   // 0x00555db4
extern "C" void __cdecl send_message(void*, int, void*, int, int);   // 0x0054e51a

#pragma optimize("y", off)
void __cdecl do_anonymous(EQPlayer* entity, char* commandParam)   // 0x004fc5d1
{
    char chatMessage[256];
    spawnAppearance packet;

    if (entity == 0) return;
    if (entity->Type != 0) return;

    EQPlayer* self = g_pSelf;
    if (entity != self && self->IsGameMaster == 0) {
        entity = self;
    }

    if (entity->AnonymousState > 1) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_MAY_NOT_USE_ANONYMOUS_WHILE, 0), // 0x007f9490; 0x00550efe
            0x111, 1);
        return;
    }

    if (UTF8_strnicmp(commandParam,   // 0x00555db4
            g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x007f9490; 0x00550efe
        entity->AnonymousState = 0;
    } else if (UTF8_strnicmp(commandParam,   // 0x00555db4
            g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x007f9490; 0x00550efe
        entity->AnonymousState = 1;
    } else {
        entity->AnonymousState = 1 - entity->AnonymousState;
    }

    if (entity->AnonymousState != 0) {
        if (entity == g_pSelf) {
            sprintf(chatMessage,  // 0x005c5f6c
                g_pStringTable->getString(STR_YOU_ARE_NOW_ANONYMOUS_COMMAND, 0)); // 0x007f9490; 0x00550efe
        } else {
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_IS_NOW_ANONYMOUS), (char*)(g_pEverQuest->trimName(entity->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        }
    } else {
        if (entity == g_pSelf) {
            sprintf(chatMessage,  // 0x005c5f6c
                g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_ANONYMOUS_COMMAND, 0)); // 0x007f9490; 0x00550efe
        } else {
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_IS_NO_LONGER_ANONYMOUS), (char*)(g_pEverQuest->trimName(entity->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        }
    }

    g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99

    packet.type = 0x15;
    packet.spawn_id = entity->SpawnId;
    packet.value = entity->AnonymousState;
    send_message(&g_world, OP_SpawnAppearance, &packet, sizeof(packet), 1);   // 0x0054e51a

    {
        EQPlayer* s = g_pSelf;
        if (entity == s) {
            g_pCharInfo->AnonymousState = (char)s->AnonymousState;
            g_0x00799784 = 5;
            g_pEverQuest->SavePC(0, 1, 0xb); // 0x00535eca
            g_AnonymousState = g_pSelf->AnonymousState;   // 0x00798ad0
            g_pEverQuest->saveOptions(); // 0x0053698a
        }
    }

    g_pDisplay->UpdateNameSprite((EQPlayer*)((int)entity)); // 0x004b0b8c
}
#pragma optimize("", on)
