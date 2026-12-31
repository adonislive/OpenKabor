
// 0x004f3777 get_bearing
// COMPILE_FLAGS: /O1

#include <math.h>  // atan2 (the real C runtime header)
float __cdecl DegreesToHeading(float bearing);   // definer's C++ declaration; 0x004f3887

// 0x004f3777
float get_bearing(float from_y, float from_x, float to_y, float to_x)   // 0x004f3777 (was g_0x004f3777, now the Mac / PPC name)
{
    float rawDeltaY = from_y - to_y;
    double deltaY = (rawDeltaY < 0.0f) ? -rawDeltaY : rawDeltaY;
    float rawDeltaX = from_x - to_x;
    double deltaX = (rawDeltaX < 0.0f) ? -rawDeltaX : rawDeltaX;
    if (deltaY < 1e-6f) deltaY = 1e-6f;  // P2.4b-3: float literal; the original stores (double)1e-6f
    double angle = atan2(deltaX, deltaY);  // 0x005c9d90
    angle = angle * 180.0;
    angle = angle * 0.3183099014828645;
    if (from_y >= to_y) {
        if (to_x >= from_x) {
            angle = (90.0 - angle) + 90.0;
            goto done;
        }
        if (from_x >= to_x) {
            angle = angle + 180.0;
            goto done;
        }
    }
    if (to_y >= from_y && from_x >= to_x) {
        angle = (90.0 - angle) + 270.0;
    }
done:
    return DegreesToHeading((float)angle);   // 0x004f3887
}
