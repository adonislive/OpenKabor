extern int g_CXStrCacheRefCount; // 0x00809c7c; best guess: command_operation_counter
// 0x00575e70 CXStr::FreeRepNoLock (Mac / PPC FreeRepNoLock(CStrRep*))
#include "Interlocked.h"
#include "CXStr.h"


struct CacheEntry { int key; int value; };

#pragma optimize("t", on)
#include "CXMLDataManager.h"

// 0x00575e70
void CXStr::FreeRepNoLock(int* stringRef)
{
    ((CXMLDataManager*)this)->CXMLDataManager::IndexAll();   // 0x005aac00 (empty; folded)
    if (stringRef != 0) {
        int zero;
        INTERLOCKED_DECREMENT(stringRef, zero);
        if (zero != 0) {
            if (g_CXStrCacheRefCount != 0) {   // 0x00809c7c
                CacheEntry* stringCache = (CacheEntry*)stringRef[4];
                int cacheIndex = 0;
                if (stringCache->key > 0) {
                    int key = stringRef[1];
                    CacheEntry* cur = stringCache;
                    CacheEntry* probe = stringCache;
                    int nextKey = 1;
                    for (; 0 < nextKey; cacheIndex++, cur = probe) {
                        if (key == cur->key) {
                            stringRef[5] = cur->value;
                            cur->value = (int)stringRef;
                            return;
                        }
                        probe++;
                        nextKey = probe->key;
                    }
                }
                if (stringCache[cacheIndex].key != 0) {
                    return;
                }
            }
            ::operator delete(stringRef);  // 0x005c63b3
        }
    }
}
