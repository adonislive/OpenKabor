#include <stdlib.h>  // atexit (the real C runtime header)
void CAlarmWnd_AtexitDestructor5();   // the definer's declaration (?CAlarmWnd_AtexitDestructor5@@YAXXZ, 0x0040453b)
// 0x0040452f
void CAlarmWnd_RegisterAtexit5() { atexit(CAlarmWnd_AtexitDestructor5); }  // 0x0040453b; 0x0040452f; 0x005c660c
