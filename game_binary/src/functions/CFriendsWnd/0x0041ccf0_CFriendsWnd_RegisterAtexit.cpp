#include <stdlib.h>  // atexit (the real C runtime header)
void CFriendsWnd_AtexitDestructor();   // the definer's declaration (?CFriendsWnd_AtexitDestructor@@YAXXZ, 0x0041ccfc)
// 0x0041ccf0
void CFriendsWnd_RegisterAtexit() { atexit(CFriendsWnd_AtexitDestructor); }  // 0x0041ccfc; 0x0041ccf0; 0x005c660c
