/* 0x10070fa0 CXStrCache_FreeAll (eqgame's name): gives the memory of all unused strings back. */
// COMPILE_FLAGS: /O2
#include "CXStrLock.h"

void __cdecl CXStrCache_FreeAll()
{
    CMutexLockCounted lock(&gCXStrAccess);   /* 0x10646560 */

    if (gFreeLists[0].size > 0) {   /* 0x100f9088 */
        CXStrCacheEntry* entry = gFreeLists;   /* 0x100f9088 */
        CXStrCacheEntry* at = gFreeLists;   /* 0x100f9088 */
        int size;
        do {
            CStrRep* old = entry->unused;
            while (old != 0) {
                entry->unused = old->next;
                ::operator delete(old);
                old = entry->unused;
            }
            size = at[1].size;
            at++;
            entry = at;
        } while (size > 0);
    }
}
