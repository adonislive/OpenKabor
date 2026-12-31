/* 0x10019c50 t3dGetLightCurrentIntensity: the intensity of the frame a light shows. */
#include "Lightapi.h"

float __cdecl t3dGetLightCurrentIntensity(T3D_LIGHTINSTANCE* light)   /* 0x10019c50 */
{
    return getLightIntensity(light);
}
