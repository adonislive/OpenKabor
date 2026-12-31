/* 0x10080c50 s3dInitializeLookupTables: fills four tables of _t3dgGlobals that save working out a number each time: colorToFloat (i / 256),
   intToFloat (i), normalToFloat (i / 15 for 0 to 15, then -1 to 0 in the same steps) and pointScale (1, 1/2, 1/4 ...). */
#include "T3dglob.h"

void s3dInitializeLookupTables(void)
{
    unsigned int i;
    float value;

    value = 0.0f;
    for (i = 0; i < 256; i++) {
        _t3dgGlobals.colorToFloat[i] = value * (1.0f / 256.0f);
        value += 1.0f;
    }
    value = 0.0f;
    for (i = 0; i < 1024; i++) {
        _t3dgGlobals.intToFloat[i] = value;
        value += 1.0f;
    }
    for (i = 0; i < 16; i++) {
        _t3dgGlobals.normalToFloat[i] = (float)i * (1.0f / 15.0f);
        _t3dgGlobals.normalToFloat[16 + i] = (float)(15 - i) * (-1.0f / 15.0f);
    }
    _t3dgGlobals.pointScale[0] = 1.0f;
    for (i = 1; i < 16; i++)
        _t3dgGlobals.pointScale[i] = _t3dgGlobals.pointScale[i - 1] * 0.5f;
}
