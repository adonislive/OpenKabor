#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x0047f279 EQ_Main_ClearLoot
extern "C" void __cdecl send_message(int*, int, char*, int, int);   // 0x0054e51a
#include "EQ_Main.h"
void EQ_Main::ClearLoot()   // 0x0047f279
{
    LootReady = 0;
    if(!g_pCorpse) return;
    if(LootCloseSent) return;
    LootCloseSent = 1;
    EQPlayer* corpse = g_pCorpse;
    send_message((int*)&g_world, OP_EndLootRequest, (char*)&corpse->SpawnId, 2, 1);   // 0x0054e51a
}
