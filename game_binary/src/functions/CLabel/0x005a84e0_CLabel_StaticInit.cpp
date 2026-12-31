#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a84e0 static-init thunk of the CUITextureInfo object at 0x0080a0b8: calls its init 0x005a84f0, then jumps to its register
// function 0x005a8510 (atexit of the destroy function 0x005a8520). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb224); one file per thunk in address order gives the table's order.
void __cdecl CLabel_DynamicInitializer();   // init 0x005a84f0
void __cdecl CLabel_RegisterAtexit();   // register 0x005a8510

// 0x005a84e0
void __cdecl CLabel_StaticInit() { CLabel_DynamicInitializer(); CLabel_RegisterAtexit(); }   // 0x005a8510; 0x005a84f0; 0x005a84e0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CLabel_InitSlot)() = CLabel_StaticInit;   // 0x005a84e0; 0x005fb224 (static-init table slot)
#pragma data_seg()
