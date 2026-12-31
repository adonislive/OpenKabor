/* 0x10013e90 s3dCreateDMSpriteVertexActiveArray (named as in the Mac and PPC clients, initializeVertexVisibilityBuffer here before):
   marks the points that a drawn face uses (a face with flag 1 is not drawn). A definition made by s3dDefineDMSprite gets the list of
   marks here. Always gives 0. The list always gets its memory: t3dAllocateMemory 0x10081140 ends the program when there is none. */
#include "Dmsprite.h"

int __cdecl s3dCreateDMSpriteVertexActiveArray(S3D_DMSPRITEDEFINITION* definition)   /* 0x10013e90 */
{
    DMSpriteData* data = definition->data;
    DMSpriteData2* data2;
    S3D_DMFACE* face;
    S3D_DMFACE2* face2;
    unsigned int i;

    if (data) {
        if (data->numVertices > 0) {
            data->vertexUsed = (unsigned char*)t3dAllocateMemory(data->numVertices);
            if (data->vertexUsed) {
                memset(data->vertexUsed, 0, data->numVertices);
                face = data->faces;
                if (face) {
                    for (i = 0; i < data->numFaces; i++, face++) {
                        if (!(face->flags & 1)) {
                            data->vertexUsed[face->vertices[0]] = 1;
                            data->vertexUsed[face->vertices[1]] = 1;
                            data->vertexUsed[face->vertices[2]] = 1;
                        }
                    }
                }
            }
        }
    } else {
        data2 = definition->data2;
        memset(data2->vertexUsed, 0, data2->numVertices);
        face2 = data2->faces;
        if (face2) {
            for (i = 0; i < data2->numFaces; i++, face2++) {
                if (!(face2->flags & 1)) {
                    data2->vertexUsed[face2->vertices[0]] = 1;
                    data2->vertexUsed[face2->vertices[1]] = 1;
                    data2->vertexUsed[face2->vertices[2]] = 1;
                }
            }
        }
    }
    return 0;
}
