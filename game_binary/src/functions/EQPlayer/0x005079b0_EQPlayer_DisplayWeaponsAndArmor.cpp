#include <stdio.h>  // sprintf (the real C runtime header)


#include "EQPlayer.h"

#pragma optimize("y", off)
#include "CDisplay.h"
#include "EQPMInfo.h"
void EQPlayer::DisplayWeaponsAndArmor()   // 0x005079b0
{
    int slotIndex = 0;
    unsigned int *materialColorPtr;
    int armorType;
    char buf[8];

    if ((int)ActorInfo->ModelInfo == slotIndex) {
        return;
    }

    if (Texture == 0xff) {
        materialColorPtr = &EquipmentMaterialColor[0];
        do {
            g_pDisplay->HandleMaterialEx(this, slotIndex, GetArmorType(slotIndex), 0, *materialColorPtr, 1); // 0x00520020 ; 0x004a2a7a
            slotIndex++;
            materialColorPtr++;
        } while (slotIndex <= 6);
        g_pDisplay->SwapFace(this, (unsigned int)Face, 0); // 0x004a0e67
    } else {
        g_pDisplay->SwapHead(this, GetArmorType(slotIndex), slotIndex, EquipmentMaterialColor[0], 1); // 0x00520020 ; 0x004a1735
        g_pDisplay->SwapNPCMaterials(this); // 0x0049f248
        if (Face > 0) {
            g_pDisplay->SwapFace(this, (unsigned int)Face, 0); // 0x004a0e67
        }
    }

skip_face:
    armorType = GetArmorType(7); // 0x00520020
    if (armorType != 0) {
        sprintf(buf, "IT%u", GetArmorType(7));  // 0x005c5f6c; 0x00520020; 0x006095f0
        g_pDisplay->UpdateItemSlot(this, 7, buf, 1); // 0x004a9eb3
    }
    armorType = GetArmorType(8); // 0x00520020
    if (armorType != 0) {
        sprintf(buf, "IT%u", GetArmorType(8));  // 0x005c5f6c; 0x00520020; 0x006095f0
        g_pDisplay->UpdateItemSlot(this, 8, buf, 1); // 0x004a9eb3
    }
}
#pragma optimize("y", on)
