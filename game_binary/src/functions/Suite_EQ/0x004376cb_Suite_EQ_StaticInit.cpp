// Suite_EQ's own chain: it ends the module's code, and its object 0x00630700 starts the module's data. This function
// was CSpellBookWnd_StaticInit3 0x004376cb, named for the file before it.
// 0x004376cb static-init thunk of Suite_EQ_c_tiEmpty, the CUITextureInfo object at 0x00630700: calls its init 0x004376d5, then jumps to its register
// function 0x004376f5 (atexit of the destroy function 0x00437701). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb11c); one file per thunk in address order gives the table's order.
void __cdecl Suite_EQ_DynamicInitializer();   // init 0x004376d5
void __cdecl Suite_EQ_RegisterAtexit();   // register 0x004376f5

// 0x004376cb
void __cdecl Suite_EQ_StaticInit() { Suite_EQ_DynamicInitializer(); Suite_EQ_RegisterAtexit(); }   // 0x004376f5; 0x004376d5; 0x004376cb

#pragma data_seg(".CRT$XCU")
static void (__cdecl *Suite_EQ_InitSlot)() = Suite_EQ_StaticInit;   // 0x004376cb; 0x005fb11c (static-init table slot)
#pragma data_seg()
