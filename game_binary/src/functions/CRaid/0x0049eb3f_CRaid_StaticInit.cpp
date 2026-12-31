// 0x0049eb3f static-init thunk of CRaid_c_tiEmpty, the CUITextureInfo object at 0x0063b390: calls its init 0x0049eb49, then jumps to its register
// function 0x0049eb69 (atexit of the destroy function 0x0049eb75). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb148); one file per thunk in address order gives the table's order.
void __cdecl CRaid_DynamicInitializer();   // init 0x0049eb49
void __cdecl CRaid_RegisterAtexit();   // register 0x0049eb69

// 0x0049eb3f
void __cdecl CRaid_StaticInit() { CRaid_DynamicInitializer(); CRaid_RegisterAtexit(); }   // 0x0049eb69; 0x0049eb49; 0x0049eb3f

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CRaid_InitSlot)() = CRaid_StaticInit;   // 0x0049eb3f; 0x005fb148 (static-init table slot)
#pragma data_seg()
