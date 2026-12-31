// 0x0049ec3e static-init thunk of CRaid_c_tiEmpty2, the CUITextureInfo object at 0x0063b3b0: calls its init 0x0049ec48, then jumps to its register
// function 0x0049ec68 (atexit of the destroy function 0x0049ec74). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb14c); one file per thunk in address order gives the table's order.
void __cdecl CRaid_DynamicInitializer2();   // init 0x0049ec48
void __cdecl CRaid_RegisterAtexit2();   // register 0x0049ec68

// 0x0049ec3e
void __cdecl CRaid_StaticInit2() { CRaid_DynamicInitializer2(); CRaid_RegisterAtexit2(); }   // 0x0049ec68; 0x0049ec48; 0x0049ec3e

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CRaid_InitSlot2)() = CRaid_StaticInit2;   // 0x0049ec3e; 0x005fb14c (static-init table slot)
#pragma data_seg()
