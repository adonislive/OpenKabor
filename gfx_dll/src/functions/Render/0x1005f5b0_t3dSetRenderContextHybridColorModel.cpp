// 0x1005f5b0 t3dSetRenderContextHybridColorModel: keeps the hybrid color model, which nothing in the DLL reads. Any but 0 makes the shade table when
// there is none. Gives 0; the -49858 for no memory never comes: t3dAllocateMemory 0x10081140 ends the program instead.
// COMPILE_FLAGS: /O2
#include "Render.h"

extern "C" int t3dSetRenderContextHybridColorModel(T3D_RENDERCONTEXT* context, int model)
{
    unsigned char* table;
    unsigned int shade, value, i;
    float scale;

    if (model && !context->shadeTable) {
        table = (unsigned char*)t3dAllocateMemory(64 * 256);
        if (!table)
            return -49858;
        context->shadeTable = table;
        for (shade = 0; shade < 64; shade++) {
            scale = shade * 0.03125f;
            for (i = 0; i < 256; i++) {
                value = (unsigned int)((i * (1.0f / 255.0f)) * scale * 255.0f + 0.49999f);
                if (value > 255)
                    value = 255;
                *table++ = (unsigned char)value;
            }
        }
    }
    context->hybridColorModel = model;
    return 0;
}
