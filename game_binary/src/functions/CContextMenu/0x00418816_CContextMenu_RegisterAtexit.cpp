#include <stdlib.h>  // atexit (the real C runtime header)
void CContextMenu_AtexitDestructor();   // the definer's declaration (?CContextMenu_AtexitDestructor@@YAXXZ, 0x00418822)
// 0x00418816
void CContextMenu_RegisterAtexit() { atexit(CContextMenu_AtexitDestructor); }  // 0x00418822; 0x00418816; 0x005c660c
