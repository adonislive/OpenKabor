#include <stdlib.h>  // atexit (the real C runtime header)
void CAlarmWnd_AtexitDestructor3();   // the definer's declaration (?CAlarmWnd_AtexitDestructor3@@YAXXZ, 0x004044bb)
// 0x004044af
void CAlarmWnd_RegisterAtexit3() { atexit(CAlarmWnd_AtexitDestructor3); }  // 0x004044bb; 0x004044af; 0x005c660c
