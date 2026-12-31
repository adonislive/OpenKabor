#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00570840 ppCXWndManager_StaticInit (5B JMP + 11B NOP padding = 16B)
// JMP 0x570850 (ppCXWndManager_DynamicInitializer)

void ppCXWndManager_DynamicInitializer();   // definer's C++ declaration; 0x00570850

void ppCXWndManager_StaticInit() {   // 0x00570840
    ppCXWndManager_DynamicInitializer();   // 0x00570850
}

// 0x00570840: this function is the static-init table entry at 0x005fb19c (.CRT$XCU); one file per entry in address order gives
// the table's order.
#pragma data_seg(".CRT$XCU")
static void (__cdecl *ppCXWndManager_InitSlot)() = ppCXWndManager_StaticInit;   // 0x00570840; 0x005fb19c (static-init table slot)
#pragma data_seg()
