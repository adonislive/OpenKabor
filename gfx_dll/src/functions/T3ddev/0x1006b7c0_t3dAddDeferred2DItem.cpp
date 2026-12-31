/* 0x1006b7c0 t3dAddDeferred2DItem: notes what is drawn next in front of the 3D view: a type (T3DDeferred2DItem) and its number in the list of
   that type. Nothing is noted when 5000 are waiting already. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dAddDeferred2DItem(int type, int index)
{
    add_deferred_2d_item(type, index);
}
