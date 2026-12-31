#include <stdlib.h>  // atexit (the real C runtime header)
void CColorPickerWnd_AtexitDestructor();   // the definer's declaration (?CColorPickerWnd_AtexitDestructor@@YAXXZ, 0x00415544)
// 0x00415538
void CColorPickerWnd_RegisterAtexit() { atexit(CColorPickerWnd_AtexitDestructor); }  // 0x00415544; 0x00415538; 0x005c660c
