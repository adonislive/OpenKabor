// The same code as eqgame 0x00564d60 (functions/PackFS/0x00564d60_PackFileSystemList_RegisterAtexit.cpp).
#include <stdlib.h>  // atexit (the real C runtime header)
extern "C" void PackFileSystemList_AtexitDestructor();   // 0x10082400
// 0x100823f0 PackFileSystemList_RegisterAtexit: has the list's destructor called when the DLL is unloaded.
void PackFileSystemList_RegisterAtexit() { atexit(PackFileSystemList_AtexitDestructor); }  // 0x100823f0
