#include <stdlib.h>  // atexit (the real C runtime header)
void AltAdvManager_AtexitDestructor();   // the definer's declaration (?AltAdvManager_AtexitDestructor@@YAXXZ, 0x004b8d28)
// 0x004b8d1c
void AltAdvManager_RegisterAtexit() { atexit(AltAdvManager_AtexitDestructor); }  // 0x004b8d28; 0x004b8d1c; 0x005c660c
