// 0x1007edf0 t3dDPVSAddRegion: gives the visibility library (dpvs.dll) an object for a region of the zone: its mesh, with the faces that are
// drawn solid as what hides others, or a sphere if it has no faces. A passable face (flag 0x10) and one without a material or render method
// hide nothing. Whether a face is see-through or has holes is only asked for render methods of the user's own (0x80000000); one with any other
// method counts as solid. A region gets no object when the library is off (g_bUseUmbra), when 20000 are in use, when it has no mesh,
// materials or groups of faces, and when dpvs.dll can't make one.
// The DLL's own mistake: without materials or groups, or when it is dpvs.dll that can't, the memory of faces is not freed, nor a model
// released that was made already.
#include "DPVS.h"
#include "T3ddev.h"

// the next entry that is not used, or -1 if all are. Inline in the DLL; the name is ours.
static inline int takeEntry()
{
    int index = s_iNumDPVSObjectsR++;
    if (index >= 20000)
        return -1;
    return index;
}

extern "C" void __cdecl t3dDPVSAddRegion(T3D_WORLD* world, T3D_REGION* region)
{
    DPVS::Vector3* points;
    DPVS::Vector3i* solidFaces;
    DPVS::Vector3i* faces;
    DWORD* attributes;
    WORD* indices;
    T3DTnLVertex* vertices;
    S3D_DMSPRITEDEFINITION* sprite;
    MaterialDefinition** materials;
    MaterialDefinition* material;
    DMMaterialRun* group;
    DWORD* adjacency;
    unsigned int method;
    int index, pointCount, faceCount, materialCount, groupCount, groupFaces, groupStart, groupIndex, solidCount, testCount, i, j;

    if (!g_bUseUmbra)
        return;
    if (s_bResetData) {
        t3dDPVSReset(world);
        s_bResetData = 0;
    }
    points = NULL;
    solidFaces = NULL;
    attributes = NULL;
    indices = NULL;
    vertices = NULL;
    if (s_iNumDPVSObjectsR >= 20000)
        return;
    index = takeEntry();
    if (index == -1)
        return;

    if (!region->renderInfo)
        goto fail;
    sprite = (S3D_DMSPRITEDEFINITION*)region->renderInfo->sprite;
    if (!sprite)
        goto fail;
    if (!sprite->data2)
        goto fail;

    pointCount = sprite->data2->numVertices;
    faceCount = sprite->data2->numFaces;
    s_aDPVSObjectsR[index].mesh = NULL;
    points = (DPVS::Vector3*)t3dAllocateMemory(pointCount * sizeof(DPVS::Vector3));
    solidFaces = (DPVS::Vector3i*)t3dAllocateMemory(faceCount * sizeof(DPVS::Vector3i));
    faces = (DPVS::Vector3i*)t3dAllocateMemory(faceCount * sizeof(DPVS::Vector3i));
    if (0) {                                /* switched off: no mesh is made */
        s_aDPVSObjectsR[index].mesh->LockVertexBuffer(0, (BYTE**)&vertices);
        s_aDPVSObjectsR[index].mesh->LockIndexBuffer(0, (BYTE**)&indices);
        s_aDPVSObjectsR[index].mesh->LockAttributeBuffer(0, &attributes);
    }
    for (i = 0; i < pointCount; i++) {
        points[i].v[0] = sprite->data2->vertices[i].position.x + sprite->data2->centerOffset.x;
        points[i].v[1] = sprite->data2->vertices[i].position.y + sprite->data2->centerOffset.y;
        points[i].v[2] = sprite->data2->vertices[i].position.z + sprite->data2->centerOffset.z;
        if (vertices) {
            vertices->x = sprite->data2->vertices[i].position.x + sprite->data2->centerOffset.x;
            vertices->y = sprite->data2->vertices[i].position.y + sprite->data2->centerOffset.y;
            vertices->z = sprite->data2->vertices[i].position.z + sprite->data2->centerOffset.z;
            vertices->diffuse = D3DCOLOR_ARGB(sprite->data2->vertices[i].alpha, sprite->data2->vertices[i].red,
                sprite->data2->vertices[i].green, sprite->data2->vertices[i].blue);
            vertices->u = sprite->data2->vertices[i].u;
            vertices->v = sprite->data2->vertices[i].v;
            vertices++;
        }
    }
    if (s_aDPVSObjectsR[index].mesh) {
        s_aDPVSObjectsR[index].mesh->UnlockVertexBuffer();
        vertices = NULL;
    }

    if (!sprite->data2->materialPalette)
        goto fail;
    materials = sprite->data2->materialPalette->entries;
    if (!materials)
        goto fail;
    group = sprite->data2->faceMaterialGroups;
    if (!group)
        goto fail;
    materialCount = sprite->data2->materialPalette->numEntries;
    groupCount = sprite->data2->numFaceMaterialGroups;
    if (s_aDPVSObjectsR[index].mesh) {
        s_aDPVSObjectsR[index].materials = (DPVSMaterial*)t3dAllocateMemory(groupCount * sizeof(DPVSMaterial));
        if (s_aDPVSObjectsR[index].materials) {
            memset(s_aDPVSObjectsR[index].materials, 0, groupCount * sizeof(DPVSMaterial));
            s_aDPVSObjectsR[index].numMaterials = groupCount;
        }
    }
    groupFaces = group->count;
    if (group->material == 0xffff)          /* none: the first one */
        group->material = 0;
    if (group->material < materialCount)
        material = materials[group->material];
    else
        material = NULL;
    groupIndex = 0;
    if (groupIndex < s_aDPVSObjectsR[index].numMaterials && material) {
        if (material->simpleSprite)
            s_aDPVSObjectsR[index].materials[groupIndex].bitmap = *((SimpleSprite*)material->simpleSprite)->currentBMInfo;
        else
            s_aDPVSObjectsR[index].materials[groupIndex].bitmap = NULL;
        s_aDPVSObjectsR[index].materials[groupIndex].kind = 0;
        method = material->renderMethod;
        if (method & 0x80000000)
            method = g_pRenderMethodAssignment[method & 0x7fffffff];
        if (method & 0x1000000)
            s_aDPVSObjectsR[index].materials[groupIndex].kind = 2;
        else if (method & 0x80)
            s_aDPVSObjectsR[index].materials[groupIndex].kind = 1;
    }
    testCount = 0;
    solidCount = 0;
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
            groupIndex++;
            if (groupIndex < s_aDPVSObjectsR[index].numMaterials && material) {
                if (material->simpleSprite)
                    s_aDPVSObjectsR[index].materials[groupIndex].bitmap = *((SimpleSprite*)material->simpleSprite)->currentBMInfo;
                else
                    s_aDPVSObjectsR[index].materials[groupIndex].bitmap = NULL;
                s_aDPVSObjectsR[index].materials[groupIndex].kind = 0;
                method = material->renderMethod;
                if (method & 0x80000000)
                    method = g_pRenderMethodAssignment[method & 0x7fffffff];
                if (method & 0x1000000)
                    s_aDPVSObjectsR[index].materials[groupIndex].kind = 2;
                else if (method & 0x80)
                    s_aDPVSObjectsR[index].materials[groupIndex].kind = 1;
            }
        }
        if (attributes)
            *attributes++ = groupIndex;
        if (indices) {
            *indices++ = sprite->data2->faces[i].vertices[0];
            *indices++ = sprite->data2->faces[i].vertices[2];
            *indices++ = sprite->data2->faces[i].vertices[1];
        }
        faces[testCount].v[0] = sprite->data2->faces[i].vertices[0];
        faces[testCount].v[1] = sprite->data2->faces[i].vertices[2];
        faces[testCount].v[2] = sprite->data2->faces[i].vertices[1];
        testCount++;
        if (material && material->renderMethod && !(sprite->data2->faces[i].flags & 0x10)) {
            method = material->renderMethod;
            if (method & 0x80000000) {
                method = g_pRenderMethodAssignment[method & 0x7fffffff];
                if (method & 0x1000000)     /* see-through */
                    continue;
                if (method & 0x80)          /* with holes */
                    continue;
            }
            solidFaces[solidCount].v[0] = sprite->data2->faces[i].vertices[0];
            solidFaces[solidCount].v[1] = sprite->data2->faces[i].vertices[2];
            solidFaces[solidCount].v[2] = sprite->data2->faces[i].vertices[1];
            solidCount++;
        }
    }

    if (faceCount > 0) {
        s_aDPVSObjectsR[index].testModel = DPVS::MeshModel::create(points, faces, pointCount, faceCount, true);
        if (!s_aDPVSObjectsR[index].testModel)
            goto fail;
        s_aDPVSObjectsR[index].object = DPVS::Object::create(s_aDPVSObjectsR[index].testModel);
        if (!s_aDPVSObjectsR[index].object)
            goto fail;
        if (solidCount > 0) {
            s_aDPVSObjectsR[index].writeModel = DPVS::MeshModel::create(points, solidFaces, pointCount, solidCount, true);
            if (s_aDPVSObjectsR[index].writeModel)
                s_aDPVSObjectsR[index].object->setWriteModel(s_aDPVSObjectsR[index].writeModel);
        }
    } else {
        s_aDPVSObjectsR[index].sphereModel = DPVS::SphereModel::create(*(DPVS::Vector3*)&region->boundingSphere.center, region->boundingSphere.radius);
        if (!s_aDPVSObjectsR[index].sphereModel)
            goto fail;
        s_aDPVSObjectsR[index].object = DPVS::Object::create(s_aDPVSObjectsR[index].sphereModel);
        if (!s_aDPVSObjectsR[index].object)
            goto fail;
    }

    t3dFreeMemory(points);
    t3dFreeMemory(solidFaces);
    t3dFreeMemory(faces);
    s_aDPVSObjectsR[index].object->setCell((DPVS::Cell*)world->dpvsCell);
    {
        DPVS::Matrix4x4 matrix;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                matrix.m[i][j] = (i != j) ? 0.0f : 1.0f;
        s_aDPVSObjectsR[index].object->setObjectToCellMatrix(matrix);
    }
    s_aDPVSObjectsR[index].owner = region;
    s_aDPVSObjectsR[index].ownerType = 1;
    s_aDPVSObjectsR[index].object->setUserPointer(&s_aDPVSObjectsR[index]);
    s_aDPVSObjectsR[index].object->autoRelease();
    if (s_aDPVSObjectsR[index].mesh) {
        s_aDPVSObjectsR[index].mesh->UnlockIndexBuffer();
        indices = NULL;
        s_aDPVSObjectsR[index].mesh->UnlockAttributeBuffer();
        attributes = NULL;
        adjacency = (DWORD*)t3dAllocateMemory(s_aDPVSObjectsR[index].mesh->GetNumFaces() * 3 * sizeof(DWORD));
        if (adjacency) {
            s_aDPVSObjectsR[index].mesh->GenerateAdjacency(0.0f, adjacency);
            s_aDPVSObjectsR[index].mesh->OptimizeInplace(D3DXMESHOPT_ATTRSORT, adjacency, NULL, NULL, NULL);
            t3dFreeMemory(adjacency);
        } else {
            s_aDPVSObjectsR[index].mesh->Release();
            s_aDPVSObjectsR[index].mesh = NULL;
            if (s_aDPVSObjectsR[index].materials) {
                t3dFreeMemory(s_aDPVSObjectsR[index].materials);
                s_aDPVSObjectsR[index].materials = NULL;
            }
            s_aDPVSObjectsR[index].numMaterials = 0;
        }
    }
    return;

fail:
    s_iNumDPVSObjectsR--;
    if (s_aDPVSObjectsR[index].mesh) {
        if (attributes) {
            s_aDPVSObjectsR[index].mesh->UnlockAttributeBuffer();
            attributes = NULL;
        }
        if (indices) {
            s_aDPVSObjectsR[index].mesh->UnlockIndexBuffer();
            indices = NULL;
        }
        if (vertices) {
            s_aDPVSObjectsR[index].mesh->UnlockVertexBuffer();
            vertices = NULL;
        }
        s_aDPVSObjectsR[index].mesh->Release();
        s_aDPVSObjectsR[index].mesh = NULL;
    }
    if (s_aDPVSObjectsR[index].materials) {
        t3dFreeMemory(s_aDPVSObjectsR[index].materials);
        s_aDPVSObjectsR[index].materials = NULL;
    }
    if (points)
        t3dFreeMemory(points);
    if (solidFaces)
        t3dFreeMemory(solidFaces);
}
