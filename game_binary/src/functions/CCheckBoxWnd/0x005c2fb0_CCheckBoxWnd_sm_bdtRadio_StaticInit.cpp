#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005c2fb0 static-init thunk of CCheckBoxWnd_sm_bdtRadio (CCheckBoxWnd::sm_bdtRadio: MMOBUGS EQClasses.h:1199, Mac), the
// CButtonDrawTemplate object at 0x0080a138: calls its init 0x005c2fc0, then jumps to its register function 0x005c2fd0 (atexit of the
// destroy function 0x005c2fe0). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb248); one
// file per thunk in address order gives the table's order.
extern "C" void __cdecl CCheckBoxWnd_sm_bdtRadio_DynamicInitializer();   // init 0x005c2fc0 (C linkage, as its file defines it)
void __cdecl CCheckBoxWnd_sm_bdtRadio_RegisterAtexit();   // register 0x005c2fd0

// 0x005c2fb0
void __cdecl CCheckBoxWnd_sm_bdtRadio_StaticInit() { CCheckBoxWnd_sm_bdtRadio_DynamicInitializer(); CCheckBoxWnd_sm_bdtRadio_RegisterAtexit(); }   // 0x005c2fd0; 0x005c2fc0; 0x005c2fb0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCheckBoxWnd_sm_bdtRadio_InitSlot)() = CCheckBoxWnd_sm_bdtRadio_StaticInit;   // 0x005c2fb0; 0x005fb248 (static-init table slot)
#pragma data_seg()
