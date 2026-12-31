#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "Packets.h"   // the message records this file sends
#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x005439c2 CEverQuest::SendLightInfo

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

#pragma pack(push, 1)
#pragma pack(pop)


#pragma optimize("y", off)
#include "CEverQuest.h"
void CEverQuest::SendLightInfo(EQPlayer* unused, unsigned char lightValue)   // 0x005439c2
{
    spawnAppearance pkt;   // message 0x40F5 (0x005439c2)
    pkt.type = 5;
    pkt.spawn_id = (short)g_pSelf->SpawnId;
    pkt.value = lightValue;
    if (!passed_solo && !passed_tutorial) {
        send_message((int)&g_world, OP_SpawnAppearance, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    }
}
#pragma optimize("y", on)
