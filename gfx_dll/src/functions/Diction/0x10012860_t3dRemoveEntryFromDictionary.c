/* 0x10012860 t3dRemoveEntryFromDictionary: takes a tag out of the world's dictionary and clears its object's flag 1. Gives 0, also when
   the tag is not there, or -1 if the world has no dictionary. */
#include "Diction.h"

int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag)   /* 0x10012860 */
{
    T3D_DICTIONARY* dictionary = (T3D_DICTIONARY*)world->dictionary;
    T3D_DICTENTRY* entry;
    T3D_DICTENTRY* link;
    T3D_DICTENTRY* entries;
    unsigned int hash;
    unsigned int block;
    unsigned int i;
    int n;
    int result = 0;

    if (!dictionary)
        result = -1;
    else {
        entry = _t3dGetDictionaryEntry(dictionary, tag);
        if (entry) {
            HASH_TAG(hash, tag, n);
            link = dictionary->buckets[hash & 0x1fffff];
            if (link == entry)
                dictionary->buckets[hash & 0x1fffff] = entry->next;
            else {
                while (link != entry) {
                    if (!link->next)
                        break;
                    if (link->next == entry) {
                        link->next = entry->next;
                        break;
                    }
                    link = link->next;
                }
            }
            t3dSetEntityFlagOff(world, entry, 1);
            entry->tag = 0;
            block = entry->keyAndBlock & 0x1fff;
            entries = dictionary->blocks[block].entries;
            for (i = 0; i < 1000; i++)
                if (&entries[i] == entry)
                    break;
            if (&entries[i] == entry) {
                memset(&entries[i], 0, sizeof(T3D_DICTENTRY));
                dictionary->blocks[block].firstFree = i;
                dictionary->firstBlock = block;
            }
            dictionary->numEntries--;
        }
    }
    return result;
}
