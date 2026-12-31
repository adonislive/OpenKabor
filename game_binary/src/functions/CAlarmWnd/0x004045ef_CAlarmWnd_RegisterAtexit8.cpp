#include <stdlib.h>  // atexit (the real C runtime header)
void CAlarmWnd_AtexitDestructor8();   // the definer's declaration (?CAlarmWnd_AtexitDestructor8@@YAXXZ, 0x004045fb)
// 0x004045ef
void CAlarmWnd_RegisterAtexit8() { atexit(CAlarmWnd_AtexitDestructor8); }  // 0x004045fb; 0x004045ef; 0x005c660c
