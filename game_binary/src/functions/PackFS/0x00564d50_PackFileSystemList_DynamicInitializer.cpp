#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00564d50 PackFileSystemList_DynamicInitializer
extern "C" volatile int g_PackFileSystemList;   // 0x0080995c
void __cdecl PackFileSystemList_DynamicInitializer(void) {   // 0x00564d50
    g_PackFileSystemList = 0;   // 0x0080995c
}
