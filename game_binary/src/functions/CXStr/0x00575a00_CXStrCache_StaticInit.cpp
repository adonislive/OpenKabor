#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00575a00 static-init thunk: calls its init 0x00575a10 (CXStrCache_DynamicInitializer), then jumps to its register function 0x00575a20 (atexit of the
// destroy function 0x00575a30). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1a8); one
// file per thunk in address order gives the table's order.
void __cdecl CXStrCache_DynamicInitializer();   // init 0x00575a10
void __cdecl CXStrCache_RegisterAtexit();   // register 0x00575a20

// 0x00575a00
void __cdecl CXStrCache_StaticInit() { CXStrCache_DynamicInitializer(); CXStrCache_RegisterAtexit(); }   // 0x00575a20; 0x00575a10; 0x00575a00

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CXStrCache_InitSlot)() = CXStrCache_StaticInit;   // 0x00575a00; 0x005fb1a8 (static-init table slot)
#pragma data_seg()
