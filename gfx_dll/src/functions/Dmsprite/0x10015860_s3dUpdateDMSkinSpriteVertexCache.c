/* 0x10015860 s3dUpdateDMSkinSpriteVertexCache: puts the points of a skin into the definition's point cache, each with the sprite's center
   offset added and then moved by the matrix of the part of `owner` that its run follows. Nothing happens for a definition made by
   s3dDefineDMSprite2. `stamp` is kept with the cache. Gives 0. The -49858 for no memory never comes: t3dAllocateMemory 0x10081140 ends
   the program instead. */
#include "Dmsprite.h"
#include "Hsprite.h"

int __cdecl s3dUpdateDMSkinSpriteVertexCache(S3D_DMSPRITEINSTANCE* sprite, T3D_HIERARCHICALSPRITEINSTANCE* owner, int stamp)   /* 0x10015860 */
{
    DMSpriteData* data = sprite->definition->data;
    T3D_XYZ* point;
    T3D_XYZ* end;
    T3D_XYZ* to;
    DMSkinRun* run;
    unsigned int left;
    float (*m)[3];
    float cx, cy, cz;
    float x, y, z;

    if (data && data->numVertices > 0) {
        if (!data->vertexCache) {
            data->vertexCache = (T3D_XYZ*)t3dAllocateMemory(data->numVertices * sizeof(T3D_XYZ));
            if (!data->vertexCache) {
                OutputDebugStringA("s3dUpdateDMSkinSpriteVertexCache: Unable to allocate vertex cache");
                return -49858;
            }
        }
        point = data->vertices;
        to = data->vertexCache;
        end = point + data->numVertices;
        data->vertexCacheStamp = stamp;
        left = 0;
        run = data->skinRuns - 1;
        cx = sprite->centerOffset.x;
        cy = sprite->centerOffset.y;
        cz = sprite->centerOffset.z;
        for (; point < end; point++) {
            if (!left) {
                do {
                    run++;
                    left = run->count;
                    m = owner->dags[run->dag].objectToWorld;
                } while (!left);
            }
            x = cx + point->x;
            y = cy + point->y;
            z = cz + point->z;
            to->x = (x * m[0][0]) + (y * m[1][0]) + (z * m[2][0]) + m[3][0];
            to->y = (x * m[0][1]) + (y * m[1][1]) + (z * m[2][1]) + m[3][1];
            to->z = (x * m[0][2]) + (y * m[1][2]) + (z * m[2][2]) + m[3][2];
            to++;
            left--;
        }
    }
    return 0;
}
