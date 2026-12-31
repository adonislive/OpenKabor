#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c3710 static-init thunk of CDIMap_c_tiEmpty, the CUITextureInfo object at 0x0080a2e0: calls its init 0x005c3720, then jumps to its register
// function 0x005c3740 (atexit of the destroy function 0x005c3750). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb254); one file per thunk in address order gives the table's order.
void __cdecl CDIMap_DynamicInitializer();   // init 0x005c3720
void __cdecl CDIMap_RegisterAtexit();   // register 0x005c3740

// 0x005c3710
void __cdecl CDIMap_StaticInit() { CDIMap_DynamicInitializer(); CDIMap_RegisterAtexit(); }   // 0x005c3740; 0x005c3720; 0x005c3710

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CDIMap_InitSlot)() = CDIMap_StaticInit;   // 0x005c3710; 0x005fb254 (static-init table slot)
#pragma data_seg()
