#include <stdlib.h>  // atexit (the real C runtime header)
void CExploreModeWnd_AtexitDestructor();   // the definer's declaration (?CExploreModeWnd_AtexitDestructor@@YAXXZ, 0x00419e83)
// 0x00419e77
void CExploreModeWnd_RegisterAtexit() { atexit(CExploreModeWnd_AtexitDestructor); }  // 0x00419e83; 0x00419e77; 0x005c660c
