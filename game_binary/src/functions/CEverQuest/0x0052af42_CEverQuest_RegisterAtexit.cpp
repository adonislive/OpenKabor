#include <stdlib.h>  // atexit (the real C runtime header)
void CEverQuest_AtexitDestructor();   // the definer's declaration (?CEverQuest_AtexitDestructor@@YAXXZ, 0x0052af4e)
// 0x0052af42 CEverQuest_RegisterAtexit
void CEverQuest_RegisterAtexit() { atexit(CEverQuest_AtexitDestructor); }  // 0x0052af4e; 0x0052af42; 0x005c660c
