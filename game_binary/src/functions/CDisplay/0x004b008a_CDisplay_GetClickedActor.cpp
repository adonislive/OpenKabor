#include "EQPlayer.h"
extern int g_0x0063d6c0; // best guess: ViewActor
#include "EQGfx_Dx8.h"   // s3dPickObjectOnScreen, t3dIsActorInvisible

// 0x004b008a CDisplay_GetClickedActor
#include "CDisplay.h"
#include "EQMisc.h"   // the viewport / container aliases



#pragma optimize("y", off)
// 0x004b008a
int CDisplay::GetClickedActor(int sx,int sy,int chk){
    if(WorldDisplayStarted!=1)return 0;
    if(!World||!RenderContext||!Camera)return 0;
    int m=camera_view?0:ViewActor;   // 0x0063be68; 0x0063d6c0
    int r=s3dPickObjectOnScreen(World,RenderContext,Camera,m,sx,(sx-=(int)g_viewport_left,sy-=(int)g_viewport_top),1);   // 0x007f9858; 0x0079854a
    if(!r)return 0;
    if(*(int*)r!=0x18)return 0;
    if(t3dIsActorInvisible(r))return 0;   // 0x007f9a74
    if(chk)GetOnActor((T3D_tagACTORINSTANCE*)(r),g_pSelf);
    return r;
}
#pragma optimize("", on)
