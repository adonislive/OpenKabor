// 0x004af5a1 CDisplay_GetIntensity
#include "CDisplay.h"
// 0x004af5a1
char CDisplay::GetIntensity(unsigned char lightType) {
    switch (lightType) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: case 9: return 3;
    case 12: case 14: return 4;
    case 13: case 15: return 5;
    case 4: return 6;
    case 5: case 10: return 7;
    case 6: return 8;
    case 7: case 11: return 9;
    case 8: return 10;
    default: return 0;
    }
}
