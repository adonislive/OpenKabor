#include <stdlib.h>  // atexit (the real C runtime header)
void CInvSlotMgr_AtexitDestructor();   // the definer's declaration (?CInvSlotMgr_AtexitDestructor@@YAXXZ, 0x00423327)
// 0x0042331b
void CInvSlotMgr_RegisterAtexit() { atexit(CInvSlotMgr_AtexitDestructor); }  // 0x00423327; 0x0042331b; 0x005c660c
