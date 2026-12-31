// 0x0052003c EQPlayer_SetArmorType
#include "EQPlayer.h"
void EQPlayer::SetArmorType(int slot, int value)   // 0x0052003c
{
    if (slot < 0 || slot > 8) return;
    EquipmentMaterialType[slot] = (unsigned short)value;
}
