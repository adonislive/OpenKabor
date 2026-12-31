#include <stdlib.h>  // atexit (the real C runtime header)
void CInspectWnd_AtexitDestructor();   // the definer's declaration (?CInspectWnd_AtexitDestructor@@YAXXZ, 0x00421285)
// 0x00421279
void CInspectWnd_RegisterAtexit() { atexit(CInspectWnd_AtexitDestructor); }  // 0x00421285; 0x00421279; 0x005c660c
