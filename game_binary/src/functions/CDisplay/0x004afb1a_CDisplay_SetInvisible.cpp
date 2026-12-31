class EQPlayer;
// 0x004afb1a CDisplay_SetInvisible

#include "CDisplay.h"
// 0x004afb1a
void CDisplay::SetInvisible(EQPlayer* target, unsigned char unused) {   // unsigned char: Mac, PPC; was int
    UpdatePlayerVisibility(target);
}
