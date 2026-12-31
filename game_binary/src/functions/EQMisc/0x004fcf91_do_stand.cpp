// 0x004fcf91 /stand
#include "EQPlayer.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb
class EQPlayer;   // Mac / PPC parameter type of do_stand
// 0x004fcf91
void do_stand(EQPlayer* entity, char* unused) 
{
    if (allowslashcommand()) { entity->ChangeStance(0x64); }
} // 0x0050be3c
