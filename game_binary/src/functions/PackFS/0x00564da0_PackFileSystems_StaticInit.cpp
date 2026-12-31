#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00564da0 static-init thunk: calls its init 0x00564db0 (PackFileSystems_DynamicInitializer), then jumps to its register function 0x00564dd0 (atexit of the
// destroy function 0x00564de0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb190); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl PackFileSystems_DynamicInitializer();   // init 0x00564db0 (C linkage, as its file defines it)
void __cdecl PackFileSystems_RegisterAtexit();   // register 0x00564dd0

// 0x00564da0
void __cdecl PackFileSystems_StaticInit() { PackFileSystems_DynamicInitializer(); PackFileSystems_RegisterAtexit(); }   // 0x00564dd0; 0x00564db0; 0x00564da0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *PackFileSystems_InitSlot)() = PackFileSystems_StaticInit;   // 0x00564da0; 0x005fb190 (static-init table slot)
#pragma data_seg()
