#include <stdlib.h>  // atexit (the real C runtime header)
void CInvSlot_AtexitDestructor();   // the definer's declaration (?CInvSlot_AtexitDestructor@@YAXXZ, 0x00422a1f)
// 0x00422a13
void CInvSlot_RegisterAtexit() { atexit(CInvSlot_AtexitDestructor); }  // 0x00422a1f; 0x00422a13; 0x005c660c
