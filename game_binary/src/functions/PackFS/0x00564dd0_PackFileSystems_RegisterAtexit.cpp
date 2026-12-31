#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void PackFileSystems_AtexitDestructor();   // the definer's declaration (?PackFileSystems_AtexitDestructor@@YAXXZ, 0x00564de0)
// 0x00564dd0 PackFileSystems_RegisterAtexit
void PackFileSystems_RegisterAtexit() { atexit(PackFileSystems_AtexitDestructor); }  // 0x00564de0; 0x00564dd0; 0x005c660c
