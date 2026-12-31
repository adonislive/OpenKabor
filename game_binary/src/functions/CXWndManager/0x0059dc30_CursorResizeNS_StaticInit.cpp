#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059dc30 static-init thunk of g_CursorResizeNS, the CTextureAnimation at 0x00809e30 (Mac's CXWndManager::sm_curResizeNS): calls its init 0x0059dc40, then jumps to its register function 0x0059dc50 (atexit of the
// destroy function 0x0059dc60). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1f0); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CursorResizeNS_DynamicInitializer();   // init 0x0059dc40 (C linkage, as its file defines it)
void __cdecl CursorResizeNS_RegisterAtexit();   // register 0x0059dc50

// 0x0059dc30
void __cdecl CursorResizeNS_StaticInit() { CursorResizeNS_DynamicInitializer(); CursorResizeNS_RegisterAtexit(); }   // 0x0059dc50; 0x0059dc40; 0x0059dc30

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CursorResizeNS_InitSlot)() = CursorResizeNS_StaticInit;   // 0x0059dc30; 0x005fb1f0 (static-init table slot)
#pragma data_seg()
