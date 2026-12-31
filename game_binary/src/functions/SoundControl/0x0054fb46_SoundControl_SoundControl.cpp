// 0x0054fb46 SoundControl::SoundControl (Mac, PPC, MMOBUGS; our earlier name SoundCtrl_t::SoundCtrl_t): the control's defaults
// (volume 1, loop count 1, effects level 1, the rest 0). SoundControl has no shared header (AudioObject.h only declares it),
// so its layout is defined here, on purpose.
struct SoundControl {
    float Volume;          // +0x00 = 1.0f
    int FadeTime;          // +0x04 = 0
    int LoopCount;         // +0x08 = 1
    int SequenceNumber;    // +0x0c = 0
    float PosX;            // +0x10 = 0.0f
    float PosY;            // +0x14 = 0.0f
    float PosZ;            // +0x18 = 0.0f
    float MinDistance;     // +0x1c = 0.0f
    float MaxDistance;     // +0x20 = 0.0f
    float EffectsLevel;    // +0x24 = 1.0f
    int PoolNumber;        // +0x28 = 0
    SoundControl();
};

SoundControl::SoundControl()   // 0x0054fb46
{
    Volume = 1.0f;
    LoopCount = 1;
    FadeTime = 0;
    SequenceNumber = 0;
    PosX = 0.0f;
    PoolNumber = 0;
    PosY = 0.0f;
    PosZ = 0.0f;
    MinDistance = 0.0f;
    MaxDistance = 0.0f;
    EffectsLevel = 1.0f;
}
