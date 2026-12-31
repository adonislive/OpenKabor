// 0x004aa22c CDisplay_GetItemType

#include "CDisplay.h"
// 0x004aa22c
int CDisplay::GetItemType(int itemTypeId) {
    int cat = 1;
    switch (itemTypeId) {
    case 1: case 2: case 3: case 5: case 7: case 9:
    case 0x10: case 0x11: case 0x13: case 0x14:
    case 0x17: case 0x18: case 0x19: case 0x1e:
    case 0x22: case 0x23: case 0x25:
    case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2b: case 0x2c:
    case 0x32: case 0x33: case 0x35:
    case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3e:
        cat = 2;
        break;
    case 4:
        cat = 4;
        break;
    case 0x3d:
        cat = 5;
        break;
    default:
        if (itemTypeId < 1)
            cat = 0;
        else if (itemTypeId >= 200 && itemTypeId <= 0x12c)
            cat = 3;
        break;
    }
    return cat;
}
