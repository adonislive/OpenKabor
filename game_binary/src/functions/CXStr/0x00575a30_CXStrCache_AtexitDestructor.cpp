#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
extern int g_CXStrCacheRefCount; // 0x00809c7c; best guess: command_operation_counter
// 0x00575a30 CXStrCache_AtexitDestructor: drops the cache's count g_CXStrCacheRefCount 0x00809c7c and frees the cache (CXStrCache_FreeAll 0x005758e0)
void CXStrCache_FreeAll();   // 0x005758e0
void CXStrCache_AtexitDestructor() { g_CXStrCacheRefCount--; CXStrCache_FreeAll(); }   // 0x005758e0; 0x00575a30; 0x00809c7c
