// 0x004c09b6 EQ_Character_NotifyPCAffectChange - real C++
// Key: nested GetEffect call as memcpy arg for early push scheduling, pragma y off for EBP frame

#include <string.h>  // memcpy (the real C runtime header)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" {
    void send_message(int, int, void*, int, int);   // 0x0054e51a
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
}



#include "EQ_Character.h"
#include "EQPlayer.h"
#include "Packets.h"   // msgChangePCAffect, message 0x4132 out

#pragma optimize("y", off)
// 0x004c09b6
void EQ_Character::NotifyPCAffectChange(int effectId, int changeType)
{
    if (SpawnInfo == 0) return;
    short spawnId = (short)SpawnInfo->SpawnId;
    msgChangePCAffect packet;   // message 0x4132: this buff slot changed
    packet.id = spawnId;
    packet.change_type = changeType;
    memcpy(&packet.affect, GetBuff(effectId), sizeof(packet.affect));  // 0x004c465a; 0x005c6c50
    packet.slot = effectId;
    send_message((int)&g_world, OP_Buff, &packet, sizeof(packet), 1);   // 0x0054e51a
}
#pragma optimize("y", on)
