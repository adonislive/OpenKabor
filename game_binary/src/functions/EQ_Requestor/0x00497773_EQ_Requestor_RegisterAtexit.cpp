#include <stdlib.h>  // atexit (the real C runtime header)
void EQ_Requestor_AtexitDestructor();   // the definer's declaration (?EQ_Requestor_AtexitDestructor@@YAXXZ, 0x0049777f)
// 0x00497773
void EQ_Requestor_RegisterAtexit() { atexit(EQ_Requestor_AtexitDestructor); }  // 0x0049777f; 0x00497773; 0x005c660c
