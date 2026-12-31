#include <stdlib.h>  // atexit (the real C runtime header)
void CPetInfoWnd_AtexitDestructor();   // the definer's declaration (?CPetInfoWnd_AtexitDestructor@@YAXXZ, 0x0042d1c0)
// 0x0042d1b4
void CPetInfoWnd_RegisterAtexit() { atexit(CPetInfoWnd_AtexitDestructor); }  // 0x0042d1c0; 0x0042d1b4; 0x005c660c
