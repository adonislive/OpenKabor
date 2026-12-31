extern "C" {
    void BadWordFilter_DynamicInitializer();  // 0x0050584c
}

// 0x00505847 BadWordFilter_StaticInit
// The static-init thunk for g_BadWordFilter 0x0078c0c8; the old label and file name were bad_word_class_bad_word_class3.
void BadWordFilter_StaticInit() { BadWordFilter_DynamicInitializer(); }   // 0x0050584c; 0x00505847

// 0x00505847: this function is the static-init table entry at 0x005fb16c (.CRT$XCU); one file per entry in address order gives
// the table's order.
#pragma data_seg(".CRT$XCU")
static void (__cdecl *BadWordFilter_InitSlot)() = BadWordFilter_StaticInit;   // 0x00505847; 0x005fb16c (static-init table slot)
#pragma data_seg()
