#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CInvSlotWnd_AtexitDestructor();   // 0x005a80b0
void CInvSlotWnd_RegisterAtexit()   // 0x005a80a0
{
    atexit(CInvSlotWnd_AtexitDestructor);  // 0x005c660c; 0x005a80b0
}
