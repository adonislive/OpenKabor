/* 0x10020a90 s3dIsFontTextureValid: gives 0 for a font texture, -49858 for any other object.
   The DLL's own mistake: for NULL it goes on and reads the type all the same, so the program crashes. */
// COMPILE_FLAGS: /O2
#include "S3dfontt.h"

extern "C" int s3dIsFontTextureValid(S3D_FONTTEXTURE* font)   /* 0x10020a90 */
{
    int result = 0;

    if (!font)
        result = -49858;
    if (font->type != 0x50)
        result = -49858;
    return result;
}
