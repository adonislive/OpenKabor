#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059daf0 static-init thunk of g_DefaultCursor, the CTextureAnimation at 0x00809f70 (Mac's CXWndManager::sm_curDefault): calls its init 0x0059db00, then jumps to its register function 0x0059db10 (atexit of the
// destroy function 0x0059db20). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1e0); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl DefaultCursor_DynamicInitializer();   // init 0x0059db00 (C linkage, as its file defines it)
void __cdecl DefaultCursor_RegisterAtexit();   // register 0x0059db10

// 0x0059daf0
void __cdecl DefaultCursor_StaticInit() { DefaultCursor_DynamicInitializer(); DefaultCursor_RegisterAtexit(); }   // 0x0059db10; 0x0059db00; 0x0059daf0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *DefaultCursor_InitSlot)() = DefaultCursor_StaticInit;   // 0x0059daf0; 0x005fb1e0 (static-init table slot)
#pragma data_seg()
