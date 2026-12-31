#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // Inspect_Struct, message 0x40B5 out
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x0054390e CEverQuest::doInspect
extern "C" {
    void send_message(int, int, void*, int, int);                     // 0x0054e51a; send_message
}

#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CEverQuest::doInspect(EQPlayer* entity)   // 0x0054390e
{
    if (!entity) return;
    if ((char)entity->Type) return;
    float dist = g_pDisplay->PlayerDistance(entity, g_pControlledPlayer, 1.0f); // 0x004b1f80
    if (dist < 20.0f) {   // 0x005e3840
        Inspect_Struct inspect;   // message 0x40B5: ask to inspect this player
        inspect.TargetID = (short)entity->SpawnId;
        inspect.PlayerID = (short)g_pSelf->SpawnId;
        send_message((int)&g_world, OP_InspectRequest, &inspect, sizeof(inspect), 1);   // 0x0054e51a
    } else {
        char buf[512];
        build_token_string_PARAM(buf, (int)(STR_IS_TOO_FAR_AWAY_TO_INSPECT_DOINSPECT), entity->Name, 0, 0, 0, 0, 0, 0, 0, 0);
        dsp_chat(buf);
    }
}
#pragma optimize("y", on)
