// 0x00520059 EQPlayer_SetArmorTint
#include "EQPlayer.h"
void EQPlayer::SetArmorTint(int slot, unsigned long value)   // 0x00520059
{
    if (slot < 0 || slot > 8) return;
    EquipmentMaterialColor[slot] = value;
}
