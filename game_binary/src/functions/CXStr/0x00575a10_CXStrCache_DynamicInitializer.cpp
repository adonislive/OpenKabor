#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
extern int g_CXStrCacheRefCount; // 0x00809c7c; best guess: command_operation_counter

// 0x00575a10 CXStrCache_DynamicInitializer
void __cdecl CXStrCache_DynamicInitializer(void) {   // 0x00575a10
    g_CXStrCacheRefCount++;   // 0x00809c7c
}
