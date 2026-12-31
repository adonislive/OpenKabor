/* 0x10011f70 t3dAddEntryToDictionary: puts an object's tag into the world's dictionary and sets the object's flag 1. Gives 0, also when
   the same tag is there already; then this object stays out. -1 if the world has no dictionary, -2 if objects of this type have no tag,
   -3 if the object is in already, -4 if it has no tag. The DLL's own mistake: with no free entry left (8192000 tags) it would crash or
   never end. */
/* Which forms the source needs:
   - each case of the switch sets index, tag and flags itself. The compiler merges the cases after it has picked registers, so the many
     uses are what puts these three in registers for the whole function;
   - the hash made by an inline function (its name is ours);
   - the key written out in both comparisons as well as into its variable;
   - the code that puts the new entry in front of an entry written out in both branches that need it. */
#include "Diction.h"

/* bits 13 up of an entry: the top 11 bits of the hash that are left after the shift, then the length */
#define TAG_KEY(hash, length) ((((hash) & 0xfff00000) | (length) << 12) << 1)

static __inline unsigned int hashTag(const char* tag)
{
    unsigned int hash;
    int i;

    HASH_TAG(hash, tag, i);
    return hash;
}

int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object)   /* 0x10011f70 */
{
    T3D_OBJECT* header = (T3D_OBJECT*)object;         /* what every object begins with */
    T3D_DICTIONARY* dictionary = (T3D_DICTIONARY*)world->dictionary;
    T3D_DICTENTRY** bucket;
    T3D_DICTENTRY* entry;
    T3D_DICTENTRY* previous;
    T3D_DICTENTRY* added;
    const char* tag;
    unsigned int index;
    unsigned int* flags;
    unsigned int length;
    unsigned int hash;
    unsigned int key;
    int type;
    int order;

    if (!dictionary)
        return -1;
    type = header->type;
    switch (type) {
    EACH_TAGGED(index = (unsigned int)header->numberOrTag; tag = header->tag; flags = &header->flags; break;)
    default:
        return -2;
    }
    if (*flags & 1)
        return -3;
    if (!tag)
        return -4;
    length = strlen(tag);
    hash = hashTag(tag);
    key = TAG_KEY(hash, length);
    bucket = &dictionary->buckets[hash & 0x1fffff];
    previous = 0;
    added = 0;
    entry = *bucket;
    while (!added) {
        if (!entry) {
            added = _t3dGetNextDictionaryEntry(dictionary);
            added->next = 0;
            if (previous)
                previous->next = added;
        } else {
            if (entry->tag == tag)
                return 0;
            if (TAG_KEY(hash, length) < (entry->keyAndBlock & 0xffffe000)) {
                added = _t3dGetNextDictionaryEntry(dictionary);
                if (added) {
                    added->next = entry;
                    if (previous)
                        previous->next = added;
                }
            } else if (TAG_KEY(hash, length) > (entry->keyAndBlock & 0xffffe000)) {
                previous = entry;
                entry = entry->next;
            } else {
                order = strncmp(entry->tag, tag, length);
                if (order > 0) {
                    added = _t3dGetNextDictionaryEntry(dictionary);
                    if (added) {
                        added->next = entry;
                        if (previous)
                            previous->next = added;
                    }
                } else {
                    if (order >= 0)
                        return 0;
                    previous = entry;
                    entry = entry->next;
                }
            }
        }
    }
    if (!previous)
        *bucket = added;
    added->keyAndBlock = (added->keyAndBlock & 0x1fff) | key;
    added->tag = tag;
    added->typeAndNumber = type << 24 | index;
    *flags |= 1;
    dictionary->numEntries++;
    return 0;
}
