#include <stdlib.h>  // atexit (the real C runtime header)
void CTrainWnd_AtexitDestructor();   // the definer's declaration (?CTrainWnd_AtexitDestructor@@YAXXZ, 0x0043b18e)
// 0x0043b182
void CTrainWnd_RegisterAtexit() { atexit(CTrainWnd_AtexitDestructor); }  // 0x0043b18e; 0x0043b182; 0x005c660c
