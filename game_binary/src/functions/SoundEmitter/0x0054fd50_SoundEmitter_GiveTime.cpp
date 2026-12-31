#include <stdlib.h>  // rand (the real C runtime header)
#include <math.h>  // sin, cos (the real C runtime header)
#include "SoundAsset.h"
#include "MusicManager.h"
#include "SoundObject.h"
// 0x0054fd50 SoundEmitter::GiveTime

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x005e3118 GetTickCount (import ptr -> CALL [mem])

// On purpose: a sub-object view at this+0x18 (FadeInTime..LoopCount). Routing BOTH reads of FadeInTime and LoopCount
// below through it gives their loads a distinct value number, which keeps c2's address-CSE
// alive across them so &EmitterMgr still materialises into EDI. Reading either field directly kills it.
struct EmitFlags {
    int FadeInTime;    // SoundEmitter +0x18
    int FadeOutTime;   // +0x1C
    int LoopCount;     // +0x20
};

// Mac's SoundControl (AudioObject.h only declares it; each Play caller's file lays it out), as this file fills it
struct SoundControl {
    float Volume;          // 0x00
    int FadeTime;          // 0x04
    int LoopCount;         // 0x08
    int SequenceNumber;    // 0x0c
    float PosX;            // 0x10
    float PosY;            // 0x14
    float PosZ;            // 0x18
    float MinDistance;     // 0x1c
    float MaxDistance;     // 0x20
    float EffectsLevel;    // 0x24
    int PoolNumber;        // 0x28
    SoundControl();        // 0x0054fb46
};

#include "SoundEmitter.h"
#include "SoundManager.h"
#include "EmitterManager.h"
void SoundEmitter::GiveTime()   // 0x0054fd50
{
    char flag = 0;
    if (LastPlayTime == 0) {
        ResetTimer();   // 0x0054ffb8
    }
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    if (Enabled != 0) {
        EmitterMgr->GetListenerLocation(&x, &y, &z, 0); // 0x0055095b
        float deltaX = x - X;
        float deltaY = y - Y;
        float deltaZ = z - Z;
        if (Radius <= 0.0f || deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < Radius * Radius) {
            int diff = (int)GetTickCount() - LastPlayTime; // 0x005e3118 (was g_0x005e3118(), which returned int)
            if (Delay == 0 || diff > Delay) {
                flag = 1;
            }
        }
    }
    if (MusicId != 0) {
        if (flag != 0) {
            MusicMgr->Play(MusicId); // 0x00550b63
        } else {
            MusicMgr->Stop(MusicId); // 0x00550b86
        }
    } else {
        if (Asset != 0) {
            if (flag != 0) {
                ResetTimer();   // 0x0054ffb8
                if (LoopingInstance == 0) {
                    SoundControl ctrl;   // its ctor 0x0054fb46 runs here
                    ctrl.PoolNumber = PoolNumber;
                    ctrl.MinDistance = MinDistance;
                    ctrl.MaxDistance = MaxDistance;
                    EmitFlags* ef = (EmitFlags*)((char*)this + 0x18);
                    ctrl.Volume = EmitterMgr->GetVolumeLevel() * Volume; // 0x0055094d
                    ctrl.FadeTime = ef->FadeInTime;
                    ctrl.LoopCount = ef->LoopCount;
                    ctrl.EffectsLevel = (float)(EmitterMgr->GetEffectsLevel() * EffectsLevel); // 0x00550949
                    if (Scatter > 0.0f) {
                        float angle = (rand() % 0x168) * 0.017453292519943278;  // 0x005c71c0; P2.4b-4: original's exact double
                        float mag = (rand() % 10000) * Scatter * 0.0001f;  // 0x005c71c0
                        double da = angle;
                        ctrl.PosX = (float)(sin(da) * mag + x);  // 0x005c93c4
                        ctrl.PosY = (float)(cos(da) * mag + y);  // 0x005c9474
                        ctrl.PosZ = z;
                    } else {
                        ctrl.PosX = X;
                        ctrl.PosY = Y;
                        ctrl.PosZ = Z;
                    }
                    if ((MinDelay == 0 && MaxDelay == 0) || LoopCount == 0) {
                        ctrl.LoopCount = 0;
                        AudioObject* instance = Asset->Play(&ctrl); // 0x0054fa27
                        LoopingInstance = instance;
                        if (instance != 0) {
                            instance->AddRef(); // 0x00554f63
                        }
                    } else {
                        Asset->Play(&ctrl); // 0x0054fa27
                    }
                }
            } else {
                ReleaseLoopingSound();   // 0x0054ff89
            }
        }
    }
}
