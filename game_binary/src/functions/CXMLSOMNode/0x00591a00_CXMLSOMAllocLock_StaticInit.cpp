#pragma optimize("t", on)   // eqgame compiled this static-init thunk /Ot (16-byte aligned, 0x90-padded: its initializer starts at +16)
// 0x00591a00 CXMLSOMAllocLock_StaticInit: calls its init 0x00591a10 (CXMLSOMAllocLock_DynamicInitializer), then jumps to its register function 0x00591a40 (atexit of the
// destroy function 0x00591a50). The table entry below is its slot in the static-init table (.CRT$XCU, eqgame 0x005fb1bc); one
// file per thunk in address order gives the table's order.
// The lock is Mac / MMOBUGS's CXMLSOMNode::mutexAccess (a CMutexSync: g_CXMLSOMAllocLock and its count g_CXMLSOMAllocLockDepth);
// the chain keeps the name section 4 gave the lock, as CXWnd::sm_pMgr's chain keeps g_ppCXWndManager's.
void __cdecl CXMLSOMAllocLock_DynamicInitializer();   // init 0x00591a10
void __cdecl CXMLSOMAllocLock_RegisterAtexit();   // register 0x00591a40

// 0x00591a00
void __cdecl CXMLSOMAllocLock_StaticInit() { CXMLSOMAllocLock_DynamicInitializer(); CXMLSOMAllocLock_RegisterAtexit(); }   // 0x00591a40; 0x00591a10; 0x00591a00

#pragma data_seg(".CRT$XCU")
static void (__cdecl *CXMLSOMAllocLock_InitSlot)() = CXMLSOMAllocLock_StaticInit;   // 0x00591a00; 0x005fb1bc (static-init table slot)
#pragma data_seg()
