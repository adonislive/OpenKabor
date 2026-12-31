// 0x0041ac6f static-init thunk of the CUITextureInfo object at 0x006303c8: calls its init 0x0041ac79, then jumps to its register
// function 0x0041ac99 (atexit of the destroy function 0x0041aca5). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb094); one file per thunk in address order gives the table's order.
void __cdecl CFacePick_DynamicInitializer();   // init 0x0041ac79
void __cdecl CFacePick_RegisterAtexit();   // register 0x0041ac99

// 0x0041ac6f
void __cdecl CFacePick_StaticInit() { CFacePick_DynamicInitializer(); CFacePick_RegisterAtexit(); }   // 0x0041ac99; 0x0041ac79; 0x0041ac6f

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CFacePick_InitSlot)() = CFacePick_StaticInit;   // 0x0041ac6f; 0x005fb094 (static-init table slot)
#pragma data_seg()
