// SoundEmitter.h -- shared class header.
// Base SoundObject (vtable + RefCount); `new 0x180`; vtable 0x005e8e94. Fields from our code.
// Members: the definers' names and types; the ctors take Mac's parameters.
#ifndef SOUNDEMITTER_H
#define SOUNDEMITTER_H
#include "SoundObject.h"
#include "CXStr.h"
#include "CXRect.h"

class EmitterManager; class SoundAsset; class MusicManager;   // the ctors' parameters (Mac)
class AudioObject;
class SoundEmitter : public SoundObject {   // vtable 0x005e8e94 (base SoundObject: the ctors call its ctor 0x0054ef7f, the dtor 0x0054fce9 ends in ~SoundObject 0x0054efab)
public:
    SoundEmitter(EmitterManager*, MusicManager*, int);                        // 0x0054fbf5 (Mac's parameters)
    SoundEmitter(EmitterManager*, SoundAsset*, int);                          // 0x0054fb7d (Mac's parameters)
    virtual ~SoundEmitter();                          // 0x0054fce9 (scalar deleting dtor 0x0054fbd9; vtable slot 0)
    void Init();                                                              // 0x0054fc48
    void GiveTime();                                                          // 0x0054fd50
    void Move(float, float, float);                                           // 0x0054ffeb
    void Enable(bool);                                                        // 0x00550083
    void ReleaseLoopingSound();                                               // 0x0054ff89 (fades LoopingInstance out, releases it)
    void ResetTimer();                                                        // 0x0054ffb8 (LastPlayTime = now; a new Delay)
    void SetAsset(SoundAsset*);                                               // 0x00550049 (Mac SoundEmitter::SetAsset)

    float Volume;                       // +0x008  scales SoundControl.Volume (times the manager's VolumeLevel)
    float EffectsLevel;                 // +0x00C  scales SoundControl.EffectsLevel (AIL_set_3D_sample_effects_level)
    float Unknown10;                    // +0x010  unknown: only Init 0x0054fc48 stores it (0.0); nothing reads it
    float Unknown14;                    // +0x014  unknown: only Init 0x0054fc48 stores it (0.0); nothing reads it
    int FadeInTime;                     // +0x018  SoundControl.FadeTime; the music path passes it to MusicManager::Set
    int FadeOutTime;                    // +0x01C  ReleaseLoopingSound fades the looping instance out over it
    int LoopCount;                      // +0x020  SoundControl.LoopCount (AIL_set_sample_loop_count); 1 by default
    float X;                            // +0x024  sound space: the game's Y
    float Y;                            // +0x028  sound space: the game's X
    float Z;                            // +0x02C  sound space: the game's Z, negated
    float MinDistance;                  // +0x030  SoundControl.MinDistance
    float MaxDistance;                  // +0x034  SoundControl.MaxDistance
    float Scatter;                      // +0x038  above 0: GiveTime plays at a random point this far from the listener
    float Radius;                       // +0x03C  GiveTime plays only when the listener is inside it (0 or less = everywhere)
    int MinDelay;                       // +0x040  ResetTimer picks Delay from MinDelay..MaxDelay; 1000 by default
    int MaxDelay;                       // +0x044
    int RequiredEnvState;               // +0x048  EqSoundManager::UpdateEmitterStates 0x004d6234: 0 = any, else must equal EnvState
    int RequiredTimeOfDay;              // +0x04C  EqSoundManager::UpdateEmitterStates 0x004d6234: 0 = any, 1 day, 2 night
    int Unknown50;                      // +0x050  unknown: only Init's (0x0054fc48) memset touches it
    int Unknown54;                      // +0x054  unknown: only Init's (0x0054fc48) memset touches it
    char Name[0x100];                   // +0x058  EqMobileEmitter::SetWave copies a name in; nothing reads it (0x100 = the gap to LastPlayTime)
    int LastPlayTime;                   // +0x158  ResetTimer stores GetTickCount; GiveTime measures Delay from it
    int Delay;                          // +0x15C  ResetTimer's pick; 0 = no wait
    SoundAsset* Asset;                  // +0x160  the wave GiveTime plays (Mac SetAsset)
    AudioObject* LoopingInstance;       // +0x164  the instance a looping play returned; Move and ReleaseLoopingSound use it
    EmitterManager* EmitterMgr;         // +0x168  GiveTime reads the volume, effects level and listener through it
    MusicManager* MusicMgr;             // +0x16C  a music emitter's manager (Play / Stop)
    int MusicId;                        // +0x170  a music emitter's MusicManager id; 0 for a wave emitter
    char Enabled;                       // +0x174  Enable stores it; GiveTime tests it; 1 by default
    int PoolNumber;                     // +0x178  SoundControl.PoolNumber, the SoundManager sample pool (2 for world emitters)
    SoundEmitter* Next;                 // +0x17C  EmitterManager's list
};                                                                // 0x180 bytes

#endif // SOUNDEMITTER_H
