// 0x0052af18 CEverQuest_StaticInit: the static-init thunk of CEverQuest_c_tiEmpty, the CUITextureInfo object at 0x00791450: calls its init 0x0052af22, then jumps to its register
// function 0x0052af42 (atexit of the destroy function 0x0052af4e). The table entry below is its slot in the static-init table
// (.CRT$XCU, eqgame 0x005fb174); one file per thunk in address order gives the table's order.
void __cdecl CEverQuest_DynamicInitializer();   // init 0x0052af22
void __cdecl CEverQuest_RegisterAtexit();   // register 0x0052af42

// 0x0052af18
void __cdecl CEverQuest_StaticInit() { CEverQuest_DynamicInitializer(); CEverQuest_RegisterAtexit(); }   // 0x0052af42; 0x0052af22; 0x0052af18

// 0x0052af18: its static-init table slot 0x005fb174 is in 0x005240b2_RaidInfo_StaticInit.cpp, before that file's own slot (eqgame's table lists them in that order)
