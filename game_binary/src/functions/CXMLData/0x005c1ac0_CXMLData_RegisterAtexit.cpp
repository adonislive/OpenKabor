#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CXMLData_AtexitDestructor();   // the definer's declaration (?CXMLData_AtexitDestructor@@YAXXZ, 0x005c1ad0)
// 0x005c1ac0
void CXMLData_RegisterAtexit() { atexit(CXMLData_AtexitDestructor); }  // 0x005c1ad0; 0x005c1ac0; 0x005c660c
