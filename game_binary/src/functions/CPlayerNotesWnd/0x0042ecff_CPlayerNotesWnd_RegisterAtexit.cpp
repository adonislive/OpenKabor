#include <stdlib.h>  // atexit (the real C runtime header)
void CPlayerNotesWnd_AtexitDestructor();   // the definer's declaration (?CPlayerNotesWnd_AtexitDestructor@@YAXXZ, 0x0042ed0b)
// 0x0042ecff
void CPlayerNotesWnd_RegisterAtexit() { atexit(CPlayerNotesWnd_AtexitDestructor); }  // 0x0042ed0b; 0x0042ecff; 0x005c660c
