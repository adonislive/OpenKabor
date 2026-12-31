#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x005707f0 static-init thunk of CSidlScreenWnd_c_tiEmpty, the CUITextureInfo object at 0x00809c38: calls its init 0x00570800, then jumps to its register
// function 0x00570820 (atexit of the destroy function 0x00570830). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb198); one file per thunk in address order gives the table's order.
void __cdecl CSidlScreenWnd_DynamicInitializer();   // init 0x00570800
void __cdecl CSidlScreenWnd_RegisterAtexit();   // register 0x00570820

// 0x005707f0
void __cdecl CSidlScreenWnd_StaticInit() { CSidlScreenWnd_DynamicInitializer(); CSidlScreenWnd_RegisterAtexit(); }   // 0x00570820; 0x00570800; 0x005707f0

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CSidlScreenWnd_InitSlot)() = CSidlScreenWnd_StaticInit;   // 0x005707f0; 0x005fb198 (static-init table slot)
#pragma data_seg()
