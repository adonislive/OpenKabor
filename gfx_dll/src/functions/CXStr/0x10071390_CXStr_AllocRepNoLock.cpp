/* 0x10071390 CXStr::AllocRepNoLock: gives an empty string record with room for `size` bytes or more: one from the lists of unused ones, or a new
   one. There are lists for 32, 128, 512 and 65536 bytes, and the next size up is taken: a text of more than 512 bytes gets 65536. Beyond that
   the size is rounded up to a multiple of 8192. The caller holds the lock.
   0 without memory; from then on it asks for no new memory any more and only gives what is in the lists. */
// COMPILE_FLAGS: /O2
#include "CXStr.h"

CStrRep* CXStr::AllocRepNoLock(long size, EStringEncoding encoding)
{
    CStrRep* made;
    int index = 0;

    if (0 < gFreeLists[0].size) {   /* 0x100f9088 */
        CXStrCacheEntry* entry = gFreeLists;   /* 0x100f9088 */
        CXStrCacheEntry* next = entry;
        int nextSize = 1;
        for (; 0 < nextSize; index++, entry = next) {
            if (size <= entry->size)
                goto found;
            next++;
            nextSize = next->size;
        }
        goto make;
    found:
        made = entry->unused;
        if (made != 0) {
            entry->unused = made->next;
            made->encoding = encoding;
            made->unicode[0] = 0;
            made->length = 0;
            made->refcount = 1;
            made->cacheTable = gFreeLists;   /* 0x100f9088 */
            return made;
        }
        size = entry->size;
    }
make:
    if (gFreeLists[index].size == 0)   /* 0x100f9088 */
        size = (size + 0x1fff) / 0x2000 * 0x2000;
    if (gInErrorState == 0) {   /* 0x10646580 */
        made = (CStrRep*)::operator new(size + offsetof(CStrRep, utf8));
        if (made != 0) {
            made->encoding = encoding;
            made->unicode[0] = 0;
            made->length = 0;
            made->alloc = size;
            made->refcount = 1;
            made->cacheTable = gFreeLists;   /* 0x100f9088 */
            return made;
        }
    }
    gInErrorState = 1;   /* 0x10646580 */
    return 0;
}
