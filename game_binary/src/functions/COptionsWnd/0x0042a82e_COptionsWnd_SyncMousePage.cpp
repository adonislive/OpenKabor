#include "COptionsWnd.h"
#include "EQMisc.h"   // g_MouseSensitivity, g_InvertYAxis, g_LookSpring, g_MouseLook
extern int g_0x00798b0c; // g_MouseSensitivity (EQMisc.h)
extern int g_0x00798b10; // g_InvertYAxis (EQMisc.h)
extern int g_0x00798b14; // g_LookSpring (EQMisc.h)
extern int g_0x00798b18; // g_MouseLook (EQMisc.h)
// 0x0042a82e COptionsWnd_SyncMousePage
// Our earlier name: InitKeyboardAssignments, which is the name Mac, PPC and MMOBUGS give 0x0042a9d7. It sets the mouse page's
// controls (invert Y axis, look spring, mouse look, sensitivity) from the settings. SyncMousePage is MMOBUGS's name (EQClasses.cpp).
#include "CButtonWnd.h"
#include "CSliderWnd.h"
void COptionsWnd::SyncMousePage()   // 0x0042a82e
{
    if (InvertYAxisCheckbox)
        InvertYAxisCheckbox->SetCheck(*(int*)&g_InvertYAxis == 1); // 0x00798b10; 0x00595790
    if (LookSpringCheckbox)
        LookSpringCheckbox->SetCheck(*(int*)&g_LookSpring == 1); // 0x00798b14; 0x00595790
    if (MouseLookCheckbox)
        MouseLookCheckbox->SetCheck(*(int*)&g_MouseLook == 1); // 0x00798b18; 0x00595790
    if (MouseSensitivitySlider)
        MouseSensitivitySlider->SetValue(*(int*)&g_MouseSensitivity - 1); // 0x00798b0c; 0x005a6c70
}
