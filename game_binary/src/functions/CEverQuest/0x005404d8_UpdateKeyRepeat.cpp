#include "CDisplay.h"
extern int g_0x007cf294; // 0x007cf294: key repeat, the game time (ms) of the next repeat
extern int g_0x007cf298; // 0x007cf298: key repeat, the delay (ms): 500 before the first repeat, then 10

// 0x005404d8 UpdateKeyRepeat (PPC UpdateKeyRepeat__Fv, in this slot; Mac has no such name; our earlier name ToggleAutoAttack,
// which it does not do): it sets the held key's repeat delay and, once the next repeat time has passed, moves it on


void __cdecl UpdateKeyRepeat()   // 0x005404d8
{
    int old = g_0x007cf298;
    int val = old ? 10 : 500;
    g_0x007cf298 = val;
    unsigned int now = g_pDisplay->GameTimeMs;
    if (now > (unsigned int)g_0x007cf294) {
        g_0x007cf294 = now + val;
    }
}
