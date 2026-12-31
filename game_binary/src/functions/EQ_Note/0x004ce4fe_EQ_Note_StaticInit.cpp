// 0x004ce4fe static-init thunk of EQ_Note_c_tiEmpty, the CUITextureInfo object at 0x0063de90: calls its init 0x004ce508, then jumps to its register
// function 0x004ce528 (atexit of the destroy function 0x004ce534). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb154); one file per thunk in address order gives the table's order.
void __cdecl EQ_Note_DynamicInitializer();   // init 0x004ce508
void __cdecl EQ_Note_RegisterAtexit();   // register 0x004ce528

// 0x004ce4fe
void __cdecl EQ_Note_StaticInit() { EQ_Note_DynamicInitializer(); EQ_Note_RegisterAtexit(); }   // 0x004ce528; 0x004ce508; 0x004ce4fe

#pragma data_seg(".CRT$XCU")
static void (__cdecl *EQ_Note_InitSlot)() = EQ_Note_StaticInit;   // 0x004ce4fe; 0x005fb154 (static-init table slot)
#pragma data_seg()
