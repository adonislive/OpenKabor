/* 0x1007a6a0 s3dCulledColorConvertWithTint_C (named as in the Mac and PPC clients, convertVertexColorsScaled here before): the same as
   s3dCulledColorConvert_C 0x1007a5b0, times a tint: 1.0 gives one less than the tint's value (255 gives 254), only a brighter one
   can give the value itself. scale: the tint's blue, green and red, 0 to 255 each. */
#include "RenderFunctions.h"

static __inline void convertChannelWithTint(ColorChannel* part, int scale)
{
    if ((part->i & 0x80000000) == 0) {
        convertFloatToInt(part->f * 255.0f, &part->i);
        if (part->i & 0xffffff00)
            part->i = scale;
        else
            part->i = (part->i * scale) >> 8;
    } else {
        part->i = 0;
    }
}

void s3dCulledColorConvertWithTint_C(T3D_RGBUNION* color, int count, unsigned char* used, unsigned char* scale)
{
    int red = scale[2];
    int green = scale[1];
    int blue = scale[0];
    T3D_RGBUNION* end = color + count;

    for (; color < end; color++, used++) {
        if (*used) {
            convertChannelWithTint(&color->red, red);
            convertChannelWithTint(&color->green, green);
            convertChannelWithTint(&color->blue, blue);
        }
    }
}
