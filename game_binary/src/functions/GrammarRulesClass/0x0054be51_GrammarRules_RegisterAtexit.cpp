#include <stdlib.h>  // atexit (the real C runtime header)
void GrammarRules_AtexitDestructor();   // the definer's declaration (?GrammarRules_AtexitDestructor@@YAXXZ, 0x0054be5d)
// 0x0054be51 GrammarRules_RegisterAtexit
// The old file name was SendCommand_push_call.
void GrammarRules_RegisterAtexit() { atexit(GrammarRules_AtexitDestructor); }  // 0x0054be5d; 0x0054be51; 0x005c660c
