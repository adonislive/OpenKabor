#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c35a0 static-init thunk of CClickStickInfo_c_tiEmpty, the CUITextureInfo object at 0x0080a1c8: calls its init 0x005c35b0, then jumps to its register
// function 0x005c35d0 (atexit of the destroy function 0x005c35e0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb250); one file per thunk in address order gives the table's order.
void __cdecl CClickStickInfo_DynamicInitializer();   // init 0x005c35b0
void __cdecl CClickStickInfo_RegisterAtexit();   // register 0x005c35d0

// 0x005c35a0
void __cdecl CClickStickInfo_StaticInit() { CClickStickInfo_DynamicInitializer(); CClickStickInfo_RegisterAtexit(); }   // 0x005c35d0; 0x005c35b0; 0x005c35a0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CClickStickInfo_InitSlot)() = CClickStickInfo_StaticInit;   // 0x005c35a0; 0x005fb250 (static-init table slot)
#pragma data_seg()
