/* 0x1006bca0 t3dUpdateDisplay: shows the finished picture. What waits for the front of the 3D view is drawn first, unless the frame has done that
   already. When the device is lost, the video mode is set again. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dUpdateDisplay(void)
{
    update_display();
}
