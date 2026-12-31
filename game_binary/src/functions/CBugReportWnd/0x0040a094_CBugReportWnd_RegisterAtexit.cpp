#include <stdlib.h>  // atexit (the real C runtime header)
void CBugReportWnd_AtexitDestructor();   // the definer's declaration (?CBugReportWnd_AtexitDestructor@@YAXXZ, 0x0040a0a0)
// 0x0040a094
void CBugReportWnd_RegisterAtexit() { atexit(CBugReportWnd_AtexitDestructor); }  // 0x0040a0a0; 0x0040a094; 0x005c660c
