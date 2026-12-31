
// 0x00558337 Util::IsVoiceRecognitionInitialized: returns the flag 0x008063cc that InitializeVoiceRecognitionSystem 0x00558052 sets
#include "Util.h"
extern int g_0x008063cc;   // 0x008063cc
int Util::IsVoiceRecognitionInitialized()   // 0x00558337
{
    return g_0x008063cc;   // 0x008063cc
}
