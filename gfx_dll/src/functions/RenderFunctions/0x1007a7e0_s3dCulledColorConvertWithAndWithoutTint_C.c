/* 0x1007a7e0 s3dCulledColorConvertWithAndWithoutTint_C (named as in the Mac and PPC clients, processVertexColors here before): does both:
   color gets the whole numbers from 0 to 255 as from s3dCulledColorConvert_C 0x1007a5b0, `to` the same times a tint. scale: the tint's
   blue, green and red, 0 to 255 each. Called directly, not through a pointer (s3dPaintSkinDMSprite2 0x1004a940). */
#include "RenderFunctions.h"

static __inline void convertChannelWithAndWithoutTint(ColorChannel* part, int* to, int scale)
{
    if ((part->i & 0x80000000) == 0) {
        convertFloatToInt(part->f * 255.0f, &part->i);
        if (part->i & 0xffffff00) {
            *to = scale;
            part->i = 255;
        } else {
            *to = (part->i * scale) >> 8;
        }
    } else {
        *to = 0;
        part->i = 0;
    }
}

void s3dCulledColorConvertWithAndWithoutTint_C(T3D_RGBUNION* to, T3D_RGBUNION* color, int count, unsigned char* used, unsigned char* scale)
{
    int red = scale[2];
    int green = scale[1];
    int blue = scale[0];
    T3D_RGBUNION* end = color + count;

    for (; color < end; color++, to++, used++) {
        if (*used) {
            convertChannelWithAndWithoutTint(&color->red, &to->red.i, red);
            convertChannelWithAndWithoutTint(&color->green, &to->green.i, green);
            convertChannelWithAndWithoutTint(&color->blue, &to->blue.i, blue);
        }
    }
}
