#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00578a10 static-init thunk of CXStr_c_tiEmpty, the CUITextureInfo object at 0x00809c88: calls its init 0x00578a20, then jumps to its register
// function 0x00578a40 (atexit of the destroy function 0x00578a50). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1ac); one file per thunk in address order gives the table's order.
void __cdecl CXStr_DynamicInitializer();   // init 0x00578a20
void __cdecl CXStr_RegisterAtexit();   // register 0x00578a40

// 0x00578a10
void __cdecl CXStr_StaticInit() { CXStr_DynamicInitializer(); CXStr_RegisterAtexit(); }   // 0x00578a40; 0x00578a20; 0x00578a10

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CXStr_InitSlot)() = CXStr_StaticInit;   // 0x00578a10; 0x005fb1ac (static-init table slot)
#pragma data_seg()
