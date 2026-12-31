/* 0x10064460 t3dFillSkyColors (named as in the PPC client, interpolateVertexColors here before): the colors of a sky shell's points at this
   time of the day: between those of sky->step and those of the step after it (after 59 comes 0), by sky->fraction, how much of the step
   is left. `map` says for each point which of a step's 18 colors it has. Without colors nothing is written. */
// COMPILE_FLAGS: /O2
#include "Sky.h"

extern "C" void t3dFillSkyColors(unsigned int* map, T3D_RGBUNION* out, T3D_SKY* sky, unsigned int count)
{
    T3D_RGB (*colors)[18] = sky->colors;
    unsigned int i;

    if (sky && colors) {
        float fraction = sky->fraction;
        float rest = 1.0f - fraction;
        int step = sky->step;
        int next;

        if (step > 59)
            step = 0;
        next = step + 1;
        if (next > 59)
            next = 0;
        for (i = 0; i < count; i++, map++, out++) {
            unsigned int index = *map;

            if (index > 17)
                index = 0;
            out->red.f = _t3dgGlobals.colorToFloat[colors[step][index].r] * fraction + _t3dgGlobals.colorToFloat[colors[next][index].r] * rest;
            out->green.f = _t3dgGlobals.colorToFloat[colors[step][index].g] * fraction + _t3dgGlobals.colorToFloat[colors[next][index].g] * rest;
            out->blue.f = _t3dgGlobals.colorToFloat[colors[step][index].b] * fraction + _t3dgGlobals.colorToFloat[colors[next][index].b] * rest;
        }
    }
}
