#include "Account.h"

// 0x10014d10 -- keeps the part of the screen where the control for the state or province goes, to put it back when the control changes
void __cdecl saveStateBackground(int x, int y)
{
    stateField = 0;   // 0x1005e7c4
    stateRollout = 0;   // 0x1005e7b8
    stateX = x;   // 0x1005e264
    stateY = y;   // 0x1005e268
    stateBackground = surface_create(0x14a, 0x12, 0x10);   // 0x1005e260
    surface_blit(stateBackground, 0, 0, screenSurface, x, y, 0x14a, 0x12, 0);   // 0x1005e260, 0x1005e1b0
}
