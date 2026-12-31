/* 0x10047c50 s3dSetDynamicLOD (export): sets whether the detail of an actor's sprites goes by its distance (enable: bDynamicLODOn
   0x103cb824), a multiplier for the measure the detail is chosen by (scale: fLODMetricMultiplier 0x100f63e4) and the distance
   that measure starts at (start: fStartLODDistance 0x100f63e0). s3dPaintSkinDMSprite 0x1004a6a0 and
   s3dPaintSkinDMSprite2 0x1004a940 use all three; s3dDynamicLODClipActor 0x10047c70 uses enable and start,
   but not the multiplier. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"

extern "C" {
extern int bDynamicLODOn;                    /* 0x103cb824: 1: the detail is set by the distance */
extern float fStartLODDistance;   /* 0x100f63e0 */
extern float fLODMetricMultiplier;   /* 0x100f63e4 */
}

extern "C" void s3dSetDynamicLOD(int enable, float scale, float start)
{
    bDynamicLODOn = enable;   /* 0x103cb824 */
    fStartLODDistance = start;   /* 0x100f63e0 */
    fLODMetricMultiplier = scale;   /* 0x100f63e4 */
}
