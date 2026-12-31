#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include <stdlib.h>  // atexit (the real C runtime header)
void CIMECandidateList_AtexitDestructor();   // the definer's declaration (?CIMECandidateList_AtexitDestructor@@YAXXZ, 0x005c4100)
// 0x005c40f0
void CIMECandidateList_RegisterAtexit() { atexit(CIMECandidateList_AtexitDestructor); }  // 0x005c4100; 0x005c40f0; 0x005c660c
