#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQMisc.h"   // g_AnonymousState
extern int g_0x00798ad0; // best guess: AnonBoolean
extern int g_0x00799784; // best guess: g_campExitCode
// The getString calls are inline (no intermediate variable), so that c2.dll hoists PUSH 3 / PUSH 2 above the inner call.

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"
#include "CDisplay.h"


#include "CEverQuest.h"



#include "Packets.h"   // spawnAppearance

extern "C" int  __cdecl UTF8_strnicmp(char*, char*, int);   // 0x00555db4
extern "C" void __cdecl send_message(void*, int, void*, int, int);   // 0x0054e51a

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_roleplay
// 0x004fc433
void do_roleplay(EQPlayer* self, char* commandArgs)
{
    char chatMessage[256];
    spawnAppearance packet;

    if (UTF8_strnicmp(commandArgs, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        EQPlayer* Self = g_pSelf;
        Self->AnonymousState = (Self->AnonymousState != 2);
    } else {
        if (UTF8_strnicmp(commandArgs, g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
            EQPlayer* Self = g_pSelf;
            Self->AnonymousState = (Self->AnonymousState != 0) + 2;
        } else {
            EQPlayer* Self = g_pSelf;
            switch (Self->AnonymousState) {
                case 0: Self->AnonymousState = 2; break;
                case 1: Self->AnonymousState = 3; break;
                case 2: Self->AnonymousState = 0; break;
                case 3: Self->AnonymousState = 1; break;
                default: Self->AnonymousState = 0; break;
            }
        }
    }

    {
        char* msgFmt;
        if (g_pSelf->AnonymousState > 1) {
            msgFmt = g_pStringTable->getString(STR_YOU_ARE_NOW_ROLEPLAYING, 0); // 0x007f9490; 0x00550efe
        } else {
            msgFmt = g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_ROLEPLAYING, 0); // 0x007f9490; 0x00550efe
        }
        sprintf(chatMessage, msgFmt);  // 0x005c5f6c
        g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99

        packet.type = 0x15;
        packet.spawn_id = self->SpawnId;
        packet.value = self->AnonymousState;
        send_message(&g_world, OP_SpawnAppearance, &packet, sizeof(packet), 1);   // 0x0054e51a

        g_pCharInfo->AnonymousState = (char)g_pSelf->AnonymousState;
        g_0x00799784 = 5;
        g_pEverQuest->SavePC(0, 1, 10); // 0x00535eca
        g_AnonymousState = g_pSelf->AnonymousState;   // 0x00798ad0
        g_pEverQuest->saveOptions(); // 0x0053698a
        g_pDisplay->SetNameSpriteTint(g_pSelf); // 0x004b114d
    }
}
#pragma optimize("", on)
