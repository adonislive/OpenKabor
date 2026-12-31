#include "EQPlayer.h"
#include <float.h>  // _control87 (the real C runtime header)
extern int g_0x007986ac; // g_screenResolutionMode
// 0x0049f61b CDisplay_renderDoll  428B __thiscall void(this)

#include "CDisplay.h"
#include "EQ_Main.h"



#include "EQPMInfo.h"
#include "EQMisc.h"   // g_ScreenMode
#include "EQGfx_Dx8.h"   // t3dGetCameraLocation, t3dFloatFastCosine, t3dFloatFastSine, ...

struct CamLoc { float y, x, z, heading, pitch, roll, _unused; };



#pragma optimize("y", off)
// 0x0049f61b
void CDisplay::renderDoll()
{
    int savedScreenMode = g_ScreenMode;

    EQPlayer* ent;
    EQ_Main* mainUI = g_pEQMain;
    if (mainUI == 0 || mainUI->InspectActive == 0 ||
        mainUI->InspectTarget == 0) {
        ent = g_pSelf;
    } else {
        ent = mainUI->InspectTarget;
    }
    if (ent != 0) {
        float originalCameraPosition[7];
        t3dGetCameraLocation(Camera, originalCameraPosition);   // 0x007f99d4
        g_ScreenMode = 7;
        float savedFieldOfView = FieldOfView;
        FieldOfView = 86.0f;   // 0x42ac0000
        ChangeVideoMode(1);

        float h = ent->ModelHeightOffset;
        if (h < 1.0f) h = 1.0f;
        float modelHeight = h + 1.0f;

        CamLoc loc;
        loc.y = t3dFloatFastCosine(ent->Heading) * modelHeight + ent->Y;   // 0x007f9990
        loc.x = t3dFloatFastSine(ent->Heading) * modelHeight + ent->X;   // 0x007f9994
        loc.heading = FixHeading(ent->Heading + 256.0f);
        loc.roll = 0.0f;
        loc.z = ent->Z + 1.0f;
        loc.pitch = -16.0f;
        t3dSetCameraLocation(World, Camera, &loc.y);   // 0x007f9ae4

        int savedInvis = t3dIsActorInvisible((int)ent->ActorInfo->ActorInstance);   // 0x007f9a74
        _imp__t3dSetActorInvisible((int)ent->ActorInfo->ActorInstance, 0);   // 0x007f9ac0
        if (g_0x007986ac != -1) OffsetRenderWindow();

        t3dRenderPartialScene(World, RenderContext, Camera, 0);   // 0x007f9aa8
        if (g_0x007986ac != -1) ResetRenderWindow();   // 0x0049f5d8

        _control87(0xa031f, 0xf031f);  // 0x005c864a
        if (savedInvis != 0) _imp__t3dSetActorInvisible((int)ent->ActorInfo->ActorInstance, savedInvis);   // 0x007f9ac0

        g_ScreenMode = savedScreenMode;
        FieldOfView = savedFieldOfView;
        ChangeVideoMode(1);
        t3dSetCameraLocation(World, Camera, originalCameraPosition);   // 0x007f9ae4
    }
}
