// COMPILE_FLAGS: /O2
/* 0x1005c850 t3dInitParticleCloudTables: fills the two tables of the particle clouds, when the library starts: fLookupBy1024 with n / 1024,
   for random parts of a time step, and brownian_table with 32 places on a circle of radius 0.5, for particles that tremble (these go
   round twice: 16 places, each of them two times). Gives 0. */
#include <math.h>
#include "Pcloudbase.h"

int __cdecl t3dInitParticleCloudTables(void)
{
    float value;
    int i;
    float angle;

    value = 0.0f;
    for (i = 0; i < 1024; i++) {
        fLookupBy1024[i] = value * (1.0f / 1024.0f);
        value += 1.0f;
    }
    brownian_table[0].x = 0.0f;
    brownian_table[0].y = 0.0f;
    brownian_table[0].z = 0.0f;
    for (i = 0; i < 32; i++) {
        angle = (float)i * 0.39269909f;
        brownian_table[i].x = (float)sin(angle) * 0.5f;
        brownian_table[i].y = (float)cos(angle) * 0.5f;
        brownian_table[i].z = 0.0f;
    }
    return 0;
}
