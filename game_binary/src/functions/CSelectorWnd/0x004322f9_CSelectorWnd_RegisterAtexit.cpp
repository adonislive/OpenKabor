#include <stdlib.h>  // atexit (the real C runtime header)
void CSelectorWnd_AtexitDestructor();   // the definer's declaration (?CSelectorWnd_AtexitDestructor@@YAXXZ, 0x00432305)
// 0x004322f9
void CSelectorWnd_RegisterAtexit() { atexit(CSelectorWnd_AtexitDestructor); }  // 0x00432305; 0x004322f9; 0x005c660c
