#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c2f60 static-init thunk of CCheckBoxWnd_sm_bdtCheck (CCheckBoxWnd::sm_bdtCheck: MMOBUGS EQClasses.h:1198, Mac), the
// CButtonDrawTemplate object at 0x0080a168: calls its init 0x005c2f70, then jumps to its register function 0x005c2f80 (atexit of the
// destroy function 0x005c2f90). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb244); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CCheckBoxWnd_sm_bdtCheck_DynamicInitializer();   // init 0x005c2f70 (C linkage, as its file defines it)
void __cdecl CCheckBoxWnd_sm_bdtCheck_RegisterAtexit();   // register 0x005c2f80

// 0x005c2f60
void __cdecl CCheckBoxWnd_sm_bdtCheck_StaticInit() { CCheckBoxWnd_sm_bdtCheck_DynamicInitializer(); CCheckBoxWnd_sm_bdtCheck_RegisterAtexit(); }   // 0x005c2f80; 0x005c2f70; 0x005c2f60

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCheckBoxWnd_sm_bdtCheck_InitSlot)() = CCheckBoxWnd_sm_bdtCheck_StaticInit;   // 0x005c2f60; 0x005fb244 (static-init table slot)
#pragma data_seg()
