#include <stdlib.h>  // atexit (the real C runtime header)
void VCmdNotifySink_AtexitDestructor();   // the definer's declaration (?VCmdNotifySink_AtexitDestructor@@YAXXZ, 0x00557506)
// 0x005574fa VCmdNotifySink_RegisterAtexit
void VCmdNotifySink_RegisterAtexit() { atexit(VCmdNotifySink_AtexitDestructor); }  // 0x00557506; 0x005574fa; 0x005c660c
