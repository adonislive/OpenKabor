#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CCheckBoxWnd_sm_bdtRadio_AtexitDestructor();   // the definer's declaration (?CCheckBoxWnd_sm_bdtRadio_AtexitDestructor@@YAXXZ, 0x005c2fe0)
// 0x005c2fd0
void CCheckBoxWnd_sm_bdtRadio_RegisterAtexit() { atexit(CCheckBoxWnd_sm_bdtRadio_AtexitDestructor); }  // 0x005c2fe0; 0x005c2fd0; 0x005c660c
