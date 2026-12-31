#include <stdlib.h>  // atexit (the real C runtime header)
void CAlarmWnd_AtexitDestructor6();   // the definer's declaration (?CAlarmWnd_AtexitDestructor6@@YAXXZ, 0x0040457b)
// 0x0040456f
void CAlarmWnd_RegisterAtexit6() { atexit(CAlarmWnd_AtexitDestructor6); }  // 0x0040457b; 0x0040456f; 0x005c660c
