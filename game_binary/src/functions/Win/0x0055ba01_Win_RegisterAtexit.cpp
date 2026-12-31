#include <stdlib.h>  // atexit (the real C runtime header)
void Win_AtexitDestructor();   // the definer's declaration (?Win_AtexitDestructor@@YAXXZ, 0x0055ba0d)
// 0x0055ba01 Win_RegisterAtexit (our earlier name CEverQuest_RegisterAtexit3)
// 0x0055ba01
void Win_RegisterAtexit() { atexit(Win_AtexitDestructor); }  // 0x0055ba0d; 0x0055ba01; 0x005c660c
