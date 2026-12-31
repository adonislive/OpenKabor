#include "CCharacterCreation.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CFacePick.h"
#include "CEverQuest.h"
#include "EQMisc.h"   // camera_view

#include "CDisplay.h"
extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)


#include "StringTable.h"





#include "CXWnd.h"


// 0x0041a316 CFacePick_Activate
void CFacePick::Activate()   // 0x0041a316
{
    if (g_pCharInfo &&
        (short)g_pSelf->Race != g_pCharInfo->Race &&
        (g_pCharacterCreation == 0 || g_pCharacterCreation->IsInitialized == 0))   // 0x0063d63c
    {
        int msg = (int)g_pStringTable->getString(STR_YOU_CANNOT_CHANGE_YOUR_FACE_WHILE, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat((char*)(msg)); // 0x005380fd
        return;
    }
    Init(); // 0x0041a1bf
    Mode = 1;
    camera_view = 3;   // 0x0063be68
    g_pDisplay->SetCCreateCamera(100); // 0x0049fa4e
    int idx = camera_view;   // 0x0063be68
    // The stride form on purpose: through g_Cameras[idx] the four stores share one base and the function is 6 bytes shorter.
    int stride = idx * 0x1C;
    *(float*)((char*)&g_Cameras->autoHeading + stride) = 0.001f;   // 0x00799694; 0x3a83126f
    *(float*)((char*)&g_Cameras->heading + stride) = g_pSelf->Heading;   // 0x0079968C + stride
    float* cam = (float*)((char*)&g_Cameras->zoom + stride);   // 0x00799688 + stride
    *cam += 1.5f;
    *(float*)((char*)&g_Cameras->pitch + stride) = 0.0f;   // 0x00799698 + stride
    Left();   // 0x00574b50
    Show(1, 1);
    Activated = 1;
}
