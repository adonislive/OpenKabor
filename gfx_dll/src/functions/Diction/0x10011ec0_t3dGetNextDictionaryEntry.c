/* 0x10011ec0 _t3dGetNextDictionaryEntry: a free entry, of the first block from firstBlock on that is not counted as full (a block of 1000 is made
   when needed); 0 when all 0x2000 blocks count as full. */
#include "Diction.h"

T3D_DICTENTRY* __cdecl _t3dGetNextDictionaryEntry(T3D_DICTIONARY* dictionary)   /* 0x10011ec0 */
{
    unsigned int block = dictionary->firstBlock;
    T3D_DICTENTRY* entries;
    T3D_DICTENTRY* entry = 0;
    unsigned int first;

    while (dictionary->blocks[block].firstFree == 1000)
        block++;
    if (block >= 0x2000)
        goto done;
    entries = dictionary->blocks[block].entries;
    if (!entries) {
        entries = (T3D_DICTENTRY*)t3dAllocateMemory(1000 * sizeof(T3D_DICTENTRY));
        first = 0;
        if (!entries)
            goto done;
        memset(entries, 0, 1000 * sizeof(T3D_DICTENTRY));
        dictionary->blocks[block].entries = entries;
        dictionary->firstBlock = block;
    } else
        first = dictionary->blocks[block].firstFree;
    entry = &entries[first];
    entry->keyAndBlock = block;
    first++;
    while (first < 1000 && entries[first].keyAndBlock)
        first++;
    dictionary->blocks[block].firstFree = first;
done:
    return entry;
}
