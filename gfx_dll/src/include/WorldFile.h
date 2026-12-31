/* WorldFile.h -- a binary world (.wld) file while it is being loaded: the records that _t3dLoadBinaryWorld 0x1002ac00 and the fragment
   readers 0x1002b140..0x1002fdf0 share. Each reader gives the object it made; NULL ends the loading. The load context's name is the
   Mac and PPC clients'; the other names are ours, and the inline functions are our own cut. */
#ifndef WORLDFILE_H
#define WORLDFILE_H

#include "Object.h"

typedef struct FastFilePack FastFilePack;   /* an open pack file, FastFile.h */
typedef struct FastFile FastFile;           /* an open file inside a pack, FastFile.h */

typedef struct VisPool {                /* the .VIS file that goes with the world file; "vis pool" is the PPC client's word
                                           (_t3dParseBinaryCreateVisPool makes it) */
    int field_00;                       /* 0x00 only ever set to 0, in the PPC client too, and nothing reads it */
    void* handle;                       /* 0x04 a Windows handle to close at the end; only ever set to 0, so there never is one */
    int bKeep;                          /* 0x08 not 0: _t3dLoadBinaryWorld doesn't free it at the end; only ever set to 0, so it always does */
    void* data;                         /* 0x0C its contents */
} VisPool;

/* told how far the loading is. alwaysOne is 1 in every call; the game never gives a callback, so nothing
   shows what it stands for. done: how many fragments, or in a text file
   objects, are read; count: how many there are, and 0 in a text file, where that is not known */
typedef void (__cdecl *WorldLoadCallback)(void* data, int alwaysOne, unsigned int done, unsigned int count);

/* the name is the Mac and PPC clients' (_t3dParseBinaryRenderInfo takes it); the fields' names are ours */
typedef struct _T3D_BINARYLOADCONTEXT {
    const char* name;                   /* 0x00 the file's */
    T3D_WORLD* world;                   /* 0x04 */
    FastFilePack* packFile;             /* 0x08 the pack it is in, or 0 */
    FastFile* packedFile;               /* 0x0C the open file in it */
    unsigned int readPosition;          /* 0x10 where in buffer it goes on reading */
    unsigned int bytesWaiting;          /* 0x14 how many bytes in buffer are not read yet */
    int bEndOfFile;                     /* 0x18 */
    int bClosed;                        /* 0x1C _t3dReadDataFromBinaryFile has closed the file; nothing reads this */
    unsigned int version;               /* 0x20 the header's */
    char* stringTable;                  /* 0x24 */
    void* buffer;                       /* 0x28 the read buffer */
    unsigned int fragmentRoom;          /* 0x2C how many bytes fragment has room for */
    unsigned int fragmentSize;          /* 0x30 how many of them are used; nothing reads this */
    void* fragment;                     /* 0x34 the fragment being read */
    unsigned int numFragments;          /* 0x38 */
    void** objects;                     /* 0x3C what each fragment made, from 1 */
    unsigned int numRegions;            /* 0x40 */
    unsigned int numRegionsMade;        /* 0x44 */
    struct T3D_REGION* regions;         /* 0x48 all of them, in one piece of memory (Zoneapi.h) */
    void* visData;                      /* 0x4C the .VIS file's contents; nothing reads this */
    VisPool* visPool;                   /* 0x50 */
    unsigned int loadFlags;             /* 0x54 _t3dLoadBinaryWorld's flags; when they are not 0, all that the file makes gets flag 0x10 (Object.h) */
    WorldLoadCallback callback;         /* 0x58 */
    void* callbackData;                 /* 0x5C */
    unsigned int bitmapFlags;           /* 0x60 0x80 when the name has "_chr" or "equip" in it: its bitmaps get that flag */
} T3D_BINARYLOADCONTEXT;

void* __cdecl t3dGetPointerFromDictionary(T3D_WORLD* world, const char* tag);               /* 0x10012980 */
int __cdecl t3dSetObjectTag(T3D_WORLD* world, void* object, const char* tag);               /* 0x1001d500 */
int __cdecl t3dAddEntryToDictionary(T3D_WORLD* world, void* object);                        /* 0x10011f70 */

/* what a fragment's reference stands for: an earlier fragment's object, or (negative) a tag in the string table */
static __inline void* getReference(T3D_BINARYLOADCONTEXT* file, int reference)
{
    return reference < 0 ? t3dGetPointerFromDictionary(file->world, file->stringTable - reference) : file->objects[reference];
}

/* a fragment's tag: a negative offset into the string table, or none */
static __inline const char* getFragmentTag(T3D_BINARYLOADCONTEXT* file, int tag)
{
    return tag < 0 ? file->stringTable - tag : 0;
}

static __inline void setFragmentTag(T3D_BINARYLOADCONTEXT* file, void* object, int tag)
{
    if (tag) {
        if (!t3dSetObjectTag(file->world, object, getFragmentTag(file, tag)))
            t3dAddEntryToDictionary(file->world, object);
    }
}

#endif
