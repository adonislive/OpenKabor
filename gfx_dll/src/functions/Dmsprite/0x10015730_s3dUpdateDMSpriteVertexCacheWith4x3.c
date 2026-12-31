/* 0x10015730 s3dUpdateDMSpriteVertexCacheWith4x3: puts the sprite's points (with a DM track, those of the frame it shows) into the
   definition's point cache, each with the sprite's center offset added and then moved by a 4x3 matrix. Nothing happens for a definition
   made by s3dDefineDMSprite2. The DLL's own mistake: with a track made by s3dDefineDMTrack2, which has no `data`, it reads through a null
   pointer. `stamp` is kept with the cache. Gives 0. The -49858 for no memory never comes: t3dAllocateMemory 0x10081140 ends the program
   instead. */
#include "Dmsprite.h"

int __cdecl s3dUpdateDMSpriteVertexCacheWith4x3(S3D_DMSPRITEINSTANCE* sprite, int stamp, float m[4][3])   /* 0x10015730 */
{
    DMSpriteData* data = sprite->definition->data;
    DMTrack* track;
    T3D_XYZ* point;
    T3D_XYZ* end;
    T3D_XYZ* to;
    float cx, cy, cz;
    float x, y, z;

    if (data && data->numVertices > 0) {
        cx = sprite->centerOffset.x;
        cy = sprite->centerOffset.y;
        cz = sprite->centerOffset.z;
        if (!data->vertexCache) {
            data->vertexCache = (T3D_XYZ*)t3dAllocateMemory(data->numVertices * sizeof(T3D_XYZ));
            if (!data->vertexCache) {
                OutputDebugStringA("s3dUpdateDMSpriteVertexCacheWith4x3: Unable to allocate vertex cache");
                return -49858;
            }
        }
        track = sprite->dmTrack;
        to = data->vertexCache;
        if (!track || !track->definition->data->numFrames)
            point = data->vertices;
        else
            point = track->definition->data->frames[track->timing.currentFrame];
        end = point + data->numVertices;
        data->vertexCacheStamp = stamp;
        for (; point < end; point++) {
            x = cx + point->x;
            y = cy + point->y;
            z = cz + point->z;
            to->x = (x * m[0][0]) + (y * m[1][0]) + (z * m[2][0]) + m[3][0];
            to->y = (x * m[0][1]) + (y * m[1][1]) + (z * m[2][1]) + m[3][1];
            to->z = (x * m[0][2]) + (y * m[1][2]) + (z * m[2][2]) + m[3][2];
            to++;
        }
    }
    return 0;
}
