#include <stdlib.h>  // atexit (the real C runtime header)
void CAlarmWnd_AtexitDestructor7();   // the definer's declaration (?CAlarmWnd_AtexitDestructor7@@YAXXZ, 0x004045bb)
// 0x004045af
void CAlarmWnd_RegisterAtexit7() { atexit(CAlarmWnd_AtexitDestructor7); }  // 0x004045bb; 0x004045af; 0x005c660c
