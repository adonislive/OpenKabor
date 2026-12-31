#include <stdlib.h>  // atexit (the real C runtime header)
void CSoulmarkWnd_AtexitDestructor();   // the definer's declaration (?CSoulmarkWnd_AtexitDestructor@@YAXXZ, 0x00434124)
// 0x00434118
void CSoulmarkWnd_RegisterAtexit() { atexit(CSoulmarkWnd_AtexitDestructor); }  // 0x00434124; 0x00434118; 0x005c660c
