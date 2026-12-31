#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x0057db90 static-init thunk of the CUITextureInfo object at 0x00809ca0: calls its init 0x0057dba0, then jumps to its register
// function 0x0057dbc0 (atexit of the destroy function 0x0057dbd0). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb1b0); one file per thunk in address order gives the table's order.
void __cdecl CListWnd_DynamicInitializer();   // init 0x0057dba0
void __cdecl CListWnd_RegisterAtexit();   // register 0x0057dbc0

// 0x0057db90
void __cdecl CListWnd_StaticInit() { CListWnd_DynamicInitializer(); CListWnd_RegisterAtexit(); }   // 0x0057dbc0; 0x0057dba0; 0x0057db90

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CListWnd_InitSlot)() = CListWnd_StaticInit;   // 0x0057db90; 0x005fb1b0 (static-init table slot)
#pragma data_seg()
