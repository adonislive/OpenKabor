#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CXMLSOMDocumentBase_AtexitDestructor();   // the definer's declaration (?CXMLSOMDocumentBase_AtexitDestructor@@YAXXZ, 0x005934e0)
// 0x005934d0
void CXMLSOMDocumentBase_RegisterAtexit() { atexit(CXMLSOMDocumentBase_AtexitDestructor); }  // 0x005934e0; 0x005934d0; 0x005c660c
