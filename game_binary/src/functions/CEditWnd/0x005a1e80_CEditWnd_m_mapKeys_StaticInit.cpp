#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005a1e80 static-init thunk of CEditWnd::m_mapKeys (MMOBUGS, Mac), the one-byte CDIMap at 0x00809ff1: calls its init 0x005a1e90, then jumps to its register function 0x005a1ea0 (atexit of the
// destroy function 0x005a1eb0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb204); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CEditWnd_m_mapKeys_DynamicInitializer();   // init 0x005a1e90 (C linkage, as its file defines it)
void __cdecl CEditWnd_m_mapKeys_RegisterAtexit();   // register 0x005a1ea0

// 0x005a1e80
void __cdecl CEditWnd_m_mapKeys_StaticInit() { CEditWnd_m_mapKeys_DynamicInitializer(); CEditWnd_m_mapKeys_RegisterAtexit(); }   // 0x005a1ea0; 0x005a1e90; 0x005a1e80

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CEditWnd_m_mapKeys_InitSlot)() = CEditWnd_m_mapKeys_StaticInit;   // 0x005a1e80; 0x005fb204 (static-init table slot)
#pragma data_seg()
