/* 0x1007c0a0 t3dFloatSine: the sine of an angle (512 to the circle), taken between two table entries: at most about 0.00002 off. */
#include "Mfloat.h"

float t3dFloatSine(float angle)
{
    return interpolatedSine(angle);
}
