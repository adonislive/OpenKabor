// 0x004a9e55 CDisplay_UpdateItemSlot

#include "CDisplay.h"
// 0x004a9e55
void CDisplay::UpdateItemSlot(EQPlayer* entity, int slotId, int itemName) {
    UpdateItemSlot(entity, slotId, (char*)(itemName), 0);
}
