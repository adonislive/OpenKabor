#include <stdlib.h>  // atexit (the real C runtime header)
void CPetitionQWnd_AtexitDestructor();   // the definer's declaration (?CPetitionQWnd_AtexitDestructor@@YAXXZ, 0x0042e76f)
// 0x0042e763
void CPetitionQWnd_RegisterAtexit() { atexit(CPetitionQWnd_AtexitDestructor); }  // 0x0042e76f; 0x0042e763; 0x005c660c
