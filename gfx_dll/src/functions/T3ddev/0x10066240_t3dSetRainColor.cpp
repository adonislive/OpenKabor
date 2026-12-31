/* 0x10066240 t3dSetRainColor: sets the color of the rain from now on: type 1 is red, any other gray. Gives 1. t3dDeferPoint 0x10065e60 and
   t3dDeferLine1 0x10066280 use it. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dSetRainColor(int type)
{
    switch (type) {
    case 1:
        rainRed = 180;
        rainGreen = 1;
        rainBlue = 1;
        break;
    default:
        rainRed = 96;
        rainGreen = 96;
        rainBlue = 96;
        break;
    }
    return 1;
}
