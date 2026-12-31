#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
// 0x004c0b2b EQ_Character_UpdateMyVisibleStatus

extern "C" void __cdecl send_message(int*, int, char*, int, int);  // 0x0054e51a; send_message/OpCode
extern "C" char g_0x00798780;   // PlayerisHidingBoolean


#include "EQ_Character.h"

#pragma optimize("y", off)
#include "CDisplay.h"
#include "EQPlayer.h"
#include "Packets.h"   // spawnAppearance, message 0x40F5 out
// 0x004c0b2b
void EQ_Character::UpdateMyVisibleStatus()
{
    int zero = 0;
    if (SpawnInfo) {
        unsigned char prevVis = SpawnInfo->VisibilityState;
        SpawnInfo->VisibilityState = 0;
        unsigned char light = Class;
        if (light < 0x10 || light > 0x20) {
            if (g_0x00798780 != 0)
                SpawnInfo->VisibilityState = 1;
            if (SpawnInfo->VisibilityState == 0) {
                if (TotalSpellAffects(0xc, 1, (short*)(zero)) > 0)
                    SpawnInfo->VisibilityState = 1;
                else if (TotalSpellAffects(0x1c, 1, (short*)(zero)) > 0)
                    SpawnInfo->VisibilityState = 3;
                else if (TotalSpellAffects(0x1d, 1, (short*)(zero)) > 0)
                    SpawnInfo->VisibilityState = 2;
            }
            if (SpawnInfo->VisibilityState != prevVis) {
                unsigned char* pv = &SpawnInfo->VisibilityState;
                spawnAppearance pkt;   // message 0x40F5: type 3, this player's visibility
                pkt.spawn_id = (short)SpawnInfo->SpawnId;
                pkt.type = 3;
                pkt.value = (int)*pv;
                if (*pv != 1) {
                    short slot;
                    _GAMEBUFFINFO* affect = g_pCharInfo->GetPCSpellAffect(0xc, &slot);
                    g_pCharInfo->RemovePCAffect((int)(affect));
                    if (slot != -1)
                        NotifyPCAffectChange(slot, 1);
                }
                if (SpawnInfo->VisibilityState != 3) {
                    short slot;
                    _GAMEBUFFINFO* affect = g_pCharInfo->GetPCSpellAffect(0x1c, &slot);
                    g_pCharInfo->RemovePCAffect((int)(affect));
                    if (slot != -1)
                        NotifyPCAffectChange(slot, 1);
                }
                if (SpawnInfo->VisibilityState != 2) {
                    short slot;
                    _GAMEBUFFINFO* affect = g_pCharInfo->GetPCSpellAffect(0x1d, &slot);
                    g_pCharInfo->RemovePCAffect((int)(affect));
                    if (slot != -1)
                        NotifyPCAffectChange(slot, 1);
                }
                send_message((int*)&g_world, OP_SpawnAppearance, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
            }
            g_pDisplay->UpdatePlayerVisibility(SpawnInfo); // 0x004af894
        }
    }
}
#pragma optimize("y", on)
