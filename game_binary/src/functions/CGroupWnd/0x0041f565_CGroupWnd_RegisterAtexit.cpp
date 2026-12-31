#include <stdlib.h>  // atexit (the real C runtime header)
void CGroupWnd_AtexitDestructor();   // the definer's declaration (?CGroupWnd_AtexitDestructor@@YAXXZ, 0x0041f571)
// 0x0041f565
void CGroupWnd_RegisterAtexit() { atexit(CGroupWnd_AtexitDestructor); }  // 0x0041f571; 0x0041f565; 0x005c660c
