// 0x0054be3d GrammarRules_StaticInit
// The old file name was static_init_thunk. The static-init thunk: calls its init GrammarRules_DynamicInitializer 0x0054be47, then jumps to its register function 0x0054be51 (atexit of the
// destroy function 0x0054be5d). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb17c); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl GrammarRules_DynamicInitializer();   // init 0x0054be47 (C linkage, as its file defines it)
void __cdecl GrammarRules_RegisterAtexit();   // register 0x0054be51

// 0x0054be3d
void __cdecl GrammarRules_StaticInit() { GrammarRules_DynamicInitializer(); GrammarRules_RegisterAtexit(); }   // 0x0054be51; 0x0054be47; 0x0054be3d

#pragma data_seg(".CRT$XCU")
static void (__cdecl *GrammarRules_InitSlot)() = GrammarRules_StaticInit;   // 0x0054be3d; 0x005fb17c (static-init table slot)
#pragma data_seg()
