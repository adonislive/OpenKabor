// 0x10060990 t3dInitSky: finds the layers of the 17 kinds of sky in the dictionary and makes them ready. The first five kinds must be there:
// without one of them it stops and gives -49858. Where one of the others is missing, the rest is left out, and it gives 0. The original
// probably has the layers written out one by one (the numbers in the messages say so); the two macros are ours. When the actor of the first
// or the third kind is missing, both go to one message, and with the result in a variable; only that way the DLL's code comes out (the zero
// of the result before the last three stores, and layer 12 jumping into layer 32's message).
// COMPILE_FLAGS: /O2
#include "Sky.h"

#define T3D_ERROR_SKY 0xFFFF3D3E        /* our name; -49858 */

/* a shell of the sky: how far its picture moves in a millisecond, and for each of its points which of the 18 colors it has,
   by its height: 16 at 0 and below, 0 from about 0.125 up (only for a mesh made by s3dDefineDMSprite2). The PPC client has the part
   that fills the map as a function of its own, t3dComputeSkyVertexToColorMap */
#define SKY_LAYER(name, layer, indices, find, create, allocate, speed, leave) \
    sprite = (S3D_DMSPRITEDEFINITION*)t3dGetPointerFromDictionary(world, name); \
    if (!sprite) { \
        stfdebug("t3dInitSky: Unable to find sky layer. " find "\n"); \
        leave; \
    } \
    sky->layer = s3dCreateDMSprite(world, sprite, 0); \
    if (!sky->layer) { \
        stfdebug("t3dInitSky: Unable to create sky layer sprite instance. " create "\n"); \
        leave; \
    } \
    materials = (S3D_MATERIALPALETTE*)(sprite->data ? sprite->data->materialPalette : sprite->data2->materialPalette); \
    for (i = 0; i < materials->numEntries; i++) \
        s3dSetMaterialDefUVShiftPerMs(world, materials->entries[i], speed, 0.0f); \
    if (sprite->data) \
        sky->indices = (unsigned int*)t3dAllocateMemory(sprite->data->numVertices * sizeof(unsigned int)); \
    else \
        sky->indices = (unsigned int*)t3dAllocateMemory(sprite->data2->numVertices * sizeof(unsigned int)); \
    if (!sky->indices) { \
        stfdebug("t3dInitSky: Unable to allocate vertex to color map. " allocate "\n"); \
        leave; \
    } \
    index = sky->indices; \
    if (sprite->data2) { \
        S3D_PVERTEX2* points; \
        float z; \
        int value; \
        float height; \
        points = sprite->data2->vertices; \
        z = sprite->data2->centerOffset.z; \
        for (i = 0; i < sprite->data2->numVertices; i++) { \
            height = points[i].position.z; \
            convertFloatToInt((height + z) * 128.0f, &value); \
            value = 16 - (value < 0 ? 0 : value >= 16 ? 16 : value); \
            *index++ = value; \
        } \
    } \
    sky->layer->flags |= 0x10;      /* t3dFlushWorld leaves it in the world (Object.h) */

/* the sun, the moon and so on */
#define SKY_ACTOR(name, actor, sprite_, create, leave, findFail) \
    definition = (HierarchicalSpriteDefinition*)t3dGetPointerFromDictionary(world, name); \
    if (!definition) { \
        findFail; \
    } \
    sky->actor.flags = 0x20000000;  /* its matrices are to be made */ \
    sky->actor.location.position.x = 0.0f; \
    sky->actor.location.position.y = 0.0f; \
    sky->actor.location.position.z = 0.0f; \
    sky->actor.location.heading = 0.0f; \
    sky->actor.location.pitch = 0.0f; \
    sky->actor.location.roll = 0.0f; \
    sky->actor.scaleFactor = 1.0f; \
    sky->sprite_ = t3dCreateHierarchicalSprite(world, definition, 0); \
    if (!sky->sprite_) { \
        stfdebug("t3dInitSky: Unable to create sky layer sprite instance. " create "\n"); \
        leave; \
    } \
    dag = sky->sprite_->dags; \
    end = dag + sky->sprite_->numDags; \
    while (dag < end) { \
        t3dSetDagInterpolate(dag, 1); \
        part = (S3D_DMSPRITEINSTANCE*)dag->sprite; \
        if (part && part->type == 0x48) \
            part->constantAmbient.b = part->constantAmbient.g = part->constantAmbient.r = 0xFF; \
        dag++; \
    } \
    sky->sprite_->flags |= 0x10;    /* t3dFlushWorld leaves it in the world (Object.h) */

extern "C" int t3dInitSky(T3D_WORLD* world, T3D_SKY* sky, T3D_RGB (*colors)[18])
{
    S3D_DMSPRITEDEFINITION* sprite;
    S3D_MATERIALPALETTE* materials;
    unsigned int i;
    unsigned int* index;
    HierarchicalSpriteDefinition* definition;
    T3D_DAG *dag, *end;
    int result;
    S3D_DMSPRITEINSTANCE* part;

    SKY_LAYER("LAYER11_DMSPRITEDEF", layer11, vertexToColorMaps[0][0], "1", "1", "1", -0.0000125f, return T3D_ERROR_SKY)
    SKY_ACTOR("LAYER12_HS_DEF", layer12Actor, layer12, "2", return T3D_ERROR_SKY, goto noActor)
    SKY_LAYER("LAYER13_DMSPRITEDEF", layer13, vertexToColorMaps[0][1], "2", "3", "2", -0.00005f, return T3D_ERROR_SKY)
    SKY_LAYER("LAYER21_DMSPRITEDEF", layer21, vertexToColorMaps[1][0], "3", "4", "3", -0.0000125f, return T3D_ERROR_SKY)
    SKY_LAYER("LAYER23_DMSPRITEDEF", layer23, vertexToColorMaps[1][1], "4", "5", "4", -0.000025f, return T3D_ERROR_SKY)
    SKY_LAYER("LAYER31_DMSPRITEDEF", layer31, vertexToColorMaps[2][0], "5", "6", "5", -0.000025f, return T3D_ERROR_SKY)
    SKY_ACTOR("LAYER32_HS_DEF", layer32Actor, layer32, "7", return T3D_ERROR_SKY,
        noActor: stfdebug("t3dInitSky: Unable to find layer 2 actor definition.\n"); result = T3D_ERROR_SKY; goto leave)
    SKY_LAYER("LAYER33_DMSPRITEDEF", layer33, vertexToColorMaps[2][1], "6", "8", "6", -0.00005f, return T3D_ERROR_SKY)
    SKY_LAYER("LAYER41_DMSPRITEDEF", layer41, vertexToColorMaps[3][0], "7", "9", "7", -0.0000125f, return T3D_ERROR_SKY)
    SKY_LAYER("LAYER43_DMSPRITEDEF", layer43, vertexToColorMaps[3][1], "8", "10", "8", -0.000025f, return T3D_ERROR_SKY)
    SKY_LAYER("LAYER51_DMSPRITEDEF", layer51, vertexToColorMaps[4][0], "9", "11", "9", -0.0000125f, return T3D_ERROR_SKY)
    SKY_LAYER("LAYER53_DMSPRITEDEF", layer53, vertexToColorMaps[4][1], "10", "12", "10", -0.000025f, return T3D_ERROR_SKY)
    SKY_LAYER("LAYER61_DMSPRITEDEF", layer61, vertexToColorMaps[5][0], "61", "61", "61", -0.0000125f, goto done)
    SKY_ACTOR("LAYER62_HS_DEF", layer62Actor, layer62, "62", goto done, stfdebug("t3dInitSky: Unable to find layer 62 actor definition.\n"); goto done)
    SKY_LAYER("LAYER63_DMSPRITEDEF", layer63, vertexToColorMaps[5][1], "63", "63", "63", -0.000025f, goto done)
    SKY_LAYER("LAYER71_DMSPRITEDEF", layers[0][0], vertexToColorMaps[6][0], "71", "71", "71", -0.0000125f, goto done)
    SKY_LAYER("LAYER73_DMSPRITEDEF", layers[0][1], vertexToColorMaps[6][1], "73", "73", "73", -0.000025f, goto done)
    SKY_LAYER("LAYER81_DMSPRITEDEF", layers[1][0], vertexToColorMaps[7][0], "81", "81", "81", -0.0000125f, goto done)
    SKY_LAYER("LAYER83_DMSPRITEDEF", layers[1][1], vertexToColorMaps[7][1], "83", "83", "83", -0.000025f, goto done)
    SKY_LAYER("LAYER91_DMSPRITEDEF", layers[2][0], vertexToColorMaps[8][0], "91", "91", "91", -0.0000125f, goto done)
    SKY_LAYER("LAYER93_DMSPRITEDEF", layers[2][1], vertexToColorMaps[8][1], "93", "93", "93", -0.000025f, goto done)
    SKY_LAYER("LAYER101_DMSPRITEDEF", layers[3][0], vertexToColorMaps[9][0], "101", "101", "101", -0.0000125f, goto done)
    SKY_LAYER("LAYER103_DMSPRITEDEF", layers[3][1], vertexToColorMaps[9][1], "103", "103", "103", -0.000025f, goto done)
    SKY_LAYER("LAYER111_DMSPRITEDEF", layers[4][0], vertexToColorMaps[10][0], "111", "111", "111", -0.0000125f, goto done)
    SKY_LAYER("LAYER113_DMSPRITEDEF", layers[4][1], vertexToColorMaps[10][1], "113", "113", "113", -0.000025f, goto done)
    SKY_LAYER("LAYER121_DMSPRITEDEF", layers[5][0], vertexToColorMaps[11][0], "121", "121", "121", -0.0000125f, goto done)
    SKY_LAYER("LAYER123_DMSPRITEDEF", layers[5][1], vertexToColorMaps[11][1], "123", "123", "123", -0.000025f, goto done)
    SKY_LAYER("LAYER131_DMSPRITEDEF", layers[6][0], vertexToColorMaps[12][0], "131", "131", "131", -0.0000125f, goto done)
    SKY_LAYER("LAYER133_DMSPRITEDEF", layers[6][1], vertexToColorMaps[12][1], "133", "133", "133", -0.000025f, goto done)
    SKY_LAYER("LAYER141_DMSPRITEDEF", layers[7][0], vertexToColorMaps[13][0], "141", "141", "141", -0.0000125f, goto done)
    SKY_LAYER("LAYER143_DMSPRITEDEF", layers[7][1], vertexToColorMaps[13][1], "143", "143", "143", -0.000025f, goto done)
    SKY_LAYER("LAYER151_DMSPRITEDEF", layers[8][0], vertexToColorMaps[14][0], "151", "151", "151", -0.0000125f, goto done)
    SKY_LAYER("LAYER153_DMSPRITEDEF", layers[8][1], vertexToColorMaps[14][1], "153", "153", "153", -0.000025f, goto done)
    SKY_LAYER("LAYER161_DMSPRITEDEF", layers[9][0], vertexToColorMaps[15][0], "161", "161", "161", -0.0000125f, goto done)
    SKY_LAYER("LAYER163_DMSPRITEDEF", layers[9][1], vertexToColorMaps[15][1], "163", "163", "163", -0.000025f, goto done)
    SKY_LAYER("LAYER171_DMSPRITEDEF", layers[10][0], vertexToColorMaps[16][0], "171", "171", "171", -0.0000125f, goto done)
    SKY_LAYER("LAYER173_DMSPRITEDEF", layers[10][1], vertexToColorMaps[16][1], "173", "173", "173", -0.000025f, goto done)
done:
    result = 0;
    sky->colors = colors;
    sky->type = 0;
    sky->bDualLayer = 1;
leave:
    return result;
}
