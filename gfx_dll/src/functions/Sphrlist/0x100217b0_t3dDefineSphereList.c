/* 0x100217b0 t3dDefineSphereList: a new definition of a sphere list with this tag, and its default instance with this scale. centerList
   and radiusList have count places and are copied. If there is a definition with this tag already, that one is given back as it is; 0
   when the tag belongs to an object of another type. */
#include "Sphrlist.h"

#include <string.h>

SphereListDefinition* __cdecl t3dDefineSphereList(T3D_WORLD* world, const char* tag, float boundingRadius, unsigned int count,
        T3D_XYZ* centerList, float* radiusList, float scale)   /* 0x100217b0 */
{
    SphereListDefinition* definition;
    T3D_SPHERELISTINSTANCE* list;
    T3D_XYZ* centers;
    float* radii;

    definition = (SphereListDefinition*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 3)
            definition = 0;
        goto done;
    }
    definition = (SphereListDefinition*)t3dAllocateMemory(sizeof(SphereListDefinition));
    if (definition) {
        definition->type = 3;
        definition->flags = 0;
        definition->shareCount = 1;
        definition->boundingRadius = boundingRadius;
        definition->numSpheres = count;
        definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        if (!definition->tag) {
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        strcpy(definition->tag, tag);
        if (_t3dAddItemToList(world, definition)) {
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        if (t3dAddEntryToDictionary(world, definition) < 0) {
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        centers = (T3D_XYZ*)t3dAllocateMemory(count * sizeof(T3D_XYZ));
        if (!centers) {
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        definition->centerList = centers;
        memcpy(centers, centerList, count * sizeof(T3D_XYZ));
        radii = (float*)t3dAllocateMemory(count * sizeof(float));
        if (!radii) {
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->centerList);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        definition->radiusList = radii;
        memcpy(radii, radiusList, count * sizeof(float));
        list = (T3D_SPHERELISTINSTANCE*)t3dAllocateMemory(sizeof(T3D_SPHERELISTINSTANCE));
        if (!list) {
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->radiusList);
            t3dFreeMemory(definition->centerList);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
        definition->defaultInstance = list;
        list->type = 4;
        list->tag = 0;
        list->flags = 0;
        list->actor = 0;
        list->scaleFactor = scale;
        list->definition = definition;
        if (_t3dAddItemToList(world, list) < 0) {
            t3dFreeMemory(list);
            t3dRemoveEntryFromDictionary(world, tag);
            _t3dRemoveItemFromList(world, definition);
            t3dFreeMemory(definition->radiusList);
            t3dFreeMemory(definition->centerList);
            t3dFreeMemory(definition->tag);
            t3dFreeMemory(definition);
            definition = 0;
            goto done;
        }
    }
done:
    return definition;
}
