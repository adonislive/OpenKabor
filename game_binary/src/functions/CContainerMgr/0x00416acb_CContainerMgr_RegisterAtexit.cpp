#include <stdlib.h>  // atexit (the real C runtime header)
void CContainerMgr_AtexitDestructor();   // the definer's declaration (?CContainerMgr_AtexitDestructor@@YAXXZ, 0x00416ad7)
// 0x00416acb
void CContainerMgr_RegisterAtexit() { atexit(CContainerMgr_AtexitDestructor); }  // 0x00416ad7; 0x00416acb; 0x005c660c
