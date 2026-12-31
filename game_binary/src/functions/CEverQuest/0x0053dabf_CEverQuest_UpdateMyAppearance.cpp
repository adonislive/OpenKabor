#include "EQ_Item.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "Packets.h"   // WearChange_Struct, message 0x4092 out
// 0x0053dabf CEverQuest_UpdateMyAppearance (Mac, PPC, MMOBUGS EQClasses.h:1828; our earlier name UpdatePlayerAppearance):
// the local player's (g_pSelf's) face and armor
extern "C" {
    void send_message(int, int, void*, int, int);   // 0x0054e51a
int __cdecl GetTextureSlot(int);       // 0x004f0c1f; GetTextureSlot
}


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "CDisplay.h"
void CEverQuest::UpdateMyAppearance()   // 0x0053dabf
{
    EQPlayer* self = g_pSelf;
    if (self->Texture != 0xff) return;
    EQ_PC* charInfo = g_pCharInfo;
    int zero = 0;
    self->Face = charInfo->Face;
    self = g_pSelf;
    g_pDisplay->SwapFace(self, (unsigned char)(self)->Face, zero); // 0x004a0e67
    self = g_pSelf;
    WearChange_Struct pkt;   // message 0x4092: wear slot 9 (the face) shows this face
    pkt.spawn_id = (short)(self)->SpawnId;
    pkt.wear_slot_id = 9;
    pkt.material = (unsigned char)(self)->Face;
    pkt.color = zero;
    send_message((int)&g_world, OP_WearChange, &pkt, sizeof(pkt), 1);   // 0x0054e51a
    int i = 0;
    do {
        charInfo = g_pCharInfo;
        EQ_Item* item = charInfo->Inventory[i];
        if ((int)item == zero) {
            short armorSlot;
            switch (i) {
            case 2: armorSlot = 0; break;
            case 7: armorSlot = 2; break;
            case 9: case 10: armorSlot = 3; break;
            case 12: armorSlot = 4; break;
            case 17: armorSlot = 1; break;
            case 18: armorSlot = 5; break;
            case 19: armorSlot = 6; break;
            default: goto next_slot;
            }
            g_pDisplay->HandleMaterialEx(g_pSelf, armorSlot, zero, g_pSelf->GetArmorType(armorSlot), zero, zero); // 0x00520020 ; 0x004a2a7a
        } else if (i == 0xd || i == 0xe) {
            g_pDisplay->UpdateItemSlot(g_pSelf, GetTextureSlot(i), (int)item->IDFile); // 0x004f0c1f; 0x004a9e55
        } else {
            g_pDisplay->HandleMaterial(charInfo, i, (EQ_Equipment*)item, (EQ_Equipment*)zero); // 0x004a28b0
        }
    next_slot:
        i++;
    } while (i < 0x16);
}
#pragma optimize("y", on)
