#include <stdlib.h>  // atexit (the real C runtime header)
void ServerPublicKey_AtexitDestructor();   // the definer's declaration (?ServerPublicKey_AtexitDestructor@@YAXXZ, 0x004eef5f)
// 0x004eef53 ServerPublicKey_RegisterAtexit (the file said SendCommand_push_call)
void ServerPublicKey_RegisterAtexit() { atexit(ServerPublicKey_AtexitDestructor); }  // 0x004eef5f; 0x004eef53; 0x005c660c
