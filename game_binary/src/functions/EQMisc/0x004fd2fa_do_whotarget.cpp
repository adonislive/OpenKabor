#include "EQPlayer.h"

// 0x004fd2fa /whotarget
extern "C" void __cdecl do_who(EQPlayer*, char*);   // 0x004f491e

class EQPlayer;   // Mac / PPC parameter type of do_whotarget
// 0x004fd2fa
void do_whotarget(EQPlayer* entity, char*)
{
    if (g_pTarget) {
        do_who(entity, g_pTarget->Name);   // 0x004f491e
    }
}
