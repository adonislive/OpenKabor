// 0x004c0a0f EQ_Character_MakeMeVisible

extern "C" void __cdecl send_message(int*, int, char*, int, int);  // 0x0054e51a; send_message/OpCode



#include "CEverQuest.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQ_Character.h"

#pragma optimize("y", off)
#include "CDisplay.h"
#include "EQPlayer.h"
#include "Packets.h"   // spawnAppearance, message 0x40F5 out
#include "EQPMInfo.h"
// 0x004c0a0f
void EQ_Character::MakeMeVisible(int notifyClient)
{
    if (SpawnInfo) {
        if (notifyClient && SpawnInfo->ActorInfo) {
            SpawnInfo->ActorInfo->Unknown18E = 0;
        }
        unsigned char* spellEffect = &SpawnInfo->VisibilityState;
        if (*spellEffect != 0) {
            *spellEffect = 0;
            short slot;
            _GAMEBUFFINFO* affect;

            affect = GetPCSpellAffect(0xc, &slot);
            RemovePCAffect((int)(affect));
            if (slot != -1)
                NotifyPCAffectChange(slot, 1);

            affect = GetPCSpellAffect(0x1c, &slot);
            RemovePCAffect((int)(affect));
            if (slot != -1)
                NotifyPCAffectChange(slot, 1);

            affect = GetPCSpellAffect(0x1d, &slot);
            RemovePCAffect((int)(affect));
            if (slot != -1)
                NotifyPCAffectChange(slot, 1);

            EQPlayer* spawn = SpawnInfo;
            spawnAppearance pkt;   // message 0x40F5: type 3, this player's visibility
            pkt.spawn_id = (short)spawn->SpawnId;
            pkt.type = 3;
            pkt.value = (int)spawn->VisibilityState;
            send_message((int*)&g_world, OP_SpawnAppearance, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
            g_pEverQuest->CancelSneakHide(); // 0x00537dc9
            g_pDisplay->UpdatePlayerVisibility(SpawnInfo); // 0x004af894
        }
    }
}
#pragma optimize("y", on)
