// 0x00419c64 static-init thunk of CEQSuiteTextureLoader_c_tiEmpty, the CUITextureInfo object at 0x00630380: calls its init 0x00419c6e, then jumps to its register
// function 0x00419c8e (atexit of the destroy function 0x00419c9a). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb088); one file per thunk in address order gives the table's order.
void __cdecl CEQSuiteTextureLoader_DynamicInitializer();   // init 0x00419c6e
void __cdecl CEQSuiteTextureLoader_RegisterAtexit();   // register 0x00419c8e

// 0x00419c64
void __cdecl CEQSuiteTextureLoader_StaticInit() { CEQSuiteTextureLoader_DynamicInitializer(); CEQSuiteTextureLoader_RegisterAtexit(); }   // 0x00419c8e; 0x00419c6e; 0x00419c64

// 0x00419c64: its static-init table slot 0x005fb088 is in 0x00419596_DrawHandler_StaticInit.cpp, before that file's own slot (eqgame's table lists them in that order)
