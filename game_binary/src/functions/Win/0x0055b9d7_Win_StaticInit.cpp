// 0x0055b9d7 Win_StaticInit (our earlier name CEverQuest_StaticInit3): the static-init thunk of Win_c_tiEmpty, the CUITextureInfo object at 0x008063f8: calls its init 0x0055b9e1, then jumps to its register
// function 0x0055ba01 (atexit of the destroy function 0x0055ba0d). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb184); one file per thunk in address order gives the table's order.
void __cdecl Win_DynamicInitializer();   // init 0x0055b9e1
void __cdecl Win_RegisterAtexit();   // register 0x0055ba01

// 0x0055b9d7
void __cdecl Win_StaticInit() { Win_DynamicInitializer(); Win_RegisterAtexit(); }   // 0x0055ba01; 0x0055b9e1; 0x0055b9d7

#pragma data_seg(".CRT$XCU")
static void (__cdecl *Win_InitSlot)() = Win_StaticInit;   // 0x0055b9d7; 0x005fb184 (static-init table slot)
#pragma data_seg()
