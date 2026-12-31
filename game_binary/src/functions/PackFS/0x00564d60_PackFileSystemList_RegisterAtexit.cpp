#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
extern "C" void PackFileSystemList_AtexitDestructor();   // the definer's declaration (_PackFileSystemList_AtexitDestructor, 0x00564d70, a C name)
// 0x00564d60 PackFileSystemList_RegisterAtexit
void PackFileSystemList_RegisterAtexit() { atexit(PackFileSystemList_AtexitDestructor); }  // 0x00564d70; 0x00564d60; 0x005c660c
