// 0x00439f5c static-init thunk of the CUITextureInfo object at 0x00630e40: calls its init 0x00439f66, then jumps to its register
// function 0x00439f86 (atexit of the destroy function 0x00439f92). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb130); one file per thunk in address order gives the table's order.
void __cdecl CTradeWnd_DynamicInitializer();   // init 0x00439f66
void __cdecl CTradeWnd_RegisterAtexit();   // register 0x00439f86

// 0x00439f5c
void __cdecl CTradeWnd_StaticInit() { CTradeWnd_DynamicInitializer(); CTradeWnd_RegisterAtexit(); }   // 0x00439f86; 0x00439f66; 0x00439f5c

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CTradeWnd_InitSlot)() = CTradeWnd_StaticInit;   // 0x00439f5c; 0x005fb130 (static-init table slot)
#pragma data_seg()
