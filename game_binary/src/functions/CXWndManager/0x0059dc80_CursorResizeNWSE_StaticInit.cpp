#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0059dc80 static-init thunk of g_CursorResizeNWSE, the CTextureAnimation at 0x00809de0 (Mac's CXWndManager::sm_curResizeNWSE): calls its init 0x0059dc90, then jumps to its register function 0x0059dca0 (atexit of the
// destroy function 0x0059dcb0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1f4); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CursorResizeNWSE_DynamicInitializer();   // init 0x0059dc90 (C linkage, as its file defines it)
void __cdecl CursorResizeNWSE_RegisterAtexit();   // register 0x0059dca0

// 0x0059dc80
void __cdecl CursorResizeNWSE_StaticInit() { CursorResizeNWSE_DynamicInitializer(); CursorResizeNWSE_RegisterAtexit(); }   // 0x0059dca0; 0x0059dc90; 0x0059dc80

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CursorResizeNWSE_InitSlot)() = CursorResizeNWSE_StaticInit;   // 0x0059dc80; 0x005fb1f4 (static-init table slot)
#pragma data_seg()
