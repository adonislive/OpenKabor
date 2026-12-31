/* 0x100121d0 _t3dGetDictionaryEntry: the entry of a tag; 0 if there is none. */
#include "Diction.h"

static __inline unsigned int hashTag(const char* tag)
{
    unsigned int hash;
    int i;

    HASH_TAG(hash, tag, i);
    return hash;
}

T3D_DICTENTRY* __cdecl _t3dGetDictionaryEntry(T3D_DICTIONARY* dictionary, const char* tag)   /* 0x100121d0 */
{
    T3D_DICTENTRY* entry;
    unsigned int length;
    unsigned int hash;
    unsigned int key;
    int order;

    length = strlen(tag);
    hash = hashTag(tag);
    key = ((hash & 0xfff00000) | length << 12) << 1;
    for (entry = dictionary->buckets[hash & 0x1fffff]; entry; entry = entry->next) {
        if (entry->tag) {
            if (entry->tag == tag)
                return entry;
            if (key < (entry->keyAndBlock & 0xffffe000))
                return 0;
            if (key == (entry->keyAndBlock & 0xffffe000)) {
                order = strncmp(entry->tag, tag, length);
                if (order == 0)
                    return entry;
                if (order > 0)
                    return 0;
            }
        }
    }
    return 0;
}
