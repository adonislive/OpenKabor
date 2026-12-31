#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void DefaultWindowDrawTemplate_AtexitDestructor();   // the definer's declaration (?DefaultWindowDrawTemplate_AtexitDestructor@@YAXXZ, 0x00570bf0)
// 0x00570be0 DefaultWindowDrawTemplate_RegisterAtexit: registers DefaultWindowDrawTemplate_AtexitDestructor 0x00570bf0 with atexit 0x005c660c
void DefaultWindowDrawTemplate_RegisterAtexit() { atexit(DefaultWindowDrawTemplate_AtexitDestructor); }  // 0x00570bf0; 0x00570be0; 0x005c660c
