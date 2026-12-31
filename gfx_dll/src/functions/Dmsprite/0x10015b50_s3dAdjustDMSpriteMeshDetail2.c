/* 0x10015b50 s3dAdjustDMSpriteMeshDetail2: as s3dAdjustDMSpriteMeshDetail, for a definition made by s3dDefineDMSprite2 (1 for the
   other kind).
   Which form the source needs: "number" is a 16-bit local used twice as the index of the face's corner (no pointer to the
   corner), and "to" is set before "from". */
#include "Dmsprite.h"

int __cdecl s3dAdjustDMSpriteMeshDetail2(S3D_DMSPRITEDEFINITION* definition, float distance)   /* 0x10015b50 */
{
    DMSpriteData2* data = definition->data2;
    PackedDMSpriteOp* steps;
    PackedDMSpriteOp* from;
    PackedDMSpriteOp* to;
    S3D_DMFACE2* faces;
    S3D_DMFACE2* face;
    unsigned char* drawn;
    unsigned char* used;
    unsigned short old;
    unsigned short number;

    if (!data)
        return 1;
    steps = data->meshOps;
    if (!steps || !data->numMeshOps)
        return -49858;
    faces = data->faces;
    drawn = data->faceDrawn;
    used = data->vertexUsed;
    to = steps + data->currentMeshOp;
    from = to;
    while (to < steps + data->numMeshOps) {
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
        for (; from < to; from++) {
            switch (from->type) {
            case 1:
                number = from->corner;
                face = &faces[from->operand.s.index];
                old = face->vertices[number];
                used[from->operand.s.vertex] = 1;
                face->vertices[number] = from->operand.s.vertex;
                from->operand.s.vertex = old;
                break;
            case 2:
                drawn[from->operand.s.index] = 0;
                break;
            case 3:
                used[from->operand.s.index] = 0;
                break;
            }
        }
    } else {
        for (from--; from >= to; from--) {
            switch (from->type) {
            case 1:
                number = from->corner;
                face = &faces[from->operand.s.index];
                old = face->vertices[number];
                used[old] = 0;
                face->vertices[number] = from->operand.s.vertex;
                from->operand.s.vertex = old;
                break;
            case 2:
                drawn[from->operand.s.index] = 1;
                break;
            case 3:
                used[from->operand.s.index] = 1;
                break;
            }
        }
    }
    data->currentMeshOp = to - data->meshOps;
    return 0;
}
