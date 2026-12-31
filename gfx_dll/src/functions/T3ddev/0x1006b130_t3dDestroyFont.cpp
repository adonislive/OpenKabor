/* 0x1006b130 t3dDestroyFont: frees a font of t3dCreateFont 0x1006af50. Its place among the 32 is not used again. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "d3dfont.h"

extern "C" void t3dDestroyFont(T3D_FONT* font)
{
    DESTROY_FONT(font)
}
