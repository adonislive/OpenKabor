#include <stdlib.h>  // atexit (the real C runtime header)
void CActionsWnd_AtexitDestructor();   // the definer's declaration (?CActionsWnd_AtexitDestructor@@YAXXZ, 0x00403bb8)
// 0x00403bac
void CActionsWnd_RegisterAtexit() { atexit(CActionsWnd_AtexitDestructor); }  // 0x00403bb8; 0x00403bac; 0x005c660c
