extern "C" {
    void BadNameFilter_DynamicInitializer();  // 0x00505837
}

// 0x00505832 BadNameFilter_StaticInit
// The static-init thunk for g_BadNameFilter 0x0078bd20; the old label and file name were bad_word_class_bad_word_class2.
void BadNameFilter_StaticInit() { BadNameFilter_DynamicInitializer(); }   // 0x00505837; 0x00505832

// 0x00505832: this function is the static-init table entry at 0x005fb168 (.CRT$XCU); one file per entry in address order gives
// the table's order.
void __cdecl EQItemList_StaticInit2();   // thunk 0x0050651e: eqgame's static-init table lists its slot 0x005fb164 before this file's own
#pragma data_seg(".CRT$XCU")
static void (__cdecl *EQItemList_InitSlot2)() = EQItemList_StaticInit2;   // 0x005fb164 (static-init table slot, moved here from EQItemList/0x0050651e_EQItemList_StaticInit2.cpp)
static void (__cdecl *BadNameFilter_InitSlot)() = BadNameFilter_StaticInit;   // 0x00505832; 0x005fb168 (static-init table slot)
#pragma data_seg()
