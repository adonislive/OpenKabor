/* 0x10071520 CXStr::FreeRepNoLock: one holder less for a string record. After the last one it goes into the list of its size, for the next
   string; one larger than the lists have, and every one after the exit has begun, is freed. The caller holds the lock. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

void CXStr::FreeRepNoLock(CStrRep* old)
{
    if (old != 0) {
        int zero;
        INTERLOCKED_DECREMENT(old, zero);
        if (zero != 0) {
            if (CXStrSingleton::active != 0) {   /* 0x10646584 */
                CXStrCacheEntry* table = (CXStrCacheEntry*)old->cacheTable;
                int index = 0;
                if (table->size > 0) {
                    int size = old->alloc;
                    CXStrCacheEntry* entry = table;
                    CXStrCacheEntry* next = table;
                    int nextSize = 1;
                    for (; 0 < nextSize; index++, entry = next) {
                        if (size == entry->size) {
                            old->next = entry->unused;
                            entry->unused = old;
                            return;
                        }
                        next++;
                        nextSize = next->size;
                    }
                }
                if (table[index].size != 0)
                    return;
            }
            ::operator delete(old);
        }
    }
}
