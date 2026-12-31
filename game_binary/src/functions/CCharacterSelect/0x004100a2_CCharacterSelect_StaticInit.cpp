// 0x004100a2 static-init thunk of the CUITextureInfo object at 0x00630278: calls its init 0x004100ac, then jumps to its register
// function 0x004100cc (atexit of the destroy function 0x004100d8). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb05c); one file per thunk in address order gives the table's order.
void __cdecl CCharacterSelect_DynamicInitializer();   // init 0x004100ac
void __cdecl CCharacterSelect_RegisterAtexit();   // register 0x004100cc

// 0x004100a2
void __cdecl CCharacterSelect_StaticInit() { CCharacterSelect_DynamicInitializer(); CCharacterSelect_RegisterAtexit(); }   // 0x004100cc; 0x004100ac; 0x004100a2

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCharacterSelect_InitSlot)() = CCharacterSelect_StaticInit;   // 0x004100a2; 0x005fb05c (static-init table slot)
#pragma data_seg()
