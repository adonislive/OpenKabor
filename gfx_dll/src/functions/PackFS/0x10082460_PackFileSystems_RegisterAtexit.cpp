// The same code as eqgame 0x00564dd0 (functions/PackFS/0x00564dd0_PackFileSystems_RegisterAtexit.cpp).
#include <stdlib.h>  // atexit (the real C runtime header)
void PackFileSystems_AtexitDestructor();   // 0x10082470
// 0x10082460 PackFileSystems_RegisterAtexit: has the map's destructor called when the DLL is unloaded.
void PackFileSystems_RegisterAtexit() { atexit(PackFileSystems_AtexitDestructor); }  // 0x10082460
