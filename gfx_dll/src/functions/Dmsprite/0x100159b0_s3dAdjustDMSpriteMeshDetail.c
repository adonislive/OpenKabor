/* 0x100159b0 s3dAdjustDMSpriteMeshDetail: takes a definition's detail steps forward or back to the place for `distance`. A step moves a
   corner of a face to another point, or takes a face or a point away: the greater the distance, the more steps are done and the coarser
   the mesh. Gives 0, -49858 for a definition without steps, or 1 for one made by s3dDefineDMSprite2 (that has
   s3dAdjustDMSpriteMeshDetail2 0x10015b50).
   The DLL's own mistake: a face that is taken away gets the flags 1, one that comes back 0, so it loses its other marks (S3D_DMFACE: the
   axis it faces, and PASSABLE).
   Which form the source needs: the end (currentMeshOp) written in both branches, which the compiler makes one again after it has picked
   the registers; "from" set after the limit; and a second pointer beside "from" in the upward loop, with "target" taken from it. */
#include "Dmsprite.h"

int __cdecl s3dAdjustDMSpriteMeshDetail(S3D_DMSPRITEDEFINITION* definition, float distance)   /* 0x100159b0 */
{
    DMSpriteData* data = definition->data;
    S3D_DMSPRITEOP* steps;
    S3D_DMSPRITEOP* from;
    S3D_DMSPRITEOP* to;
    S3D_DMSPRITEOP* end;
    S3D_DMSPRITEOP* step;
    S3D_DMFACE* faces;
    S3D_DMFACE* face;
    unsigned char* used;
    unsigned short old;
    unsigned short number;
    unsigned short* target;

    if (!data)
        return 1;
    steps = data->meshOps;
    if (!steps || !data->numMeshOps)
        return -49858;
    faces = data->faces;
    used = data->vertexUsed;
    to = steps + data->currentMeshOp;
    end = steps + data->numMeshOps;
    from = to;
    while (to < end) {
        if (to->type == 4 && to->operand.distance > distance)
            break;
        to++;
    }
    while (to > steps) {
        to--;
        if (to->type == 4 && to->operand.distance < distance)
            break;
    }
    if (from == to)
        return 0;
    if (from < to) {
        for (step = from; from < to; from++, step++) {
            switch (from->type) {
            case 1:
                number = step->corner;
                target = &step->vertex;
                face = &faces[step->operand.index];
                old = face->vertices[number];
                used[*target] = 1;
                face->vertices[number] = *target;
                *target = old;
                break;
            case 2:
                data->faces[step->operand.index].flags = 1;
                break;
            case 3:
                used[step->operand.index] = 0;
                break;
            }
        }
        data->currentMeshOp = to - data->meshOps;
    } else {
        for (from--; from >= to; from--) {
            switch (from->type) {
            case 1:
                number = from->corner;
                face = &faces[from->operand.index];
                old = face->vertices[number];
                used[old] = 0;
                face->vertices[number] = from->vertex;
                from->vertex = old;
                break;
            case 2:
                data->faces[from->operand.index].flags = 0;
                break;
            case 3:
                used[from->operand.index] = 1;
                break;
            }
        }
        data->currentMeshOp = to - data->meshOps;
    }
    return 0;
}
