#include "CDisplay.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // Inspect_Struct, message 0x40B5 in; inspect, 0x40B6 out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x007cf208; // showInspectMessage
extern int g_0x007f6f68; // last inspect time
// 0x004e769d msg_req_inspect
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(void*, int, void*, int, int);  // 0x0054e51a; send_message

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" char g_0x007f69f8[];   // 0x007f69f8 (the block; uses below at offsets into it)
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0


void __cdecl msg_req_inspect(Inspect_Struct* msg)   // 0x004e769d; message 0x40B5
{
    char chatMessage[512];
    inspect pkt;
    char* currentItemNamePtr;

    unsigned int timer = g_pDisplay->GameTimeMs;
    if ((unsigned int)(g_0x007f6f68 + 0x3e8) <= timer) {
        g_0x007f6f68 = timer;
        pkt.target = msg->PlayerID;
        pkt.source = g_pSelf->SpawnId;
        strcpy(pkt.text, g_0x0062ffe0);  // 0x005c63c0; 0x0062ffe0
        strcpy(pkt.text, (g_0x007f69f8 + 2));  // 0x005c63c0; 0x007f69fa
        strcpy(pkt.title, g_pCharInfo->Unknown0062);  // 0x005c63c0

        short* itemIdPtr = pkt.image;
        int i = 0;
        do {
            currentItemNamePtr = pkt.name[i];
            strcpy(currentItemNamePtr, g_0x0062ffe0);  // 0x005c63c0; 0x0062ffe0
            *itemIdPtr = -1;
            if (g_pCharInfo != 0) {
                EQ_Item* item = g_pCharInfo->Inventory[i];
                if (item != 0) {
                    strcpy(currentItemNamePtr, item->Name);  // 0x005c63c0
                    *itemIdPtr = g_pCharInfo->Inventory[i]->IconID;
                }
            }
            i++;
            itemIdPtr++;
        } while (i < 22);

        unsigned short spawnId = msg->PlayerID;
        EQPlayer* targetEntity;
        if (spawnId <= 0 || spawnId >= 0x1388)
            targetEntity = 0;
        else
            targetEntity = g_EntityArray[spawnId];

        if (targetEntity != 0 && targetEntity != g_pSelf && g_ShowInspectMessage == 1) {   // 0x007cf208
            build_token_string_PARAM((char*)(chatMessage), (int)(STR_IS_LOOKING_AT_YOUR_EQUIPMENT), targetEntity->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(chatMessage, 0x111, 1); // 0x00537f99
        }

        send_message(&g_world, OP_InspectAnswer, &pkt, 0x6d0, 1);   // 0x0054e51a
    }
}
