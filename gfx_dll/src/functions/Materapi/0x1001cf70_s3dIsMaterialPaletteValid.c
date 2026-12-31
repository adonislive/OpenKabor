/* 0x1001cf70 s3dIsMaterialPaletteValid: 0 for a material palette (type 0x46), else -49858. */
#include "Materapi.h"

int __cdecl s3dIsMaterialPaletteValid(S3D_MATERIALPALETTE* palette)   /* 0x1001cf70 */
{
    int result = 0;

    if (palette->type != 0x46)
        result = -49858;
    return result;
}
