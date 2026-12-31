/* 0x1007a5b0 s3dCulledColorConvert_C (named as in the Mac and PPC clients, convertVertexColors here before): makes `count` colors, floats with
   1.0 for full, into whole numbers from 0 to 255, in place; what is below 0 becomes 0, what is above 1.0 becomes 255. Where used[i] is 0
   the color stays a float. */
#include "RenderFunctions.h"

static __inline void convertChannel(ColorChannel* part)
{
    if ((part->i & 0x80000000) == 0) {
        convertFloatToInt(part->f * 255.0f, &part->i);
        if (part->i & 0xffffff00)
            part->i = 255;
    } else {
        part->i = 0;
    }
}

void s3dCulledColorConvert_C(T3D_RGBUNION* color, int count, unsigned char* used)
{
    T3D_RGBUNION* end = color + count;

    for (; color < end; color++, used++) {
        if (*used) {
            convertChannel(&color->red);
            convertChannel(&color->green);
            convertChannel(&color->blue);
        }
    }
}
