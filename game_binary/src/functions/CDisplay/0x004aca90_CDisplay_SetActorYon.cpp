#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // s3dSetCameraActorYon

// 0x004aca90 CDisplay_SetActorYon
// MMOBUGS's list (EQClasses.cpp:3571, right after SetYon 0x004aca7f, as here), Mac (__ZN8CDisplay11SetActorYonEf) and PPC
// name it, the same signature; ours was SetCameraFogMode. It sets how far actors are drawn (the camera's actor yon), not fog.

// 0x004aca90
void CDisplay::SetActorYon(float yon) { s3dSetCameraActorYon(Camera, yon); }   // 0x007f9860
