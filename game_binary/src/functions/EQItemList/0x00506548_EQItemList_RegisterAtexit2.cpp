#include <stdlib.h>  // atexit (the real C runtime header)
void EQItemList_AtexitDestructor2();   // the definer's declaration (?EQItemList_AtexitDestructor2@@YAXXZ, 0x00506554)
// 0x00506548
void EQItemList_RegisterAtexit2() { atexit(EQItemList_AtexitDestructor2); }  // 0x00506554; 0x00506548; 0x005c660c
