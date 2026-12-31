/* 0x100639b0 t3dSetSky: which kind of sky there is from now on, 0 to 16. Gives 0; for any other number the kind becomes 0 and it gives
   -49858. */
// COMPILE_FLAGS: /O2
#include "Sky.h"

extern "C" int t3dSetSky(T3D_SKY* sky, unsigned int type)
{
    if (type < 17) {
        sky->type = type;
        return 0;
    }
    sky->type = 0;
    return -49858;
}
