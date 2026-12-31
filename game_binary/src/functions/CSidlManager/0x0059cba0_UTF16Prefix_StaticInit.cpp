#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059cba0 static-init thunk of g_UTF16Prefix, the CXStr at 0x00809d80 (Mac's c_strUTF16Tag): calls its init 0x0059cbb0, then jumps to its register function 0x0059cbc0 (atexit of the
// destroy function 0x0059cbd0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1d4); one
// file per thunk in address order gives the table's order.
void __cdecl UTF16Prefix_DynamicInitializer();   // init 0x0059cbb0
void __cdecl UTF16Prefix_RegisterAtexit();   // register 0x0059cbc0

// 0x0059cba0
void __cdecl UTF16Prefix_StaticInit() { UTF16Prefix_DynamicInitializer(); UTF16Prefix_RegisterAtexit(); }   // 0x0059cbc0; 0x0059cbb0; 0x0059cba0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *UTF16Prefix_InitSlot)() = UTF16Prefix_StaticInit;   // 0x0059cba0; 0x005fb1d4 (static-init table slot)
#pragma data_seg()
