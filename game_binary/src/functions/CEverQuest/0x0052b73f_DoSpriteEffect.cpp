#include "EQ_Spell.h"
// 0x0052b73f DoSpriteEffect
// __cdecl, __EH_prolog SEH from new EQEffect, switch(effectType) cases 0/1/2

#include <string.h>  // strlen (the real C runtime header)
#include "CDisplay.h"
#include "EQMissile.h"
#include "EQPlayer.h"
struct Vec3 { float x, y, z; };

struct EQEffect {
    float x, y, z, fc, f10, f14, f18, f1c, f20, f24, f28, f2c;  // 0x00..0x2c
    char  name[0x20];          // 0x30
    EQEffect *prev, *next;     // 0x50, 0x54
    int   f58, f5c, f60, f64;  // 0x58..0x64
    float f68;                 // 0x68
    int   f6c, f70, f74;       // 0x6c..0x74
    short f78, f7a, f7c;       // 0x78..0x7c

    EQEffect(EQEffect* copy, char* name, short type, float* pos, int parent, int src,
             char* tint, float intensity, short heading, short pitch,
             float baseSize, float scale);
    ~EQEffect();
};


#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine

EQEffect* DoSpriteEffect(int index, SpellEffectRecord* base, EQPlayer* target, EQPlayer* caster, float* p4, EQMissile* missile)   // 0x0052b73f
{
    EQEffect* result;
    int    count;
    int    i;
    char*  nameStart;
    Vec3   localPos;

    EQPlayer* spawn = target;
    count = 0;
    result = 0;
    if (index == 2) spawn = caster;
    if (spawn == 0 && (spawn = target) == 0) return 0;

    i = 0;
    SpellEffectRecord* arr = base;
    nameStart = arr->sub[index].spriteEffectSprite[0];
    char* cur = nameStart;
    for (; i < 0xc; i++, cur += 0x20) {
        if (strlen(cur) <= 0) break;  // 0x005c69d0
        count++;
    }

    int effectType = arr->sub[index].effectMode;
    switch (effectType) {
    case 0:
        if (missile == 0) return 0;
        for (i = 0; i < (short)count; i++) {
            localPos.x = missile->Y;
            localPos.y = missile->X;
            localPos.z = missile->Z;
            EQEffect* effect = new EQEffect(
                0,
                arr->sub[index].spriteEffectSprite[i],
                arr->sub[index].spriteType[i],
                (float*)&localPos,
                0,
                (int)missile,
                (char*)arr->sub[index].spriteColorBGR[i],
                arr->sub[index].spriteSpin[i],
                arr->sub[index].spriteAngleA[i],
                arr->sub[index].spriteAngleB[i],
                arr->sub[index].spriteRadius[i],
                arr->sub[index].spriteScale[i]);
            if (i == 0) result = effect;
            if (effect->f60 == 0) {
                if (i == 0) result = 0;
                if (effect != 0) delete effect;
            } else {
                effect->fc  = missile->Heading;
                effect->f10 = missile->ViewActorPitch;
                effect->f2c = missile->Pitch;
                effect->f14 = missile->MovementSpeed;
                effect->f18 = missile->MovementSpeedY;
                effect->f1c = missile->MovementSpeedX;
                effect->f20 = missile->MovementSpeedZ;
                int hv = effect->f78;
                float h = g_pDisplay->FixHeading((float)hv + effect->fc); // 0x004a2eed
                effect->x = t3dFloatFastCosine(h) * effect->f68 + effect->x;   // 0x007f9990
                effect->y = t3dFloatFastSine(h) * effect->f68 + effect->y;   // 0x007f9994
                hv = effect->f7a;
                h = g_pDisplay->FixHeading((float)hv + effect->f2c + 256.0f); // 0x004a2eed
                effect->z = t3dFloatFastSine(h) * effect->f68 + effect->z;   // 0x007f9994
            }
        }
        break;
    case 1:
        {
            if (p4 != 0) {
                localPos = *(Vec3*)p4;
            } else if (missile != 0) {
                localPos.x = missile->Y;
                localPos.y = missile->X;
                localPos.z = missile->Z;
            } else {
                EQPlayer* source = caster;
                if (source == 0) source = target;
                if (source != 0) {
                    localPos.x = source->Y;
                    localPos.y = source->X;
                    localPos.z = source->Z;
                } else {
                    localPos.z = 8.0f;
                    localPos.x = 0.0f;
                }
            }
            EQEffect* effect = new EQEffect(
                0,
                nameStart,
                arr->sub[index].spriteType[0],
                (float*)&localPos,
                0,
                (int)missile,
                (char*)arr->sub[index].spriteColorBGR[0],
                arr->sub[index].spriteSpin[0],
                arr->sub[index].spriteAngleA[0],
                arr->sub[index].spriteAngleB[0],
                arr->sub[index].spriteRadius[0],
                arr->sub[index].spriteScale[0]);
            int f60v = effect->f60;
            result = effect;
            if (f60v == 0) {
                if (effect != 0) delete effect;
                result = 0;
            }
        }
        break;
    case 2:
        {
            int n = (short)count;
            float scale = 512.0f / (float)n;
            if (caster != 0) {
                localPos.x = spawn->Y;
                localPos.y = spawn->X;
                localPos.z = spawn->Z;
                for (i = 0; i < n; i++) {
                    EQEffect* effect = new EQEffect(
                        0,
                        arr->sub[index].spriteEffectSprite[i],
                        arr->sub[index].spriteType[i],
                        (float*)&localPos,
                        (int)caster,
                        (int)missile,
                        (char*)arr->sub[index].spriteColorBGR[i],
                        arr->sub[index].spriteSpin[i],
                        arr->sub[index].spriteAngleA[i],
                        arr->sub[index].spriteAngleB[i],
                        arr->sub[index].spriteRadius[i],
                        arr->sub[index].spriteScale[i]);
                    if (i == 0) result = effect;
                    if (effect->f60 == 0) {
                        if (i == 0) result = 0;
                        if (effect != 0) delete effect;
                    } else {
                        effect->fc = (float)i * scale;
                    }
                }
            }
        }
        break;
    }
    return result;
}
