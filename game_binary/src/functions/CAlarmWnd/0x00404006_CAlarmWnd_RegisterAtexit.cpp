#include <stdlib.h>  // atexit (the real C runtime header)
void CAlarmWnd_AtexitDestructor();   // the definer's declaration (?CAlarmWnd_AtexitDestructor@@YAXXZ, 0x00404012)
// 0x00404006
void CAlarmWnd_RegisterAtexit() { atexit(CAlarmWnd_AtexitDestructor); }  // 0x00404012; 0x00404006; 0x005c660c
