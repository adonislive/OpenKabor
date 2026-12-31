/* 0x10050770 s3dSetDMSpriteClipFlagsInEyeSpace (named as in the Mac and PPC clients, cullMeshTriangles here before): for each point in
   view of a DM sprite definition (made by s3dDefineDMSprite2), as the camera sees it, which of the planes the render context asks for
   (clipFlags: 1 and 2 below and above, 4 and 8 left and right, 0x10 near, 0x20 far) it is outside of, into pointClipFlags. Gives 0
   when no point is outside, -1 when all are outside one same plane, else the planes some point is outside of. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
}

extern "C" int s3dSetDMSpriteClipFlagsInEyeSpace(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh)
{
    T3D_XYZ* point;
    T3D_XYZ* end;
    unsigned char* inView;
    unsigned char* codes;
    unsigned int planes;
    unsigned int code;
    unsigned int any;
    unsigned int all;

    any = 0;
    inView = context->pointsInView;
    point = context->points;
    planes = context->clipFlags;
    codes = (unsigned char*)context->pointClipFlags;
    all = planes;
    end = point + mesh->data2->numVertices;
    for (; point < end; inView++, point++, codes++) {
        if (*inView) {
            code = 0;
            if ((planes & 1) && point->z + point->y < 0.0f)
                code |= 1;
            if ((planes & 2) && point->z - point->y < 0.0f)
                code |= 2;
            if ((planes & 4) && point->z + point->x < 0.0f)
                code |= 4;
            if ((planes & 8) && point->z - point->x < 0.0f)
                code |= 8;
            if ((planes & 0x10) && point->z - context->nearZ < 0.0f)
                code |= 0x10;
            if ((planes & 0x20) && context->farZ - point->z < 0.0f)
                code |= 0x20;
            *codes = (unsigned char)code;
            any |= code;
            all &= code;
        }
    }
    if (!any)
        return 0;
    if (all)
        return -1;
    return any;
}
