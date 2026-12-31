// 0x00419596 static-init thunk: calls its init 0x004195a0 (DrawHandler_DynamicInitializer), then jumps to its register function 0x004195aa (atexit of the
// destroy function 0x004195b6). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb08c); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl DrawHandler_DynamicInitializer();   // init 0x004195a0 (C linkage, as its file defines it)
void __cdecl DrawHandler_RegisterAtexit();   // register 0x004195aa

// 0x00419596 DrawHandler_StaticInit
void __cdecl DrawHandler_StaticInit() { DrawHandler_DynamicInitializer(); DrawHandler_RegisterAtexit(); }   // 0x004195aa; 0x004195a0; 0x00419596

void __cdecl CEQSuiteTextureLoader_StaticInit();   // thunk 0x00419c64: eqgame's static-init table lists its slot 0x005fb088 before this file's own
#pragma data_seg(".CRT$XCU")
static void (__cdecl *CEQSuiteTextureLoader_InitSlot)() = CEQSuiteTextureLoader_StaticInit;   // 0x005fb088 (static-init table slot, moved here from CEQSuiteTextureLoader/0x00419c64_CEQSuiteTextureLoader_StaticInit.cpp)
static void (__cdecl *DrawHandler_InitSlot)() = DrawHandler_StaticInit;   // 0x00419596; 0x005fb08c (static-init table slot)
#pragma data_seg()
