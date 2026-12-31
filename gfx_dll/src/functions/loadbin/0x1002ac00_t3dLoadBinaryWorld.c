/* 0x1002ac00 _t3dLoadBinaryWorld: loads a binary world (.wld) file. Named as in the Mac and PPC clients, t3dLoadWorldFile here before.
   "loadbin" is a hint from the Mac client's file list (its neighbour t3dWorldLoadOptimization 0x1002b4c0); nothing in
   this DLL names the file, and nothing tells C from C++ here: the same text compiled as C++ has the same bytes.
   Returns 0 or an error; -49830 (0xffff3d5a), "not a binary world file", makes t3dParseReadWorld parse it as text.
   -49829: another version; -49828: no .VIS file, which must be in the pack, with at most nine characters before the dot; -49858: all
   else, also a world that has regions already. Three mistakes of the DLL's own: a file name of more than 203 characters runs over
   `lower`; after an error in a fragment the texture cache's file stays open; and when the file has regions, but none was made before the
   error, the memory for the region numbers is freed here, and the next t3dFlushWorld 0x100239d0 or t3dDestroyWorld 0x10025720 frees it
   once more.
   The first two inline functions are the PPC client's, with its names; the third, readFragments, is our own cut: the bytes ask for it. */
#include <string.h>
#include "WorldFile.h"
#include "Zoneapi.h"

typedef struct BinaryWorldHeader {
    char magic[4];                      /* "\x02=PT" */
    unsigned int version;               /* 0x04: 0x15500, or 0x1000 in its upper half: the newer form, whose meshes have their texture
                                           coordinates as floats (0x1002f260); bit 0: there is a .VIS file */
    unsigned int numFragments;          /* 0x08 */
    unsigned int numRegions;            /* 0x0C */
    unsigned int maxFragmentSize;       /* 0x10: size of the largest fragment */
    unsigned int stringTableSize;       /* 0x14 */
    unsigned int numStrings;            /* 0x18: how many the string table has, in most of the game's files without the empty first one;
                                           not used here */
} BinaryWorldHeader;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
FastFile* __cdecl t3dFastFileOpen(FastFilePack* pack, const char* name);  /* 0x1002a150 */
int __cdecl t3dFastFileClose(FastFile* file);                                /* 0x1002a2e0 */
int __cdecl t3dFastFileRead(FastFile* file, void* to, int size);             /* 0x1002a320 */
int __cdecl t3dFastFileGetEOF(FastFile* file);                               /* 0x1002a580 */
__declspec(dllimport) int __stdcall CloseHandle(void* handle);
int __cdecl _t3dReadDataFromBinaryFile(T3D_BINARYLOADCONTEXT* file, void* to, unsigned int size);    /* 0x1002b140 */
void __cdecl _t3dParseBinaryCopyAndDecode(void* to, const void* from, unsigned int size);            /* 0x1002b440 */
void* __cdecl _t3dReadBinaryWorldObject(T3D_BINARYLOADCONTEXT* file);                     /* 0x1002b4e0 */
void __cdecl _t3dCleanUpDetailPaletteInfo(T3D_WORLD* world);                        /* 0x1000e870 */
void __cdecl NewTextureCacheFile(const char* name);                           /* 0x1003f140 */
void __cdecl CloseTexCache(void);                                                /* 0x1003ea90 */
void __cdecl t3dDPVSAddRegion(T3D_WORLD* world, T3D_REGION* region);       /* 0x1007edf0 */
void __cdecl t3dDPVSSetResetFlag(T3D_WORLD* world, int reset);                  /* 0x1007e960 */
extern unsigned int Persistant;                                            /* 0x102089c4 */

/* reads NAME.VIS, from the same archive */
static __inline int _t3dParseBinaryCreateVisPool(T3D_BINARYLOADCONTEXT* file, VisPool** to)
{
    char name[14];
    char* dot;
    FastFile* packed;
    VisPool* vis;
    unsigned int size;

    strncpy(name, file->name, sizeof(name) - 1);
    name[sizeof(name) - 1] = 0;
    dot = strrchr(name, '.');
    if (!dot || dot - name > sizeof(name) - sizeof(".VIS"))
        return -49828;
    memcpy(dot, ".VIS", sizeof(".VIS"));
    if (!file->packFile)
        return -49828;
    packed = t3dFastFileOpen(file->packFile, name);
    if (!packed)
        return -49828;
    vis = (VisPool*)t3dAllocateMemory(sizeof(VisPool));
    if (!vis) {
        t3dFastFileClose(packed);
        return -49828;
    }
    vis->field_00 = 0;
    vis->handle = 0;
    vis->bKeep = 0;
    size = t3dFastFileGetEOF(packed);
    vis->data = t3dAllocateMemory(size);
    if (!vis->data) {
        t3dFastFileClose(packed);
        t3dFreeMemory(vis);
        return -49828;
    }
    t3dFastFileRead(packed, vis->data, size);
    t3dFastFileClose(packed);
    *to = vis;
    return 0;
}

/* the header, the .VIS file and the string table */
static __inline int _t3dReadBinaryWorldHeader(T3D_BINARYLOADCONTEXT* file)
{
    BinaryWorldHeader header;
    int result = _t3dReadDataFromBinaryFile(file, &header, sizeof(header));

    if (result)
        goto done;
    if (strncmp(header.magic, "\x02=PT", 4) != 0) {
        result = -49830;
        goto done;
    }
    if ((header.version & 0xffff0000) != 0x10000000 && (header.version & 0xfffffffe) != 0x15500) {
        result = -49829;
        goto done;
    }
    file->version = header.version;
    file->numFragments = header.numFragments;
    file->numRegions = header.numRegions;
    file->fragmentRoom = header.maxFragmentSize;
    file->visPool = 0;
    file->visData = 0;
    if (header.version & 1) {
        result = _t3dParseBinaryCreateVisPool(file, &file->visPool);
        if (result)
            goto done;
        file->visData = file->visPool->data;
    }
    if (header.stringTableSize > 0) {
        file->stringTable = (char*)t3dAllocateMemory(header.stringTableSize);
        if (!file->stringTable) {
            result = -49858;
            goto done;
        }
        result = _t3dReadDataFromBinaryFile(file, file->stringTable, header.stringTableSize);
        if (result) {
            t3dFreeMemory(file->stringTable);
            file->stringTable = 0;
            goto done;
        }
        _t3dParseBinaryCopyAndDecode(file->stringTable, file->stringTable, header.stringTableSize);
    }
done:
    return result;
}

/* the fragments */
static __inline int readFragments(T3D_BINARYLOADCONTEXT* file, T3D_WORLD* world, int result)
{
    unsigned int i;

    if (result)
        return result;
    file->objects = (void**)t3dAllocateMemory(file->numFragments * 4 + 4);
    if (!file->objects)
        return -49858;
    file->objects[0] = 0;
    if (file->fragmentRoom > 0) {
        file->fragment = t3dAllocateMemory(file->fragmentRoom);
        if (!file->fragment)
            return -49858;
    }
    file->numRegionsMade = 0;
    if (file->numRegions > 0) {
        if (world->numRegions > 0)
            return -49858;
        file->regions = t3dAllocateMemory(file->numRegions * sizeof(T3D_REGION));
        if (!file->regions)
            return -49858;
        world->regionNumberMemory = t3dAllocateMemory(file->numRegions * 4);
        if (!world->regionNumberMemory)
            return -49858;
        _t3dCleanUpDetailPaletteInfo(world);
    }
    NewTextureCacheFile(file->name);
    i = 1;
    while (i <= file->numFragments) {
        void* object = _t3dReadBinaryWorldObject(file);
        if (!object)
            return -49858;
        if (object == (void*)1) {       /* left out */
            file->objects[i++] = 0;
        } else {
            file->objects[i++] = object;
            if (file->callback)
                file->callback(file->callbackData, 1, i - 1, file->numFragments);
        }
    }
    CloseTexCache();
    return result;
}

int __cdecl _t3dLoadBinaryWorld(const char* name, T3D_WORLD* world, FastFilePack* pack, unsigned int flags,
                             WorldLoadCallback callback, void* data)   /* 0x1002ac00 */
{
    T3D_BINARYLOADCONTEXT file;
    char lower[204];
    VisPool* vis;
    unsigned int i;
    int result;

    Persistant = flags;
    file.name = name;
    file.world = world;
    file.packFile = pack;
    if (!world->readBuffer)
        world->readBuffer = t3dAllocateMemory(0xfa000);     /* BUFFER_SIZE of 0x1002b140 */
    file.buffer = world->readBuffer;
    file.loadFlags = flags;
    file.callback = callback;
    file.callbackData = data;
    file.packedFile = 0;
    file.readPosition = 0;
    file.bytesWaiting = 0;
    file.bEndOfFile = 0;
    file.bClosed = 0;
    file.stringTable = 0;
    file.objects = 0;
    file.fragment = 0;
    file.regions = 0;
    file.visPool = 0;
    file.bitmapFlags = 0;
    strcpy(lower, name);
    strlwr(lower);      /* the old name, from OLDNAMES.LIB: the DLL has __strlwr behind everything else of the C library */
    if (strstr(lower, "_chr") || strstr(lower, "equip"))
        file.bitmapFlags |= 0x80;

    result = _t3dReadBinaryWorldHeader(&file);
    result = readFragments(&file, world, result);

    file.bEndOfFile = 1;
    if (file.regions && world->regionList && world->regionList[0] == file.regions) {
        for (i = 0; i < world->numRegions; i++) {
            if (world->regionList[i])
                t3dDPVSAddRegion(world, world->regionList[i]);
        }
        t3dDPVSSetResetFlag(world, 1);
    }
    if (file.regions && world->regionList[0] != file.regions) {
        t3dFreeMemory(file.regions);
        if (world->regionNumberMemory)
            t3dFreeMemory(world->regionNumberMemory);
    }
    if (file.fragment)
        t3dFreeMemory(file.fragment);
    if (file.objects)
        t3dFreeMemory(file.objects);
    if (file.stringTable)
        t3dFreeMemory(file.stringTable);
    vis = file.visPool;
    if (vis && vis->bKeep == 0) {
        if (vis->data)
            t3dFreeMemory(vis->data);
        if (vis->handle)
            CloseHandle(vis->handle);
        t3dFreeMemory(vis);
    }
    return result;
}
