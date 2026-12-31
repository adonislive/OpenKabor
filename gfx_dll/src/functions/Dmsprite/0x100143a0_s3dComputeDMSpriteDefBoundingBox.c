/* 0x100143a0 s3dComputeDMSpriteDefBoundingBox (named as in the PPC client, calculateBoundingBox here before): sets the box round a
   definition's points, and its flag 0x400000 (it has a box). It must have at least one point. Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dComputeDMSpriteDefBoundingBox(S3D_DMSPRITEDEFINITION* definition)   /* 0x100143a0 */
{
    DMSpriteData* data = definition->data;
    DMSpriteData2* data2;
    T3D_XYZ* point;
    T3D_XYZ* end;
    S3D_PVERTEX2* point2;
    S3D_PVERTEX2* end2;
    S3D_PVERTEX2 least;
    S3D_PVERTEX2 most;

    if (data) {
        point = data->vertices;
        end = point + data->numVertices;
        data->boundingBoxMin = *point;
        data->boundingBoxMax = *point;
        for (; point < end; point++) {
            if (data->boundingBoxMin.x > point->x)
                data->boundingBoxMin.x = point->x;
            if (data->boundingBoxMin.y > point->y)
                data->boundingBoxMin.y = point->y;
            if (data->boundingBoxMin.z > point->z)
                data->boundingBoxMin.z = point->z;
            if (data->boundingBoxMax.x < point->x)
                data->boundingBoxMax.x = point->x;
            if (data->boundingBoxMax.y < point->y)
                data->boundingBoxMax.y = point->y;
            if (data->boundingBoxMax.z < point->z)
                data->boundingBoxMax.z = point->z;
        }
    } else {
        data2 = definition->data2;
        point2 = data2->vertices;
        end2 = point2 + data2->numVertices;
        least = *point2;
        most = *point2;
        for (; point2 < end2; point2++) {
            if (least.position.x > point2->position.x)
                least.position.x = point2->position.x;
            if (least.position.y > point2->position.y)
                least.position.y = point2->position.y;
            if (least.position.z > point2->position.z)
                least.position.z = point2->position.z;
            if (most.position.x < point2->position.x)
                most.position.x = point2->position.x;
            if (most.position.y < point2->position.y)
                most.position.y = point2->position.y;
            if (most.position.z < point2->position.z)
                most.position.z = point2->position.z;
        }
        data2->boundingBoxMin.x = least.position.x;
        data2->boundingBoxMin.y = least.position.y;
        data2->boundingBoxMin.z = least.position.z;
        data2->boundingBoxMax.x = most.position.x;
        data2->boundingBoxMax.y = most.position.y;
        data2->boundingBoxMax.z = most.position.z;
    }
    definition->flags |= 0x400000;
    return 0;
}
