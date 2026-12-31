/* Diction.h -- the dictionary of tags: a world's table from an object's tag to the object (its type and its number in the world's
   list of that type). "Diction" is a hint from the Mac client's file list (SRC/database/Diction.c); nothing in this DLL names the
   file. The meanings come from the exported functions that use a field. The dictionary's name is the PPC client's (_t3dGetDictionaryEntry,
   here 0x100121d0, takes a _T3D_tagDICTIONARY and a tag), the entry's the Mac and PPC clients'
   (t3dSetEntityFlagOff, here 0x10012290, takes a world, a _T3D_tagDICTENTRY and flags); the block's and the
   fields' are ours. */
#ifndef DICTION_H
#define DICTION_H

#include <string.h>
#include "Object.h"

typedef struct _T3D_tagDICTENTRY {          /* 0x10 bytes. 0x10011ec0 */
    struct _T3D_tagDICTENTRY* next;         /* 0x00 the next in its bucket, in the order of keyAndBlock, then of the tags */
    const char* tag;                        /* 0x04 the object's own; 0: free */
    unsigned int typeAndNumber;             /* 0x08 the object's type << 24 | its number in the world's list of that type */
    unsigned int keyAndBlock;               /* 0x0C bits 13 up: the key (the tag's length and bits 20 to 30 of its hash); below: the block */
} T3D_DICTENTRY;

typedef struct DictionaryBlock {            /* 8 bytes */
    T3D_DICTENTRY* entries;                 /* 0x00 1000 of them, made when first needed */
    unsigned int firstFree;                 /* 0x04 the one given out next: the one freed last, or the next free one behind it; 1000: counted as full */
} DictionaryBlock;

typedef struct _T3D_tagDICTIONARY {         /* 0x810008 bytes. 0x10011e60 */
    int numEntries;                         /* 0x00 */
    DictionaryBlock blocks[0x2000];         /* 0x04 */
    unsigned int firstBlock;                /* 0x10004 the block to look in first */
    T3D_DICTENTRY* buckets[0x200000];       /* 0x10008 by the low 21 bits of the hash */
} T3D_DICTIONARY;

extern unsigned int crc_32_tab[256];        /* 0x100da4dc: the CRC table the tags are hashed with (lowest bit first); the name is the Mac
                                               client's, whose Diction.c has it too */

/* the hash of a tag (each of the three functions has this code). The character is read into its own variable before an empty
   statement: written as one expression, the compiler works the xor in bytes (mov al / and 0xff on both sides), while the DLL
   sign-extends the character and masks once after the xor */
#define HASH_TAG(hash, tag, i) \
    hash = 0xffffffff; \
    for (i = 0; i < (int)strlen(tag); ) { \
        int c = tag[i++]; \
        do { } while (0); \
        hash = hash >> 8 ^ crc_32_tab[(c ^ hash) & 0xff]; \
    }

int __cdecl t3dCreateDictionary(T3D_WORLD* world);                                  /* 0x10011e60 */
T3D_DICTENTRY* __cdecl _t3dGetNextDictionaryEntry(T3D_DICTIONARY* dictionary);      /* 0x10011ec0 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);                /* 0x10011f70 */
T3D_DICTENTRY* __cdecl _t3dGetDictionaryEntry(T3D_DICTIONARY* dictionary, const char* tag); /* 0x100121d0 */
int __cdecl t3dSetEntityFlagOff(T3D_WORLD* world, T3D_DICTENTRY* entry, unsigned int flags); /* 0x10012290 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);        /* 0x10012860 */
void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);       /* 0x10012980 */
int __cdecl t3dDestroyDictionary(T3D_WORLD* world);                                 /* 0x10012d30 */

#endif
