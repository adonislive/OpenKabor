
// 0x004d681f EqEmitterData_EqEmitterData

#include <string.h>  // memset (the real C runtime header)
#include "EqEmitterData.h"

// MMOBUGS (EQClasses.cpp:4693) and PPC (__ct__13EqEmitterDataFv) make it EqEmitterData's constructor; ours was
// EmitterDefaults::initializeDefaults on a local stand-in. It clears Name and sets the row's defaults. Caller: EmitterLoad 0x004d646a.
EqEmitterData::EqEmitterData()   // 0x004d681f
{
    memset(this, 0, 0x20);  // 0x005c6810
    Volume = 1.0f;
    RequiredEnvState = 0;
    RequiredTimeOfDay = 0;
    EffectsLevel = 1.0f;
    FadeInTime = 0;
    FadeOutTime = 0;
    X = 0.0f;
    MinDelay = 5000;
    MaxDelay = 5000;
    Y = 0.0f;
    SequenceNumber = 0;
    LoopCount = 1;
    Z = 0.0f;
    MinDistance = 0.0f;
    MaxDistance = 0.0f;
    Scatter = 0.0f;
    Radius = 0.0f;
}
