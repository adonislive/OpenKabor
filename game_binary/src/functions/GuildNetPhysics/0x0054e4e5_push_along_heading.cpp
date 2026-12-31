#include "EQPlayer.h"
// cos/sin are called through the game's fast-trig function
// pointers t3dFloatFastCosine @ 0x007f9990 and t3dFloatFastSine @ 0x007f9994 (declared the same way
// in CDisplay_renderDoll / CEverQuest_StartCasting), not dllimport cosf/sinf. Found by
// (the original operands are not import slots).
#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine


// 0x0054e4e5 push_along_heading
void __cdecl push_along_heading(EQPlayer* entity, float movementMagnitude)   // 0x0054e4e5
{
    entity->MovementSpeedY += t3dFloatFastCosine(entity->Heading) * movementMagnitude;   // 0x007f9990
    entity->MovementSpeedX += t3dFloatFastSine(entity->Heading) * movementMagnitude;   // 0x007f9994
}
