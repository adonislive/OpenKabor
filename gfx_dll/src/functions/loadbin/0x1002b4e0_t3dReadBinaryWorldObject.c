/* 0x1002b4e0 _t3dReadBinaryWorldObject: reads the world file's next fragment and makes what it describes. Gives that; 1 for one
   that is left out, 0xdddddddd for the ambient color, which is no object, NULL when the file ends too early, for a type it does not know,
   and when what it describes can't be made. */
#include <string.h>
#include "t3dParseBinaryRenderInfo.h"
#include "Zoneapi.h"
#include "Ssprite.h"
#include "2dsprite.h"
#include "T3dbminfo.h"

typedef struct FragmentHeader {
    unsigned int size;
    unsigned int type;                  /* 0x04 */
} FragmentHeader;

typedef struct BinaryBMInfo {           /* type 3: a bitmap: the file of its picture and, if any, its detail textures */
    int tag;
    unsigned int numMoreNames;          /* 0x04: how many names after the first; what they are for: t3dDefineBMInfoMIPMapped 0x1000edd0 */
    unsigned short fileNameLength;      /* 0x08: of fileName */
    char fileName[2];                   /* 0x0A: the first file name; then length and name of each other one */
} BinaryBMInfo;

typedef struct BinarySimpleSpriteDef {  /* type 4: a simple sprite's definition */
    int tag;
    unsigned int flags;                 /* 0x04: 4, 8: what data begins with; 0x40: it skips frames when it is late */
    unsigned int numFrames;             /* 0x08 */
    int data[1];                        /* 0x0C: 4: the current frame, 8: the update interval; then the frames */
} BinarySimpleSpriteDef;

typedef struct BinarySimpleSpriteInst { /* type 5: a simple sprite */
    int tag;
    int definition;                     /* 0x04 */
    unsigned int flags;                 /* 0x08: 0x10: 0x40 says whether it skips frames when it is late; else that is as in the definition */
} BinarySimpleSpriteInst;

typedef struct Binary2DSpriteDef {      /* type 6: a 2D sprite's definition */
    int tag;
    unsigned int flags;                 /* 0x04: 0x80, 1, 2, 4, 8: what data begins with; 0x40: it skips frames when it is late */
    unsigned int numFrames;             /* 0x08: how many for each heading */
    unsigned int numPitchViews;         /* 0x0C */
    float horizontalScale;              /* 0x10 */
    float verticalScale;                /* 0x14 */
    int collisionVolume;                /* 0x18 */
    int data[1];                        /* 0x1C: 0x80: the depth, 1: the center, 2: the radius, 4: the current frame, 8: the update interval;
                                           then the pitches with their headings and frames, and how it is drawn */
} Binary2DSpriteDef;

typedef struct BinarySphere {           /* type 0x16: a sphere */
    int tag;                            /* by its place, as in the others; not used here, and 0 in all of the game's files */
    float radius;                       /* 0x04 */
} BinarySphere;

void* __cdecl t3dAllocateMemory(unsigned int size);                                              /* 0x10081140 */
void* __cdecl s3dAllocateMemoryFromPool(T3D_WORLD* world, unsigned int size, int kind);   /* 0x1001fcf0 */
int __cdecl _t3dReadDataFromBinaryFile(T3D_BINARYLOADCONTEXT* file, void* to, unsigned int size);                 /* 0x1002b140 */
void __cdecl _t3dParseBinaryCopyAndDecode(void* to, const void* from, unsigned int size);                         /* 0x1002b440 */
unsigned int __cdecl s3dCalcBMInfoAllocSize(const char* tag, unsigned int count, char** names, FastFilePack* pack);   /* 0x1000eb30 */
T3D_tagBMINFO** __cdecl t3dDefineBMInfoMIPMapped(T3D_WORLD* world, void* memory, const char* tag, unsigned int count, char** names,
                                                   FastFilePack* pack, int bMipMapped);       /* 0x1000edd0 */
unsigned int __cdecl s3dCalcSimpleSpriteDefAllocSize(const char* tag, unsigned int numFrames);       /* 0x10022700 */
SimpleSpriteDefinition* __cdecl t3dDefineSimpleSprite(T3D_WORLD* world, void* memory, const char* tag, unsigned int numFrames, void** bmInfoList,
                                                        unsigned int currentFrame, int updateInterval, int skipFrames);   /* 0x10022730 */
unsigned int __cdecl s3dCalcSimpleSpriteAllocSize(const char* tag);                              /* 0x10022a40 */
T3D_OBJECT* __cdecl t3dCreateSimpleSprite(T3D_WORLD* world, void* memory, const char* tag, void* definition);   /* 0x10022a60 */
int __cdecl t3dSetSimpleSpriteSkipFrames(T3D_OBJECT* sprite, int skip);                              /* 0x10011e30 */
float __cdecl _t3dParseCompute2DSpriteBoundingRadius(const T3D_XYZ* center, const float* size, float depth);    /* 0x1003e950 */
Sprite2DDefinition* __cdecl _t3dDefine2DSprite(T3D_WORLD* world, const char* tag, unsigned int frames, unsigned int count, SpritePitch* pitches,
    float horizontal, float vertical, float depth, T3D_RENDERINFO* render, unsigned int first, unsigned int interval,
    unsigned int skip, const T3D_XYZ* center, void* volume, float radius);   /* 0x10009040 */
void* __cdecl t3dCreateSphere(float radius);                                                     /* 0x10024ca0 */
void __cdecl s3dSetWorldConstantAmbient(T3D_WORLD* world, void* color);                     /* 0x10028740 */
void* __cdecl _t3dParseBinary2DSpriteInst(T3D_BINARYLOADCONTEXT* file);                           /* 0x1002c2f0 */
void* __cdecl _t3dParseBinaryBlitSpriteDef(T3D_BINARYLOADCONTEXT* file);                /* 0x1002c380 */
void* __cdecl _t3dParseBinaryBlitSpriteInst(T3D_BINARYLOADCONTEXT* file);                /* 0x1002c400 */
void* __cdecl _t3dParseBinary3DSpriteDef(T3D_BINARYLOADCONTEXT* file);              /* 0x1002c490 */
void* __cdecl _t3dParseBinary3DSpriteInst(T3D_BINARYLOADCONTEXT* file);                           /* 0x1002c880 */
void* __cdecl _t3dParseBinaryCompositeSpriteDef(T3D_BINARYLOADCONTEXT* file);              /* 0x1002c910 */
void* __cdecl _t3dParseBinaryCompositeSpriteInst(T3D_BINARYLOADCONTEXT* file);                    /* 0x1002caf0 */
void* __cdecl _t3dParseBinaryHierarchicalSpriteDef(T3D_BINARYLOADCONTEXT* file);        /* 0x1002cb80 */
void* __cdecl _t3dParseBinaryHierarchicalSpriteInst(T3D_BINARYLOADCONTEXT* file);        /* 0x1002ce40 */
void* __cdecl _t3dParseBinaryTrackDef(void* context);                          /* 0x1002cee0 */
void* __cdecl _t3dParseBinaryTrackInst(T3D_BINARYLOADCONTEXT* file);               /* 0x1002d840 */
void* __cdecl _t3dParseBinaryActorDef(T3D_BINARYLOADCONTEXT* file);                           /* 0x1002d930 */
void* __cdecl _t3dParseBinaryActorInst(T3D_BINARYLOADCONTEXT* file);                                /* 0x1002dc10 */
void* __cdecl _t3dParseBinaryPolyhedronDef(T3D_BINARYLOADCONTEXT* file);                /* 0x1002deb0 */
void* __cdecl _t3dParseBinaryPolyhedronInst(T3D_BINARYLOADCONTEXT* file);                /* 0x1002e1e0 */
void* __cdecl _t3dParseBinarySphereListDef(T3D_BINARYLOADCONTEXT* file);                /* 0x1002e250 */
void* __cdecl _t3dParseBinarySphereListInst(T3D_BINARYLOADCONTEXT* file);                /* 0x1002e390 */
void* __cdecl _t3dParseBinaryLightDef(T3D_BINARYLOADCONTEXT* file);                     /* 0x1002e430 */
void* __cdecl _t3dParseBinaryLightInst(T3D_BINARYLOADCONTEXT* file);                     /* 0x1002e4e0 */
void* __cdecl _t3dParseBinaryPointLight(T3D_BINARYLOADCONTEXT* file);                         /* 0x1002e570 */
void* __cdecl _t3dParseBinaryPointLightOld(T3D_BINARYLOADCONTEXT* file);                  /* 0x1002e6a0 */
void* __cdecl _t3dParseBinaryDirectionalLight(T3D_BINARYLOADCONTEXT* file);          /* 0x1002e730 */
void* __cdecl _t3dParseBinaryDirectionalLightOld(T3D_BINARYLOADCONTEXT* file);          /* 0x1002e800 */
void* __cdecl _t3dParseBinaryAmbientLight(T3D_BINARYLOADCONTEXT* file);                                  /* 0x1002e8c0 */
void* __cdecl _t3dParseBinaryWorldTree(T3D_BINARYLOADCONTEXT* file);                            /* 0x1002e980 */
T3D_REGION* __cdecl _t3dParseBinaryRegion(T3D_BINARYLOADCONTEXT* file);                       /* 0x1002ea60 */
void* __cdecl _t3dParseBinaryZone(T3D_BINARYLOADCONTEXT* file);                               /* 0x1002ee50 */
void* __cdecl _t3dParseBinaryDMSpriteDef(T3D_BINARYLOADCONTEXT* file);                              /* 0x1002ef40 */
void* __cdecl _t3dParseBinaryDMSpriteDef2(T3D_BINARYLOADCONTEXT* file);                                /* 0x1002f260 */
void* __cdecl _t3dParseBinaryPCloudDef(T3D_BINARYLOADCONTEXT* file);                      /* 0x1002f690 */
void* __cdecl _t3dParseBinaryDMSpriteInst(T3D_BINARYLOADCONTEXT* file);                         /* 0x1002f780 */
void* __cdecl _t3dParseBinaryDMTrackDef(T3D_BINARYLOADCONTEXT* file);                   /* 0x1002f810 */
void* __cdecl _t3dParseBinaryDMTrackDef2(T3D_BINARYLOADCONTEXT* file);                           /* 0x1002f8c0 */
void* __cdecl _t3dParseBinaryDMTrackInst(T3D_BINARYLOADCONTEXT* file);                   /* 0x1002f920 */
void* __cdecl _t3dParseBinaryDMRGBTrackDef(T3D_BINARYLOADCONTEXT* file);                /* 0x1002f9b0 */
void* __cdecl _t3dParseBinaryDMRGBTrackInst(T3D_BINARYLOADCONTEXT* file);                /* 0x1002fc00 */
void* __cdecl _t3dParseBinaryMaterialDef(void* context);                            /* 0x1002fc90 */
void* __cdecl _t3dParseBinaryMaterialPal(T3D_BINARYLOADCONTEXT* file);                    /* 0x1002fdf0 */

/* type 1: the name of the world's palette file */
static __inline void* readPalette(T3D_BINARYLOADCONTEXT* file)
{
    unsigned short* data = (unsigned short*)file->fragment;
    void* palette = t3dAllocateMemory(*data);
    unsigned int size;

    if (palette) {
        if (file->world->defaultPaletteFileName)
            t3dFreeMemory(file->world->defaultPaletteFileName);
        size = *data++;
        _t3dParseBinaryCopyAndDecode(palette, data, size);
        file->world->defaultPaletteFileName = palette;
    }
    return palette;
}

/* type 2: the world's user data */
static __inline void* readUserData(T3D_BINARYLOADCONTEXT* file)
{
    unsigned int* data = (unsigned int*)file->fragment;
    void* userData = t3dAllocateMemory(*data);
    unsigned int size;

    if (userData) {
        size = *data++;
        _t3dParseBinaryCopyAndDecode(userData, data, size);
        if (file->world->userData)
            t3dFreeMemory(file->world->userData);
        file->world->userData = userData;
    }
    return userData;
}

/* type 3: a bitmap; with more than 15 names after the first all of those are left out (the game's files have 11 at most) */
static __inline T3D_tagBMINFO* _t3dParseBinaryBMInfo(T3D_BINARYLOADCONTEXT* file)
{
    BinaryBMInfo* fragment = (BinaryBMInfo*)file->fragment;
    T3D_tagBMINFO* definition = 0;
    void* memory = 0;
    T3D_tagBMINFO** result;
    char* names[16];
    unsigned int i, size;
    unsigned short length;
    char* name;

    _t3dParseBinaryCopyAndDecode(fragment->fileName, fragment->fileName, fragment->fileNameLength);
    if (fragment->numMoreNames) {
        name = fragment->fileName + fragment->fileNameLength;
        if (fragment->numMoreNames < 16) {
            names[0] = fragment->fileName;
            for (i = 1; i <= fragment->numMoreNames; i++) {
                length = *(unsigned short*)name;
                name += 2;
                _t3dParseBinaryCopyAndDecode(name, name, length);
                names[i] = name;
                name += length;
            }
        } else
            fragment->numMoreNames = 0;
    }
    if (!fragment->numMoreNames)
        names[0] = fragment->fileName;
    size = s3dCalcBMInfoAllocSize(getFragmentTag(file, fragment->tag), fragment->numMoreNames + 1, names, file->packFile);
    if (size) {
        memory = s3dAllocateMemoryFromPool(file->world, size, file->loadFlags);
        if (!memory)
            goto done3;
    }
    result = t3dDefineBMInfoMIPMapped(file->world, memory, getFragmentTag(file, fragment->tag), fragment->numMoreNames + 1, names, file->packFile, 1);
    if (result) {
        definition = *result;
        if (file->loadFlags) {
            definition->flags |= 0x10;
            if (definition->detail && (definition->detailType == 2 || definition->detailType == 3))
                definition->detail->flags |= 0x10;
        }
        if (file->bitmapFlags & 0x80)
            definition->flags |= 0x80;
    } else
        definition = 0;
done3:
    return definition;
}

/* type 4: a simple sprite's definition */
static __inline SimpleSpriteDefinition* _t3dParseBinarySimpleSpriteDef(T3D_BINARYLOADCONTEXT* file)
{
    BinarySimpleSpriteDef* fragment = (BinarySimpleSpriteDef*)file->fragment;
    SimpleSpriteDefinition* definition = 0;
    int* data = fragment->data;
    int currentFrame, updateInterval;
    void* memory;
    void** frames;
    void** end;

    if (fragment->flags & 4)
        currentFrame = *data++;
    else
        currentFrame = 0;
    if (fragment->flags & 8)
        updateInterval = *data++;
    else
        updateInterval = 1;
    frames = (void**)data;
    for (end = (void**)data + fragment->numFrames; (void**)data < end; data++)
        *(void***)data = file->world->bmInfoList + ((T3D_tagBMINFO*)getReference(file, *data))->number;
    memory = s3dAllocateMemoryFromPool(file->world, s3dCalcSimpleSpriteDefAllocSize(getFragmentTag(file, fragment->tag), fragment->numFrames),
                                       file->loadFlags);
    if (memory) {
        definition = t3dDefineSimpleSprite(file->world, memory, getFragmentTag(file, fragment->tag), fragment->numFrames, frames,
                                           currentFrame, updateInterval, (fragment->flags >> 6) & 1);
        if (definition) {
            if (file->loadFlags) {
                definition->flags |= 0x10;
                definition->defaultInstance->flags |= 0x10;
            }
        }
    }
    return definition;
}

/* type 5: a simple sprite */
static __inline T3D_OBJECT* _t3dParseBinarySimpleSpriteInst(T3D_BINARYLOADCONTEXT* file)
{
    T3D_OBJECT* sprite = 0;
    const char* tag = 0;
    BinarySimpleSpriteInst* fragment = (BinarySimpleSpriteInst*)file->fragment;
    void* memory;
    unsigned int size;

    if (fragment->tag)
        tag = getFragmentTag(file, fragment->tag);
    size = s3dCalcSimpleSpriteAllocSize(tag);
    memory = s3dAllocateMemoryFromPool(file->world, size, file->loadFlags);
    if (memory) {
        sprite = t3dCreateSimpleSprite(file->world, memory, tag, getReference(file, fragment->definition));
        if (sprite) {
            if (fragment->flags & 0x10)
                t3dSetSimpleSpriteSkipFrames(sprite, (fragment->flags >> 6) & 1);
            if (file->loadFlags)
                sprite->flags |= 0x10;
        }
    }
    return sprite;
}

/* type 6: a 2D sprite's definition */
static __forceinline Sprite2DDefinition* _t3dParseBinary2DSpriteDef(T3D_BINARYLOADCONTEXT* file)
{
    Binary2DSpriteDef* fragment = (Binary2DSpriteDef*)file->fragment;
    Sprite2DDefinition* definition;
    char* data = (char*)fragment->data;
    void* volume;
    float depth, radius;
    T3D_XYZ center;
    int currentFrame, updateInterval;
    SpritePitch* pitches;
    SpritePitch* pitch;
    SpritePitch* pitchEnd;
    SpriteHeading* heading;
    SpriteHeading* headingEnd;
    char* frameEnd;
    T3D_RENDERINFO info;

    if (fragment->collisionVolume)
        volume = getReference(file, fragment->collisionVolume);
    else
        volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
    if (fragment->flags & 0x80) {
        depth = *(float*)data;
        data += 4;
    } else
        depth = 1.0f;
    if (fragment->flags & 1) {
        center = *(T3D_XYZ*)data;
        data += 12;
    } else
        memset(&center, 0, sizeof(center));
    if (fragment->flags & 2) {
        radius = *(float*)data;
        data += 4;
    } else
        radius = _t3dParseCompute2DSpriteBoundingRadius(&center, &fragment->horizontalScale, depth);
    if (fragment->flags & 4) {
        currentFrame = *(int*)data;
        data += 4;
    } else
        currentFrame = 0;
    if (fragment->flags & 8) {
        updateInterval = *(int*)data;
        data += 4;
    } else
        updateInterval = 1;
    pitches = (SpritePitch*)t3dAllocateMemory(fragment->numPitchViews * sizeof(SpritePitch));
    if (!pitches) {
        definition = 0;
        goto done6;
    }
    for (pitch = pitches, pitchEnd = pitches + fragment->numPitchViews; pitch < pitchEnd; pitch++) {
        pitch->lastAngle = (float)*(int*)data;
        data += 4;
        pitch->numHeadingViews = *(unsigned int*)data;
        data += 4;
        if (pitch->numHeadingViews & 0x80000000) {
            pitch->numHeadingViews &= 0x7fffffff;
            pitch->topOrBottom = 1;
        } else
            pitch->topOrBottom = 0;
        pitch->headingViews = (SpriteHeading*)t3dAllocateMemory(pitch->numHeadingViews * sizeof(SpriteHeading));
        if (!pitch->headingViews) {
            for (pitch--; pitch >= pitches; pitch--)
                t3dFreeMemory(pitch->headingViews);
            t3dFreeMemory(pitches);
            definition = 0;
            goto done6;
        }
        for (heading = pitch->headingViews, headingEnd = heading + pitch->numHeadingViews; heading < headingEnd; heading++) {
            heading->lastAngle = (float)*(int*)data;
            data += 4;
            heading->bmInfoList = (T3D_OBJECT***)data;
            for (frameEnd = data + fragment->numFrames * 4; data < frameEnd; data += 4)
                *(void***)data = file->world->bmInfoList + ((T3D_tagBMINFO*)getReference(file, *(int*)data))->number;
        }
    }
    if (!_t3dParseBinaryRenderInfo(file, &data, &info)) {
        definition = _t3dDefine2DSprite(file->world, getFragmentTag(file, fragment->tag), fragment->numFrames, fragment->numPitchViews, pitches,
                                          fragment->horizontalScale, fragment->verticalScale, depth, &info, currentFrame, updateInterval,
                                          (fragment->flags >> 6) & 1, &center, volume, radius);
        if (!definition) {
            if (info.uvList)
                t3dFreeMemory(info.uvList);
        }
    } else
        definition = 0;
    if (!definition) {
        t3dDestroyVolume(file->world, volume);
        for (pitch = pitches; pitch < pitchEnd; pitch++)
            t3dFreeMemory(pitch->headingViews);
        t3dFreeMemory(pitches);
    } else if (file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
    }
done6:
    return definition;
}

/* type 0x16: a sphere */
static __inline void* readSphere(T3D_BINARYLOADCONTEXT* file)
{
    BinarySphere* fragment = (BinarySphere*)file->fragment;

    return t3dCreateSphere(fragment->radius);
}

void* __cdecl _t3dReadBinaryWorldObject(T3D_BINARYLOADCONTEXT* file)   /* 0x1002b4e0 */
{
    void* object = 0;
    FragmentHeader header;
    T3D_REGION* region;

    if (_t3dReadDataFromBinaryFile(file, &header, sizeof(header)))
        goto done;
    if (header.size > file->fragmentRoom) {
        if (file->fragment)
            t3dFreeMemory(file->fragment);
        file->fragment = t3dAllocateMemory(header.size);
        if (!file->fragment)
            goto done;
        file->fragmentRoom = header.size;
    }
    file->fragmentSize = header.size;
    if (_t3dReadDataFromBinaryFile(file, file->fragment, header.size))
        goto done;
    switch (header.type) {
    case 0x01: object = readPalette(file); break;
    case 0x02: object = readUserData(file); break;
    case 0x03: object = _t3dParseBinaryBMInfo(file); break;
    case 0x04: object = _t3dParseBinarySimpleSpriteDef(file); break;
    case 0x05: object = _t3dParseBinarySimpleSpriteInst(file); break;
    case 0x06: object = _t3dParseBinary2DSpriteDef(file); break;
    case 0x07: object = _t3dParseBinary2DSpriteInst(file); break;
    case 0x26: object = _t3dParseBinaryBlitSpriteDef(file); break;
    case 0x27: object = _t3dParseBinaryBlitSpriteInst(file); break;
    case 0x08: object = _t3dParseBinary3DSpriteDef(file); break;
    case 0x09: object = _t3dParseBinary3DSpriteInst(file); break;
    case 0x0E: object = _t3dParseBinaryCompositeSpriteDef(file); break;
    case 0x0F: object = _t3dParseBinaryCompositeSpriteInst(file); break;
    case 0x10: object = _t3dParseBinaryHierarchicalSpriteDef(file); break;
    case 0x11: object = _t3dParseBinaryHierarchicalSpriteInst(file); break;
    case 0x12: object = _t3dParseBinaryTrackDef(file); break;
    case 0x13: object = _t3dParseBinaryTrackInst(file); break;
    case 0x14: object = _t3dParseBinaryActorDef(file); break;
    case 0x15: object = _t3dParseBinaryActorInst(file); break;
    case 0x16: object = readSphere(file); break;
    case 0x17: object = _t3dParseBinaryPolyhedronDef(file); break;
    case 0x18: object = _t3dParseBinaryPolyhedronInst(file); break;
    case 0x19: object = _t3dParseBinarySphereListDef(file); break;
    case 0x1A: object = _t3dParseBinarySphereListInst(file); break;
    case 0x1B: object = _t3dParseBinaryLightDef(file); break;
    case 0x1C: object = _t3dParseBinaryLightInst(file); break;
    case 0x28: object = _t3dParseBinaryPointLight(file); break;
    case 0x1D: object = _t3dParseBinaryPointLightOld(file); break;
    case 0x2B: object = _t3dParseBinaryDirectionalLight(file); break;
    case 0x25: object = _t3dParseBinaryDirectionalLightOld(file); break;
    case 0x2A: object = _t3dParseBinaryAmbientLight(file); break;
    case 0x21: object = _t3dParseBinaryWorldTree(file); break;
    case 0x22: object = _t3dParseBinaryRegion(file); break;
    case 0x23:                          /* ACTIVEGEOMETRYREGION in a text world file (_t3dParseBinaryRegion 0x1002ea60) */
        region = _t3dParseBinaryRegion(file);
        if (region)
            region->dynamicInfo->type = 0x29;
        object = region;
        break;
    case 0x29: object = _t3dParseBinaryZone(file); break;
    case 0x2C: object = _t3dParseBinaryDMSpriteDef(file); break;
    case 0x36: object = _t3dParseBinaryDMSpriteDef2(file); break;
    case 0x2D: object = _t3dParseBinaryDMSpriteInst(file); break;
    case 0x2E: object = _t3dParseBinaryDMTrackDef(file); break;
    case 0x37: object = _t3dParseBinaryDMTrackDef2(file); break;
    case 0x2F: object = _t3dParseBinaryDMTrackInst(file); break;
    case 0x30: object = _t3dParseBinaryMaterialDef(file); break;
    case 0x31: object = _t3dParseBinaryMaterialPal(file); break;
    case 0x32: object = _t3dParseBinaryDMRGBTrackDef(file); break;
    case 0x33: object = _t3dParseBinaryDMRGBTrackInst(file); break;
    case 0x34: object = _t3dParseBinaryPCloudDef(file); break;
    case 0x35:                          /* the world's ambient color */
        s3dSetWorldConstantAmbient(file->world, file->fragment);
        object = (void*)0xdddddddd;
        break;
    default:
        object = 0;
        break;
    }
done:
    return object;
}
