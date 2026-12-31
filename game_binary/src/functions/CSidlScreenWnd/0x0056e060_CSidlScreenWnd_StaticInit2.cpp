#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0056e060 static-init thunk of CSidlScreenWnd_c_tiEmpty2, the CUITextureInfo object at 0x00809970: calls its init 0x0056e070, then jumps to its register
// function 0x0056e090 (atexit of the destroy function 0x0056e0a0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb194); one file per thunk in address order gives the table's order.
void __cdecl CSidlScreenWnd_DynamicInitializer2();   // init 0x0056e070
void __cdecl CSidlScreenWnd_RegisterAtexit2();   // register 0x0056e090

// 0x0056e060
void __cdecl CSidlScreenWnd_StaticInit2() { CSidlScreenWnd_DynamicInitializer2(); CSidlScreenWnd_RegisterAtexit2(); }   // 0x0056e090; 0x0056e070; 0x0056e060

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSidlScreenWnd_InitSlot2)() = CSidlScreenWnd_StaticInit2;   // 0x0056e060; 0x005fb194 (static-init table slot)
#pragma data_seg()
