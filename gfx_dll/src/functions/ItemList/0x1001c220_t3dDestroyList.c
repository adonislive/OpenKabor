/* 0x1001c220 _t3dDestroyList: destroys every object of one type, and the list itself when nothing is left in it. A default instance is
   left to its definition, and for type 0x24 nothing is destroyed. Gives what the last object gave when it was destroyed (0 without one).
   Only t3dDestroyWorld 0x10025720 calls it. An unknown type is not caught, the DLL's own mistake: the four pointers are not set then.
   Named as in the Mac and PPC clients, cleanupWorldObjectsByType here before. */
#include "ItemList.h"
#include "T3dflush.h"

int __cdecl _t3dDestroyList(T3D_WORLD* world, int type)   /* 0x1001c220 */
{
    unsigned int* listCount;
    unsigned int* listRoom;
    unsigned int* listFree;
    void*** list;
    void** items;
    unsigned int place;
    unsigned int next;
    unsigned int i;
    void* instance;
    int result = 0;

    switch (type) {
#define LIST(type, countField, roomField, freeField, listField) \
    case type: \
        listCount = &world->countField; \
        listRoom = &world->roomField; \
        listFree = &world->freeField; \
        list = &world->listField; \
        break;
    EACH_LIST(LIST)
    }
    items = *list;
    place = *listFree;                      /* a free place holds the number of the next one */
    while (place < *listRoom) {
        next = (unsigned int)items[place];
        items[place] = 0;
        place = next;
    }
    for (i = 0; i < *listRoom; i++) {
        if (items[i]) {
            switch (type) {
            case 0x1b:
                if (world->flags & 1)       /* the world is being destroyed: no need to take each out of the dictionary (object flag 1) */
                    ((T3D_OBJECT*)items[i])->flags &= ~1;
                result = t3dUndefineBMInfo(world, &items[i]);
                break;
            case 0x03:
                result = t3dUndefineSphereList(world, items[i]);
                break;
            case 0x04:
                if (((T3D_SPHERELISTINSTANCE*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroySphereList(world, items[i]);
                break;
            case 0x01:
                if (world->flags & 1)       /* the world is being destroyed: no need to take each out of the dictionary (object flag 1) */
                    ((T3D_OBJECT*)items[i])->flags &= ~1;
                result = t3dUndefinePolyhedron(world, items[i]);
                break;
            case 0x02:
                if (((T3D_POLYHEDRONINSTANCE*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroyPolyhedron(world, items[i]);
                break;
            case 0x05:
                result = t3dUndefineSimpleSprite(world, items[i]);
                break;
            case 0x06:
                if (((SimpleSprite*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroySimpleSprite(world, items[i]);
                break;
            case 0x07:
                result = t3dUndefineBlitSprite(world, items[i]);
                break;
            case 0x08:
                if (((BlitSprite*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroyBlitSprite(world, items[i]);
                break;
            case 0x09:
                result = t3dUndefine2DSprite(world, items[i]);
                break;
            case 0x0a:
                if (((Sprite2D*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroy2DSprite(world, items[i]);
                break;
            case 0x0b:
                result = t3dUndefine3DSprite(world, items[i]);
                break;
            case 0x0c:
                if (((Sprite3D*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroy3DSprite(world, items[i]);
                break;
            case 0x11:
                result = t3dUndefineCompositeSprite(world, items[i]);
                break;
            case 0x12:
                if (((CompositeSprite*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroyCompositeSprite(world, items[i]);
                break;
            case 0x13:
                result = t3dUndefineHierarchicalSprite(world, items[i]);
                break;
            case 0x14:
                if (((T3D_HIERARCHICALSPRITEINSTANCE*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroyHierarchicalSprite(world, items[i]);
                break;
            case 0x15:
                result = t3dUndefineTrack(world, items[i]);
                break;
            case 0x16:
                instance = t3dGetTrackDefinitionDefaultInstance(t3dGetTrackDefinition(items[i]));
                if (instance != items[i])
                    result = t3dDestroyTrack(world, items[i]);
                break;
            case 0x17:
                result = t3dUndefineActor(world, items[i]);
                break;
            case 0x18:
                if (((T3D_ACTORINSTANCE*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroyActor(world, items[i]);
                break;
            case 0x4c:
                result = t3dUndefineParticleCloud(world, items[i]);
                break;
            case 0x4d:
                result = t3dDestroyParticleCloud(world, (struct T3D_PARTICLECLOUDINSTANCE**)&items[i]);
                break;
            case 0x19:
                result = _t3dDestroyRegion(world, items[i]);
                break;
            case 0x1a:
                result = t3dUndefineAI(world, items[i]);
                break;
            case 0x1c:
                result = t3dUndefineLight(world, items[i]);
                break;
            case 0x1d:
                if (((T3D_LIGHTINSTANCE*)items[i])->definition->defaultInstance != items[i])
                    result = t3dDestroyLight(world, items[i]);
                break;
            case 0x1e:
                result = t3dDestroyPointLight(world, items[i]);
                break;
            case 0x1f:
                ((T3D_OBJECT*)items[i])->shareCount = 0;
                result = t3dDestroyDirectionalLight(world, items[i]);
                break;
            case 0x23:
                result = t3dDestroyPalette(world, items[i]);
                break;
            case 0x44:
                result = t3dDestroyZone(world, items[i]);
                break;
            case 0x45:
                result = s3dUndefineMaterial(world, items[i]);
                break;
            case 0x46:
                result = s3dDestroyMaterialPalette(world, items[i]);
                break;
            case 0x47:
                result = s3dUndefineDMSprite(world, items[i]);
                break;
            case 0x48:
                result = s3dDestroyDMSprite(world, items[i]);
                break;
            case 0x49:
                result = s3dUndefineDMTrack(world, items[i]);
                break;
            case 0x4a:
                result = s3dDestroyDMTrack(world, items[i]);
                break;
            case 0x4e:
                result = s3dUndefineDMRGBTrack(world, items[i]);
                break;
            case 0x4f:
                result = s3dDestroyDMRGBTrack(world, items[i]);
                break;
            case 0x50:
                result = s3dDestroyFontTexture(world, items[i]);
                break;
            case 0x51:
                result = s3dDestroyStringSprite(world, items[i]);
                break;
            case 0x53:
                result = s3dDestroyAllocationPool(world, items[i]);
                break;
            }
        }
    }
    if (type == 0x19) {                     /* the regions are one block */
        t3dFreeMemory(items[0]);
        *listCount = 0;
    }
    if (*listCount == 0) {
        t3dFreeMemory(items);
        *listRoom = 0;
    }
    return result;
}
