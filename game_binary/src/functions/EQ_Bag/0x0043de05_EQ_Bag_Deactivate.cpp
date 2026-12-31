#include "EQ_HSlider2.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_HSlider.h"
#include "EqSoundManager.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
// 0x0043de05 EQ_Bag_Deactivate  __thiscall, this=ESI

#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(
    const char*, const char*, const char*, const char*);
extern "C" int g_0x0063aeb0;     // table base {int x; int y;}
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int g_0x007d0258;     // g_characterStatusEffect
#include "EQ_Main.h"

extern "C" void send_message(int, int, void*, int, int);// 0x0054e51a; send_message __cdecl

#include "EQ_Overlay.h"
#include "EQ_Container.h"




#include "EQ_Bag.h"
#include "EQMisc.h"   // g_WaitingForNPC
#include "Packets.h"   // chestLock 0x40D7, eq_exception 0x4148 (out)
void EQ_Bag::Deactivate()   // 0x0043de05
{
    eq_exception errorPacket;   // message 0x4148
    char key[32];
    char value[32];
    chestLock chestMsg;   // message 0x40D7: close this world container

    TradeMyBag = 0;
    TradeTargetBag = 0;
    BankBag = 0;

    if (BagIndex != -1) {
        sprintf(key, "Bag_%d_X", BagIndex);  // 0x005c5f6c; 0x005fea8c
        sprintf(value, (const char*)"%d",  // 0x005c5f6c; 0x005fb348
                     (&g_0x0063aeb0)[BagIndex * 2]);
        WritePrivateProfileStringA("BagPositions", key, value, (const char*)".\\eqclient.ini");   // 0x005fea98; 0x005fb6d8
        sprintf(key, "Bag_%d_Y", BagIndex);  // 0x005c5f6c; 0x005fea80
        sprintf(value, (const char*)"%d",  // 0x005c5f6c; 0x005fb348
                     (&g_0x0063aeb0)[BagIndex * 2 + 1]);
        WritePrivateProfileStringA("BagPositions", key, value, (const char*)".\\eqclient.ini");   // 0x005fea98; 0x005fb6d8
    }

    if ((int)Container != 0) {
        EQ_HSlider2* h2 = g_pHSlider2;
        if (h2 != 0 && h2->Active != 0) {
            h2->Deactivate();
        }
        EQ_HSlider* h1 = g_pHSlider;
        if (h1 != 0 && h1->Active != 0) {
            h1->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
        int soundId = 0x91;
        unsigned char b = Container->Combine;
        if (b >= 6 && ((b <= 7 || b == 10 || b == 0xf) ||
                       (0x11 < b && (b <= 0x14 || b == 0x16)))) {
            soundId = 0x85;
        }
        g_pEqSoundManager->WavePlay(soundId, 0); // 0x004d518b
        Container->Close();   // Close 0x004cd7c5

        if (g_pEQMain->WorldContainer != 0 &&
            (int)g_pEQMain->WorldContainer == (int)Container) {
            chestMsg.id = g_pSelf->SpawnId;
            chestMsg.sernbr = g_pEQMain->WorldContainerId;
            chestMsg.status = 0;
            send_message((int)&g_world, OP_ClickObjectAction, &chestMsg, sizeof(chestMsg), 1);   // 0x0054e51a
            int t = (int)g_pEQMain->WorldContainer;
            if (t != 0) {
                ((EQ_Container*)t)->~EQ_Container();   // ~EQ_Container 0x004cd789
                ::operator delete((void*)t);  // 0x005c63b3
            }
            g_pEQMain->WorldContainer = 0;
            g_pEQMain->WorldContainerId = 0;
            if (g_WaitingForNPC != 1) {
                errorPacket.msg = 8;
                errorPacket.oldNum = 0xfffffffc;
                errorPacket.newNum = 0xfffffffc;
                send_message((int)&g_world, OP_ClientError, &errorPacket, sizeof(errorPacket), 1);   // 0x0054e51a
            }
            g_WaitingForNPC = 0;
        }
    }

    IsMoving = 0;
    NeedsRedraw = 0;
    g_pEQMain->NeedsRedraw = 1;
    ((EQ_Overlay*)(this))->EQ_Overlay::Deactivate(); // 0x0046a4f9
}
