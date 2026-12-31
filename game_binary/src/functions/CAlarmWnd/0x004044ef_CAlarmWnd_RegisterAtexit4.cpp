#include <stdlib.h>  // atexit (the real C runtime header)
void CAlarmWnd_AtexitDestructor4();   // the definer's declaration (?CAlarmWnd_AtexitDestructor4@@YAXXZ, 0x004044fb)
// 0x004044ef
void CAlarmWnd_RegisterAtexit4() { atexit(CAlarmWnd_AtexitDestructor4); }  // 0x004044fb; 0x004044ef; 0x005c660c
