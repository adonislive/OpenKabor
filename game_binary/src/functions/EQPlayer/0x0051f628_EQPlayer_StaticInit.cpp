// 0x0051f628 static-init thunk of the CUITextureInfo object at 0x0078c468: calls its init 0x0051f632, then jumps to its register
// function 0x0051f652 (atexit of the destroy function 0x0051f65e). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb170); one file per thunk in address order gives the table's order.
void __cdecl EQPlayer_DynamicInitializer();   // init 0x0051f632
void __cdecl EQPlayer_RegisterAtexit();   // register 0x0051f652

// 0x0051f628
void __cdecl EQPlayer_StaticInit() { EQPlayer_DynamicInitializer(); EQPlayer_RegisterAtexit(); }   // 0x0051f652; 0x0051f632; 0x0051f628

#pragma data_seg(".CRT$XCU")
static void (__cdecl *EQPlayer_InitSlot)() = EQPlayer_StaticInit;   // 0x0051f628; 0x005fb170 (static-init table slot)
#pragma data_seg()
