#include <stdlib.h>  // atexit (the real C runtime header)
void CAlarmWnd_AtexitDestructor2();   // the definer's declaration (?CAlarmWnd_AtexitDestructor2@@YAXXZ, 0x0040447b)
// 0x0040446f
void CAlarmWnd_RegisterAtexit2() { atexit(CAlarmWnd_AtexitDestructor2); }  // 0x0040447b; 0x0040446f; 0x005c660c
