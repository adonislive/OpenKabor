#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a5b70 static-init thunk of CTAFrameDraw_c_tiEmpty, the CUITextureInfo object at 0x0080a040: calls its init 0x005a5b80, then jumps to its register
// function 0x005a5ba0 (atexit of the destroy function 0x005a5bb0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb210); one file per thunk in address order gives the table's order.
void __cdecl CTAFrameDraw_DynamicInitializer();   // init 0x005a5b80
void __cdecl CTAFrameDraw_RegisterAtexit();   // register 0x005a5ba0

// 0x005a5b70
void __cdecl CTAFrameDraw_StaticInit() { CTAFrameDraw_DynamicInitializer(); CTAFrameDraw_RegisterAtexit(); }   // 0x005a5ba0; 0x005a5b80; 0x005a5b70

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTAFrameDraw_InitSlot)() = CTAFrameDraw_StaticInit;   // 0x005a5b70; 0x005fb210 (static-init table slot)
#pragma data_seg()
