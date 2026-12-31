#include "CCompassWnd.h"
extern const double g_0x005e46e8;   // 0x005e46e8 .rdata 160.0 (const: the binary holds it in .rdata; defined in CCompassWnd_data.cpp)
extern const double g_0x005e46f0;   // 0x005e46f0 .rdata 80.0 (const; defined in CCompassWnd_data.cpp)

// 0x0041584e CCompassWnd_SetSpeed
// MMOBUGS's list's name only (EQClasses.h:1288, void SetSpeed(void)); ours: UpdateRotationSpeed (file and label:
// UpdateCompassRotationSpeed). RotationSpeed = 80.0, or 160.0 when the needle is more than 0x32 from its target or
// SenseHeadingTime is running, negated when the needle is past the target. Caller: OnProcessFrame 0x0041564d.
#include <stdlib.h>  // abs (the real C runtime header)


void CCompassWnd::SetSpeed()   // 0x0041584e
{
    RotationSpeed = g_0x005e46f0;
    if (abs(NeedleTarget - NeedleCurrent) > 0x32 || SenseHeadingTime > 0) {  // 0x005c7180
        RotationSpeed = g_0x005e46e8;
    }
    if (NeedleCurrent > NeedleTarget) {
        RotationSpeed = -RotationSpeed;
    }
}
