
// 0x0055833d Util::IsVoiceRecognitionActive: returns the listening flag 0x008063d0; the pair of Util::IsVoiceRecognitionInitialized 0x00558337 (our earlier name t3dParticleSystemSetNearClipPlane_CDisplay_RealRender_World_frameCounter)
#include "Util.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).
int Util::IsVoiceRecognitionActive()   // 0x0055833d
{
    return *(int*)0x008063d0;
}
