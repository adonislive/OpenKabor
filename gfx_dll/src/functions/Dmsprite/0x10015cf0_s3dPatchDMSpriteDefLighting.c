/* 0x10015cf0 s3dPatchDMSpriteDefLighting: gives a definition new point colors: as many as it has colors if s3dDefineDMSprite made it,
   one for each point if s3dDefineDMSprite2 did. Gives 0. */
#include "Dmsprite.h"

int __cdecl s3dPatchDMSpriteDefLighting(S3D_DMSPRITEDEFINITION* definition, T3D_RGB* colors)   /* 0x10015cf0 */
{
    unsigned int i;
    S3D_PVERTEX2* point;
    T3D_RGB* color;
    unsigned int* to;
    unsigned int* from;

    if (definition->data) {
        from = (unsigned int*)colors;
        to = definition->data->rgbColors;
        for (i = 0; i < definition->data->numRGBColors; i++)
            *to++ = *from++;
    } else {
        point = definition->data2->vertices;
        color = colors;
        for (i = 0; i < definition->data2->numVertices; i++) {
            point->red = color->r;
            point->green = color->g;
            point->blue = color->b;
            point->alpha = color->a;
            point++;
            color++;
        }
    }
    return 0;
}
