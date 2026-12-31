#include "EQSwitch.h"

// 0x0052230e EQSwitch::GetCustomMoveDistance (Mac, PPC, MMOBUGS EQClasses.h:5802; our earlier name GetDoorMovementValue,
// before that the stand-in Door_mv_t's g_0x0052230e): Param above 0, or the size of one below -3, else 0
// Source shape: both signed values are computed before the test.
float EQSwitch::GetCustomMoveDistance()   // 0x0052230e
{
    short val = Param;
    float fp = (float)(int)val;
    float fn = -(float)(int)val;
    if (val > 0) {
        return fp;
    }
    if (val < -3) {
        return fn;
    }
    return 0.0f;   // 0x005e6f4c
}
