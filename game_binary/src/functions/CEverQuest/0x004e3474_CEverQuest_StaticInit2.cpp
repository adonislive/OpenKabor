// 0x004e3474 static-init thunk of CEverQuest_c_tiEmpty2, the CUITextureInfo object at 0x006ec6f0: calls its init 0x004e347e, then jumps to its register
// function 0x004e349e (atexit of the destroy function 0x004e34aa). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb158); one file per thunk in address order gives the table's order.
void __cdecl CEverQuest_DynamicInitializer2();   // init 0x004e347e
void __cdecl CEverQuest_RegisterAtexit2();   // register 0x004e349e

// 0x004e3474
void __cdecl CEverQuest_StaticInit2() { CEverQuest_DynamicInitializer2(); CEverQuest_RegisterAtexit2(); }   // 0x004e349e; 0x004e347e; 0x004e3474

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CEverQuest_InitSlot2)() = CEverQuest_StaticInit2;   // 0x004e3474; 0x005fb158 (static-init table slot)
#pragma data_seg()
