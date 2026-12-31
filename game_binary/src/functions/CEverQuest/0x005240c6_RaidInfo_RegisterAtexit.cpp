#include <stdlib.h>  // atexit (the real C runtime header)
void RaidInfo_AtexitDestructor();   // the definer's declaration (?RaidInfo_AtexitDestructor@@YAXXZ, 0x005240d2)
// 0x005240c6 RaidInfo_RegisterAtexit
// The old file name was SendCommand_push_call.
void RaidInfo_RegisterAtexit() { atexit(RaidInfo_AtexitDestructor); }  // 0x005240d2; 0x005240c6; 0x005c660c
