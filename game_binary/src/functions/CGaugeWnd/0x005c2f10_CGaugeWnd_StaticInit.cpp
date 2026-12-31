#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c2f10 static-init thunk of CGaugeWnd_c_tiEmpty, the CUITextureInfo object at 0x0080a198: calls its init 0x005c2f20, then jumps to its register
// function 0x005c2f40 (atexit of the destroy function 0x005c2f50). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb240); one file per thunk in address order gives the table's order.
void __cdecl CGaugeWnd_DynamicInitializer();   // init 0x005c2f20
void __cdecl CGaugeWnd_RegisterAtexit();   // register 0x005c2f40

// 0x005c2f10
void __cdecl CGaugeWnd_StaticInit() { CGaugeWnd_DynamicInitializer(); CGaugeWnd_RegisterAtexit(); }   // 0x005c2f40; 0x005c2f20; 0x005c2f10

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CGaugeWnd_InitSlot)() = CGaugeWnd_StaticInit;   // 0x005c2f10; 0x005fb240 (static-init table slot)
#pragma data_seg()
