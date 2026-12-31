#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00564d40 static-init thunk: calls its init 0x00564d50 (PackFileSystemList_DynamicInitializer), then jumps to its register function 0x00564d60 (atexit of the
// destroy function 0x00564d70). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb18c); one
// file per thunk in address order gives the table's order.
void __cdecl PackFileSystemList_DynamicInitializer();   // init 0x00564d50
void __cdecl PackFileSystemList_RegisterAtexit();   // register 0x00564d60

// 0x00564d40
void __cdecl PackFileSystemList_StaticInit() { PackFileSystemList_DynamicInitializer(); PackFileSystemList_RegisterAtexit(); }   // 0x00564d60; 0x00564d50; 0x00564d40

#pragma data_seg(".CRT$XCU")
static void (__cdecl *PackFileSystemList_InitSlot)() = PackFileSystemList_StaticInit;   // 0x00564d40; 0x005fb18c (static-init table slot)
#pragma data_seg()
