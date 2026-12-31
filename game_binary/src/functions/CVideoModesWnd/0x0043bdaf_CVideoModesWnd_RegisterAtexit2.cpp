// Not CVideoModesWnd's chain: a source file of its own with no code left in our binary (its object 0x0063ae90 comes after
// CVideoModesWnd's data and before EQ_3DView's 0x0063aea4; no source names the file), so it keeps the nearest named file's name.
#include <stdlib.h>  // atexit (the real C runtime header)
void CVideoModesWnd_AtexitDestructor2();   // the definer's declaration (?CVideoModesWnd_AtexitDestructor2@@YAXXZ, 0x0043bdbb)
// 0x0043bdaf
void CVideoModesWnd_RegisterAtexit2() { atexit(CVideoModesWnd_AtexitDestructor2); }  // 0x0043bdbb; 0x0043bdaf; 0x005c660c
