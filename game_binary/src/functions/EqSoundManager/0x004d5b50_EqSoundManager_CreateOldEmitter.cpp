// 0x004d5b50 EqSoundManager_CreateOldEmitter
// MMOBUGS (EQClasses.cpp:4597), Mac (__ZN14EqSoundManager16CreateOldEmitterEifffiiifiii) and PPC name it, the same eleven
// arguments; ours was CreateSoundEmitter. It builds one emitter from a _sounds.eff record. Caller: LoadOldEmitters 0x004d58aa.
float MillibelsToPercent(int);   // the definer's declaration (?MillibelsToPercent@@YAMH@Z, 0x0054e6ac; it returns its value in ST0, used here as float); called through a local pointer below so /GX keeps it can-throw

#include "EqSoundManager.h"
#include "SoundEmitter.h"

#include "MusicManager.h"
SoundEmitter* EqSoundManager::CreateOldEmitter(int p1, float p2, float p3, float p4, int p5, int p6, int p7,
                                     float p8, int p9, int p10, int p11)   // 0x004d5b50
{
    if (Disabled != 0)
        return 0;

    SoundEmitter* result = 0;
    int requiredEnvState = 0;
    if (p8 < 0.0) {
        requiredEnvState = (int)(-p8);
        p8 = 10000.0f;
    }

    switch (p1) {
    case 1:
        if (p11 < 0) {
            SoundAsset* asset = OldMp3GetSelection(-p11); // 0x004d6427
            if (asset == 0)
                break;
            int incResult = GetMusicId(); // 0x004d5050
            if (p10 > 20000) p10 = 20000;
            MusicMgr->Set(incResult, asset, 0, 0, (int)(p8 + 10000.0f), p9, 0x5dc, p10, 1); // 0x00550af8
            SoundEmitter* obj = new SoundEmitter(EmitterMgr, MusicMgr, incResult);   // 0x0054fbf5
            obj->X = p2;
            obj->Z = -p4;
            obj->Y = p3;
            obj->LoopCount = p5;
            obj->Volume = 1.0f;
            obj->MinDelay = p6;
            obj->MaxDelay = p6 + p7;
            obj->MaxDistance = 0.0f;
            obj->Radius = p8;
            result = obj;
            obj->RequiredEnvState = requiredEnvState;
            obj->MinDistance = 0.0f;
            obj->FadeInTime = p9;
            obj->FadeOutTime = p10;
        } else {
            if (ZoneMidiAsset == 0)
                break;
            int incResult = GetMusicId(); // 0x004d5050
            if (p10 > 20000) p10 = 20000;
            MusicMgr->Set(incResult, ZoneMidiAsset, p11, 0, (int)(p8 + 10000.0f), p9, 0x5dc, p10, 0); // 0x00550af8
            SoundEmitter* obj = new SoundEmitter(EmitterMgr, MusicMgr, incResult);   // 0x0054fbf5
            obj->X = p2;
            obj->Z = -p4;
            obj->Y = p3;
            obj->LoopCount = p5;
            obj->Volume = 1.0f;
            obj->MinDelay = p6;
            obj->MaxDelay = p6 + p7;
            obj->MaxDistance = 0.0f;
            obj->MinDistance = 0.0f;
            obj->Radius = p8;
            obj->RequiredEnvState = requiredEnvState;
            result = obj;
            obj->FadeInTime = p9;
            obj->FadeOutTime = p10;
        }
        break;
    case 0:
    case 2:
    case 3:
        {
            if (p11 < 0 || p11 >= 0xfa0)
                return 0;
            SoundAsset* slot = Waves[p11].Asset;
            if (slot == 0)
                break;
            SoundEmitter* obj = new SoundEmitter(EmitterMgr, slot, 2);   // 0x0054fb7d
            obj->X = p2;
            obj->Y = p3;
            obj->Z = -p4;
            result = obj;
            int negP5 = -p5;
            if (negP5 < 0) {
                float (__cdecl* calcVolume)(int) = MillibelsToPercent;   // 0x0054e6ac: the definer through a pointer, so /GX keeps the call as may-throw
                obj->Volume = calcVolume(negP5);
            } else if (p1 == 0) {
                obj->Volume = 0.2f;
            } else {
                obj->Volume = 1.0f;
            }
            if (p6 > 0) {
                obj->LoopCount = 1;
                if (p7 > 0) {
                    obj->MinDelay = p6 + 500;
                    obj->MaxDelay = p6 + p7 + 500;
                } else {
                    obj->MinDelay = p6;
                    obj->MaxDelay = p6;
                }
            } else {
                obj->LoopCount = 0;
                obj->MinDelay = 0;
                obj->MaxDelay = 0;
            }
            obj->Radius = p8;
            obj->RequiredEnvState = requiredEnvState;
            obj->FadeOutTime = p10;
            if (p1 == 0) {
                obj->MinDistance = 10000.0f;
                obj->MaxDistance = 10000.0f;
            } else if (p1 == 3) {
                obj->MinDistance = 8.0f;
                obj->Scatter = (float)p9 + 150.0f;
                obj->MaxDistance = 100.0f;
            } else if (p1 == 2) {
                if (p9 > 2)
                    obj->MinDistance = (float)p9;
                else
                    obj->MinDistance = 3.0f;
                obj->MaxDistance = 100.0f;
            }
        }
        break;
    }

    return result;
}
