#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CCheckBoxWnd_sm_bdtCheck_AtexitDestructor();   // the definer's declaration (?CCheckBoxWnd_sm_bdtCheck_AtexitDestructor@@YAXXZ, 0x005c2f90)
// 0x005c2f80
void CCheckBoxWnd_sm_bdtCheck_RegisterAtexit() { atexit(CCheckBoxWnd_sm_bdtCheck_AtexitDestructor); }  // 0x005c2f90; 0x005c2f80; 0x005c660c
