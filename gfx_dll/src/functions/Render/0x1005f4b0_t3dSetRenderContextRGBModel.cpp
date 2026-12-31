// 0x1005f4b0 t3dSetRenderContextRGBModel: sets the RGB model. 0: a light has one brightness; any other: it has a red, a green and a blue
// part (t3dRenderPartialScene 0x1005fa20). Any but 0 needs a palette, and makes the shade table when there is none; nothing in the DLL
// reads these two. Gives 0, -49858 without the palette.
// COMPILE_FLAGS: /O2
#include "Render.h"

extern "C" int t3dSetRenderContextRGBModel(T3D_RENDERCONTEXT* context, int model, unsigned char* palette)
{
    unsigned char* table;
    unsigned int shade, value, i;
    float scale;

    if (model) {
        if (!palette)
            return -49858;
        context->paletteEntries = palette + 0x14;                   /* logPalette.palPalEntry of a Palette (Palette.h) */
        if (!context->shadeTable) {
            table = (unsigned char*)t3dAllocateMemory(64 * 256);
            if (!table)
                return -49858;
            context->shadeTable = table;
            for (shade = 0; shade < 64; shade++) {
                scale = shade * 0.03125f;
                for (i = 0; i < 256; i++) {
                    value = (unsigned int)((i * (1.0f / 255.0f)) * scale * 255.0f + 0.49999f);   /* without the parentheses VC6 joins the two numbers */
                    if (value > 255)
                        value = 255;
                    *table++ = (unsigned char)value;
                }
            }
        }
        context->field_4B4 = 0;
    }
    context->rgbModel = model;
    return 0;
}
