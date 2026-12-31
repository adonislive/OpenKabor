// 0x004a2eed CDisplay_FixHeading
#include "CDisplay.h"
#pragma optimize("y", on)
// 0x004a2eed
float CDisplay::FixHeading(float heading) {
    int i = 0;
    while (heading >= 512.0f) {
        heading -= 512.0f;
        if (i > 5) { heading = 0.0f; break; }
        i++;
    }
    i = 0;
    while (heading < 0.0) {
        heading += 512.0f;
        if (i > 5) { heading = 0.0f; break; }
        i++;
    }
    return heading;
}

