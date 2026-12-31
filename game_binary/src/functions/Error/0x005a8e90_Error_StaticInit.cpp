#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a8e90 static-init thunk of Error_c_tiEmpty, Error.cpp's CUITextureInfo object at 0x0080a0d8: calls its init 0x005a8ea0, then jumps to its register
// function 0x005a8ec0 (atexit of the destroy function 0x005a8ed0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb230); one file per thunk in address order gives the table's order.
void __cdecl Error_DynamicInitializer();   // init 0x005a8ea0
void __cdecl Error_RegisterAtexit();   // register 0x005a8ec0

// 0x005a8e90
void __cdecl Error_StaticInit() { Error_DynamicInitializer(); Error_RegisterAtexit(); }   // 0x005a8ec0; 0x005a8ea0; 0x005a8e90

#pragma data_seg(".CRT$XCU")
static void (__cdecl *Error_InitSlot)() = Error_StaticInit;   // 0x005a8e90; 0x005fb230 (static-init table slot)
#pragma data_seg()
