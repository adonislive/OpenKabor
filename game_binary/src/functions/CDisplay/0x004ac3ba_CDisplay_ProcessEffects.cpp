#include "EQGfx_Dx8.h"   // t3dGetActorLocation, t3dFloatFastCosine, t3dFloatFastSine, t3dSetPointLightXYZ
// 0x004ac3ba CDisplay_ProcessEffects
// Plain (no volatile) + #pragma optimize("p") -- measuring WHERE the +34B lands per block.

#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQMissile.h"   // PhysicsBlock
class EQEffect; extern "C" EQEffect* g_0x007f94b4;   // g_pEffectList (EQEffect.h), kept by address on purpose: this file defines its own class EQEffect, which clashes with EQEffect.h (C2011, measured); pinstEQEffect
struct EffectData;
class EQPlayer;
void __cdecl process_physics(EQPlayer* ent, struct EQMissile* missile, EffectData* effectData);   // definer's C++ declaration; 0x0054d964


struct ActorLoc {
    char b[28];
};


struct EQEffect {
    float f0, f4, f8, fc, f10, f14;
    char pad18[0x2c - 0x18];
    float f2c;
    char pad30[0x54 - 0x30];
    EQEffect* next;     // 0x54
    int f58;            // 0x58
    int f5c;            // 0x5c
    int f60;            // 0x60
    int f64;            // 0x64
    float f68;          // 0x68
    float f6c;          // 0x6c
    unsigned int f70;   // 0x70
    unsigned int f74;   // 0x74
    short s78;          // 0x78
    short s7a;          // 0x7a
    short s7c;          // 0x7c
    void DestroyEffect();   // 0x004dbc0f; ~EQEffect
public: ~EQEffect();   // definer's destructor (??1EQEffect@@QAE@XZ)
};



// 0x004ac3ba
void CDisplay::ProcessEffects()
{
    ActorLoc loc;
    float* pr = (float*)(loc.b + 20);
    if (World == 0) return;
    EQEffect* eff = g_0x007f94b4;
    while (eff != 0) {
        EQEffect* next = eff->next;
        if (eff->f70 != 0 && GameTimeMs > eff->f70) {
            if (eff != 0) {
                eff->EQEffect::~EQEffect(); // 0x004dbc0f
                ::operator delete(eff);  // 0x005c63b3
            }
        }
        else {
            int t = eff->s7c;
            switch (t) {
            case 0:
                {
                    PhysicsBlock* kf;   // the block of the missile (EQEffect +0x5C) or the player (+0x58) the effect follows
                    if (eff->f5c != 0) kf = (PhysicsBlock*)&((EQMissile*)eff->f5c)->Y;
                    else if (eff->f58 != 0) kf = (PhysicsBlock*)&((EQPlayer*)eff->f58)->Y;
                    else break;
                    if (kf != 0) {
                        if (kf->Heading != eff->fc) {
                            int angI = eff->s78;
                            float h = kf->Heading;
                            eff->fc = h;
                            float fixed = FixHeading((float)angI + h);
                            eff->f0 = t3dFloatFastCosine(fixed) * eff->f68 + kf->Y;   // 0x007f9990
                            eff->f4 = t3dFloatFastSine(fixed) * eff->f68 + kf->X;   // 0x007f9994
                        }
                        if (kf->Pitch != eff->f2c) {
                            int angI = eff->s7a;
                            float h = kf->Pitch;
                            eff->f2c = h;
                            float fixed = FixHeading((float)angI + h + 256.0f);
                            eff->f8 = t3dFloatFastSine(fixed) * eff->f68 + kf->Z;   // 0x007f9994
                        }
                    }
                }
                break;
            case 2:
                if (eff->f58 != 0) {
                    EQPlayer* s = (EQPlayer*)eff->f58;   // the player the effect follows
                    eff->f0 = s->Y;
                    eff->f4 = s->X;
                    eff->f8 = s->Z;
                    if (eff->f70 - GameTimeMs <= 0xc8) eff->f14 = 0.0f;
                }
                else if (eff->f5c != 0) {
                    EQMissile* s = (EQMissile*)eff->f5c;   // the missile the effect follows
                    eff->f0 = s->Y;
                    eff->f4 = s->X;
                    eff->f8 = s->Z;
                }
                break;
            }
            if (GameTimeMs - eff->f74 >= 0x21) {
                process_physics(0, 0, (EffectData*)(eff));   // 0x0054d964
            }
            t3dGetActorLocation(eff->f60, (float*)loc.b);   // 0x007f99c8
            ((float*)loc.b)[0] = eff->f0;
            ((float*)loc.b)[1] = eff->f4;
            ((float*)loc.b)[2] = eff->f8;
            float h = *pr;
            ((float*)loc.b)[3] = eff->fc;
            ((float*)loc.b)[4] = eff->f10;
            *pr = h + eff->f6c;
            *pr = FixHeading(*pr);
            if (_imp__t3dSetActorLocation(World, eff->f60, (float*)loc.b) != 0) {   // 0x007f9ac4
                if (eff->f5c != 0) {
                    if (eff != 0) {
                        eff->EQEffect::~EQEffect(); // 0x004dbc0f
                        ::operator delete(eff);  // 0x005c63b3
                    }
                }
            }
            else {
                int sub = eff->f64;
                if (sub != 0) {
                    t3dSetPointLightXYZ(World, sub, (float*)loc.b);   // 0x007f9b84
                }
            }
        }
        eff = next;
    }
}
