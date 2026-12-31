#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x0059dcd0 FindWndLastPoint_StaticInit: the static-init thunk of FindWnd 0x005a0530's last-point cache (g_FindWndLastPointX / Y): calls its init 0x0059dce0
extern "C" void FindWndLastPoint_DynamicInitializer();   // the definer's declaration (_FindWndLastPoint_DynamicInitializer, 0x0059dce0)
void FindWndLastPoint_StaticInit() { FindWndLastPoint_DynamicInitializer(); }   // 0x0059dce0; 0x0059dcd0

// 0x0059dcd0: this function is the static-init table entry at 0x005fb1f8 (.CRT$XCU); one file per entry in address order gives
// the table's order.
#pragma data_seg(".CRT$XCU")
static void (__cdecl *FindWndLastPoint_InitSlot)() = FindWndLastPoint_StaticInit;   // 0x0059dcd0; 0x005fb1f8 (static-init table slot)
#pragma data_seg()
