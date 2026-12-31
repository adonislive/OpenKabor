#include <stdlib.h>  // atexit (the real C runtime header)
void EQItemList_AtexitDestructor();   // the definer's declaration (?EQItemList_AtexitDestructor@@YAXXZ, 0x004eef35)
// 0x004eef29
void EQItemList_RegisterAtexit() { atexit(EQItemList_AtexitDestructor); }  // 0x004eef35; 0x004eef29; 0x005c660c
