// 0x004acaa6 CDisplay_SetViewAngle

#include "CDisplay.h"
// 0x004acaa6
void CDisplay::SetViewAngle(short angle) {
    FieldOfView = (float)(int)angle;
    ChangeVideoMode(1);
}
