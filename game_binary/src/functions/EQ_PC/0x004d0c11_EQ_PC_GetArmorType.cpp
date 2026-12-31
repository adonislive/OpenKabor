// 0x004d0c11 EQ_PC_GetArmorType
#include "EQ_PC.h"
// 0x004d0c11
int EQ_PC::GetArmorType(int slot) {
    if (slot < 0) return 0;
    if (slot > 0x15) return 0;
    int ret;
    if (slot <= 8 && ArmorType[slot] <= 0) {
        ret = (int)Unknown00AF[slot];
        ArmorType[slot] = ret;
    } else {
        ret = ArmorType[slot];
        if (slot < 9)
            Unknown00AF[slot] = 0;
    }
    return ret;
}
