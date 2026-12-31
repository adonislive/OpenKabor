// 0x00520020 EQPlayer_GetArmorType
#include "EQPlayer.h"
int EQPlayer::GetArmorType(int slot)   // 0x00520020
{
    if (slot < 0 || slot > 8) return 0;
    return EquipmentMaterialType[slot];
}
