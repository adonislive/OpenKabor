// 0x004eef3f static-init thunk: calls its init 0x004eef49 (ServerPublicKey_DynamicInitializer), then jumps to its register function 0x004eef53 (atexit of the
// destroy function 0x004eef5f). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb160); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl ServerPublicKey_DynamicInitializer();   // init 0x004eef49 (C linkage, as its file defines it)
void __cdecl ServerPublicKey_RegisterAtexit();   // register 0x004eef53

// 0x004eef3f ServerPublicKey_StaticInit (the file said SendCommand5_data_calljmp)
void __cdecl ServerPublicKey_StaticInit() { ServerPublicKey_DynamicInitializer(); ServerPublicKey_RegisterAtexit(); }   // 0x004eef53; 0x004eef49; 0x004eef3f

#pragma data_seg(".CRT$XCU")
static void (__cdecl *ServerPublicKey_InitSlot)() = ServerPublicKey_StaticInit;   // 0x004eef3f; 0x005fb160 (static-init table slot)
#pragma data_seg()
