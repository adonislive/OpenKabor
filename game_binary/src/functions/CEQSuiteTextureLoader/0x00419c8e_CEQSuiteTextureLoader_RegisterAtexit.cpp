#include <stdlib.h>  // atexit (the real C runtime header)
void CEQSuiteTextureLoader_AtexitDestructor();   // the definer's declaration (?CEQSuiteTextureLoader_AtexitDestructor@@YAXXZ, 0x00419c9a)
// 0x00419c8e
void CEQSuiteTextureLoader_RegisterAtexit() { atexit(CEQSuiteTextureLoader_AtexitDestructor); }  // 0x00419c9a; 0x00419c8e; 0x005c660c
