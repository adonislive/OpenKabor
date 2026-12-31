#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CXMLSOMAllocLock_AtexitDestructor();   // the definer's declaration (?CXMLSOMAllocLock_AtexitDestructor@@YAXXZ, 0x00591a50)
// 0x00591a40 CXMLSOMAllocLock_RegisterAtexit
void CXMLSOMAllocLock_RegisterAtexit() { atexit(CXMLSOMAllocLock_AtexitDestructor); }  // 0x00591a40; 0x00591a50; 0x005c660c
