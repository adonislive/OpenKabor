// 0x0040ee22 static-init thunk of the CUITextureInfo object at 0x00630260: calls its init 0x0040ee2c, then jumps to its register
// function 0x0040ee4c (atexit of the destroy function 0x0040ee58). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb058); one file per thunk in address order gives the table's order.
void __cdecl CCharacterCreation_DynamicInitializer();   // init 0x0040ee2c
void __cdecl CCharacterCreation_RegisterAtexit();   // register 0x0040ee4c

// 0x0040ee22
void __cdecl CCharacterCreation_StaticInit() { CCharacterCreation_DynamicInitializer(); CCharacterCreation_RegisterAtexit(); }   // 0x0040ee4c; 0x0040ee2c; 0x0040ee22

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CCharacterCreation_InitSlot)() = CCharacterCreation_StaticInit;   // 0x0040ee22; 0x005fb058 (static-init table slot)
#pragma data_seg()
