#include <stdlib.h>  // atexit (the real C runtime header)
void CTrackingWnd_AtexitDestructor();   // the definer's declaration (?CTrackingWnd_AtexitDestructor@@YAXXZ, 0x004390d0)
// 0x004390c4
void CTrackingWnd_RegisterAtexit() { atexit(CTrackingWnd_AtexitDestructor); }  // 0x004390d0; 0x004390c4; 0x005c660c
