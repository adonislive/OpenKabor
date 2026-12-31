// 0x1007f770 t3dDPVSAddSprite: gives the visibility library (dpvs.dll) an object for an actor's sprite: a DM sprite's mesh if radius is
// above 4 and at least one of its faces is solid, else a sphere of that radius (of radius 1 for a blit sprite). Gives 0, or -1 without a
// sprite and for one that has no object: the empty object (0), a 2D sprite (0x0a) or a DM sprite without data.
// index: the place in s_aDPVSObjects that gets the object and its models.
// Which faces count as solid is asked as for a region (t3dDPVSAddRegion 0x1007edf0).
// The sphere lies round the centerOffset of a 3D sprite (0x0c) or a hierarchical sprite (0x14), for all others round the actor's place. A DM
// sprite's centerOffset is counted in the radius that _t3dComputeActorDefinitionBoundingRadius 0x1000dd00 gives, from which eqgame starts.
// The name is from the DLL's own messages.
#include "DPVS.h"
extern "C" {
#include "3dsprite.h"
#include "Hsprite.h"
}

extern "C" int __cdecl t3dDPVSAddSprite(T3D_WORLD* world, void* sprite, int index, float radius)
{
    DPVS::Vector3* points;
    DPVS::Vector3i* solidFaces;
    DPVS::Vector3i* faces;
    T3D_XYZ center;
    S3D_DMSPRITEDEFINITION* definition;
    int pointCount, faceCount, solidCount, testCount;

    if (!sprite)
        return -1;
    pointCount = 0;
    faceCount = 0;
    solidCount = 0;
    testCount = 0;
    points = NULL;
    solidFaces = NULL;
    faces = NULL;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    switch (*(int*)sprite) {
    case 0:
        OutputDebugStringA("t3dDPVSAddSprite(), T3D_NULL_DT.\n");
        return -1;
    case 0x0a:
        OutputDebugStringA("t3dDPVSAddSprite(), T3D_2D_SPRITE_INSTANCE_DT.\n");
        return -1;
    case 0x08:
        radius = 1.0f;
        break;
    case 0x0c:
        center.x = ((Sprite3D*)sprite)->centerOffset.x;
        center.y = ((Sprite3D*)sprite)->centerOffset.y;
        center.z = ((Sprite3D*)sprite)->centerOffset.z;
        break;
    case 0x48:
        definition = ((S3D_DMSPRITEINSTANCE*)sprite)->definition;
        if (!definition)
            return -1;
        if (definition->data2) {
            MaterialDefinition** materials;
            MaterialDefinition* material;
            unsigned int method;
            int materialCount, groupFaces, groupStart, i;
            DMMaterialRun* group;
            int solids;
            int tested;

            pointCount = definition->data2->numVertices;
            faceCount = definition->data2->numFaces;
            points = (DPVS::Vector3*)t3dAllocateMemory(pointCount * sizeof(DPVS::Vector3));
            solidFaces = (DPVS::Vector3i*)t3dAllocateMemory(faceCount * sizeof(DPVS::Vector3i));
            faces = (DPVS::Vector3i*)t3dAllocateMemory(faceCount * sizeof(DPVS::Vector3i));
            for (i = 0; i < pointCount; i++) {
                points[i].v[0] = definition->data2->vertices[i].position.x + definition->data2->centerOffset.x;
                points[i].v[1] = definition->data2->vertices[i].position.y + definition->data2->centerOffset.y;
                points[i].v[2] = definition->data2->vertices[i].position.z + definition->data2->centerOffset.z;
            }
            materials = definition->data2->materialPalette->entries;
            materialCount = definition->data2->materialPalette->numEntries;
            group = definition->data2->faceMaterialGroups;
            groupFaces = group->count;
            if (group->material == 0xffff)
                group->material = 0;
            if (group->material < materialCount)
                material = materials[group->material];
            else
                material = NULL;
            tested = 0;
            solids = 0;
            groupStart = 0;
            for (i = 0; i < faceCount; i++) {
                if (i - groupStart >= groupFaces) {
                    group++;
                    if (group->material == 0xffff)
                        group->material = 0;
                    if (group->material < materialCount)
                        material = materials[group->material];
                    else
                        material = NULL;
                    groupFaces = group->count;
                    groupStart = i;
                }
                faces[tested].v[0] = definition->data2->faces[i].vertices[0];
                faces[tested].v[1] = definition->data2->faces[i].vertices[2];
                faces[tested].v[2] = definition->data2->faces[i].vertices[1];
                tested++;
                if (material && material->renderMethod && !(definition->data2->faces[i].flags & 0x10)) {
                    method = material->renderMethod;
                    if (method & 0x80000000) {
                        method = g_pRenderMethodAssignment[method & 0x7fffffff];
                        if (method & 0x1000000)
                            continue;
                        if (method & 0x80)
                            continue;
                    }
                    solidFaces[solids].v[0] = definition->data2->faces[i].vertices[0];
                    solidFaces[solids].v[1] = definition->data2->faces[i].vertices[2];
                    solidFaces[solids].v[2] = definition->data2->faces[i].vertices[1];
                    solids++;
                }
            }
            testCount = tested;
            solidCount = solids;
        } else if (definition->data) {
            MaterialDefinition** materials;
            MaterialDefinition* material;
            unsigned int method;
            int materialCount, groupFaces, groupStart, i;
            DMMaterialGroup* group;
            int solids;
            int tested;

            pointCount = definition->data->numVertices;
            faceCount = definition->data->numFaces;
            points = (DPVS::Vector3*)t3dAllocateMemory(pointCount * sizeof(DPVS::Vector3));
            solidFaces = (DPVS::Vector3i*)t3dAllocateMemory(faceCount * sizeof(DPVS::Vector3i));
            faces = (DPVS::Vector3i*)t3dAllocateMemory(faceCount * sizeof(DPVS::Vector3i));
            for (i = 0; i < pointCount; i++) {
                points[i].v[0] = definition->data->vertices[i].x + definition->data->centerOffset.x;
                points[i].v[1] = definition->data->vertices[i].y + definition->data->centerOffset.y;
                points[i].v[2] = definition->data->vertices[i].z + definition->data->centerOffset.z;
            }
            materials = definition->data->materialPalette->entries;
            materialCount = definition->data->materialPalette->numEntries;
            group = definition->data->faceMaterialGroups;
            groupFaces = group->count;
            /* not asked for 0xffff here, as it is below and in data2: such a first group has no material and hides nothing */
            if (group->material < materialCount)
                material = materials[group->material];
            else
                material = NULL;
            tested = 0;
            solids = 0;
            groupStart = 0;
            for (i = 0; i < faceCount; i++) {
                if (i - groupStart >= groupFaces) {
                    group++;
                    if (group->material == 0xffff)
                        group->material = 0;
                    if (group->material < materialCount)
                        material = materials[group->material];
                    else
                        material = NULL;
                    groupFaces = group->count;
                    groupStart = i;
                }
                faces[tested].v[0] = definition->data->faces[i].vertices[0];
                faces[tested].v[1] = definition->data->faces[i].vertices[2];
                faces[tested].v[2] = definition->data->faces[i].vertices[1];
                tested++;
                if (material && material->renderMethod && !(definition->data->faces[i].flags & 0x10)) {
                    method = material->renderMethod;
                    if (method & 0x80000000) {
                        method = g_pRenderMethodAssignment[method & 0x7fffffff];
                        if (method & 0x1000000)
                            continue;
                        if (method & 0x80)
                            continue;
                    }
                    solidFaces[solids].v[0] = definition->data->faces[i].vertices[0];
                    solidFaces[solids].v[1] = definition->data->faces[i].vertices[2];
                    solidFaces[solids].v[2] = definition->data->faces[i].vertices[1];
                    solids++;
                }
            }
            solidCount = solids;
            testCount = tested;
        } else
            return -1;
        break;
    case 0x14:
        center.x = ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->centerOffset.x;
        center.y = ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->centerOffset.y;
        center.z = ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->centerOffset.z;
        break;
    }

    if (points && solidFaces && faces && radius > 4.0f && solidCount > 0) {
        s_aDPVSObjects[index].testModel = DPVS::MeshModel::create(points, faces, pointCount, testCount, true);
        s_aDPVSObjects[index].object = DPVS::Object::create(s_aDPVSObjects[index].testModel);
        s_aDPVSObjects[index].writeModel = DPVS::MeshModel::create(points, solidFaces, pointCount, solidCount, true);
        s_aDPVSObjects[index].object->setWriteModel(s_aDPVSObjects[index].writeModel);
        s_aDPVSObjects[index].object->setCell((DPVS::Cell*)world->dpvsCell);
    } else {
        s_aDPVSObjects[index].sphereModel = DPVS::SphereModel::create(*(DPVS::Vector3*)&center, radius);
        s_aDPVSObjects[index].object = DPVS::Object::create(s_aDPVSObjects[index].sphereModel);
        s_aDPVSObjects[index].object->setCell((DPVS::Cell*)world->dpvsCell);
    }
    if (points)
        t3dFreeMemory(points);
    if (solidFaces)
        t3dFreeMemory(solidFaces);
    if (faces)
        t3dFreeMemory(faces);
    return 0;
}
