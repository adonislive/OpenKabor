#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQ_PC.h"

// 0x005376af CEverQuest::ToggleAutoSplit
#include "EQ_Main.h"
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

#pragma pack(push, 1)
#pragma pack(pop)


#pragma optimize("y", off)
#include "CEverQuest.h"
void CEverQuest::ToggleAutoSplit()   // 0x005376af
{
    spawnAppearance pkt;   // message 0x40F5 (0x005376af)
    pkt.type = 0x1c;
    pkt.spawn_id = (short)g_pSelf->SpawnId;
    pkt.value = g_pCharInfo->IsAutoSplitEnabled;
    send_message((int)&g_world, OP_SpawnAppearance, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    if (g_pEQMain) {
        g_pEQMain->NeedsRedraw = 1;
    }
}
#pragma optimize("y", on)
