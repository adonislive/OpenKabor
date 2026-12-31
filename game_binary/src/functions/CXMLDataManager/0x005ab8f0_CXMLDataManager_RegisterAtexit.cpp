#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CXMLDataManager_AtexitDestructor();   // the definer's declaration (?CXMLDataManager_AtexitDestructor@@YAXXZ, 0x005ab900)
// 0x005ab8f0
void CXMLDataManager_RegisterAtexit() { atexit(CXMLDataManager_AtexitDestructor); }  // 0x005ab900; 0x005ab8f0; 0x005c660c
