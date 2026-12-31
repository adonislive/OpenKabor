/* 0x10047cf0 s3dSetPrecalcLighting (export): the game's switch for lighting meshes with their own precalculated colors
   (bPrecalcLightingOn 0x100f63e8, read by s3dInitDMSpriteRGBPool2 0x1004d3b0: set, the colors are used even without the definition's
   flags). */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"

extern "C" {
extern int bPrecalcLightingOn;                    /* 0x100f63e8: set: use the precalculated colors even without the flags */
}

extern "C" void s3dSetPrecalcLighting(int enable)
{
    bPrecalcLightingOn = enable;   /* 0x100f63e8 */
}
