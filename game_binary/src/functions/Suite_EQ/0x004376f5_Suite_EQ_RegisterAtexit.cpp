// Suite_EQ's own chain: it ends the module's code, and its object 0x00630700 starts the module's data. This function
// was CSpellBookWnd_RegisterAtexit3 0x004376f5, named for the file before it.
#include <stdlib.h>  // atexit (the real C runtime header)
void Suite_EQ_AtexitDestructor();   // the definer's declaration (?Suite_EQ_AtexitDestructor@@YAXXZ, 0x00437701)
// 0x004376f5
void Suite_EQ_RegisterAtexit() { atexit(Suite_EQ_AtexitDestructor); }  // 0x00437701; 0x004376f5; 0x005c660c
