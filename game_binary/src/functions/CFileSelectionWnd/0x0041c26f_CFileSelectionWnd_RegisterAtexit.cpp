#include <stdlib.h>  // atexit (the real C runtime header)
void CFileSelectionWnd_AtexitDestructor();   // the definer's declaration (?CFileSelectionWnd_AtexitDestructor@@YAXXZ, 0x0041c27b)
// 0x0041c26f
void CFileSelectionWnd_RegisterAtexit() { atexit(CFileSelectionWnd_AtexitDestructor); }  // 0x0041c27b; 0x0041c26f; 0x005c660c
