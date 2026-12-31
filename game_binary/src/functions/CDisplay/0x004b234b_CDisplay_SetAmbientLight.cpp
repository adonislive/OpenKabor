#include "EQ_CharSelS.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQMisc.h"   // g_ZoneInfo
#include "EQPlayer.h"
#include "EQ_PC.h"
extern const float g_0x005e8518;   // 0x005e8518 .rdata 0.003921569f (const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
extern const float g_0x005e85e4;   // 0x005e85e4 .rdata 0.53f (const; defined in CDisplay_data.cpp)
extern const float g_0x005e85ec;   // 0x005e85ec .rdata 0.99f (const; shared with process_physics 0x0054d964; defined in CDisplay_data.cpp)
extern float g_0x006028d0; // WeirdLightingEffect
extern int g_0x00798694; // infra keybind A
extern int g_0x00798698; // infra keybind B
extern int g_0x0079869c; // infra keybind C
extern int g_0x007986a0; // ultra keybind A
extern int g_0x007986a4; // ultra keybind B
extern int g_0x007986a8; // ultra keybind C
#include "EQGfx_Dx8.h"   // s3dSetPrecalcLighting, s3dGetActorScaledAmbient, s3dSetWorldSpecialAmbient
// 0x004b234b CDisplay_SetAmbientLight -- v2: FULL body reconstruction
// Tail (infra 0x2778 / ultra 0x2db2 / off 0x3379 + convergence 0x2d69 / 0x34aa) built from asm.

#include "CDisplay.h"
#define FCON(x) (x)

// ---- float constants (real float externs -- an identity cast is a live IL node) ----
// g_0x005e6204: read as 0.1f (data placement: the literal sits at 0x005e6204)
extern "C" float g_0x005e85a8;  // 0.016666668
extern "C" float g_0x005e577c;  // 0.01

// ---- data globals ----
extern "C" char g_0x0063b7c8;   // FogRelatedSkyRelated
extern "C" int  g_0x00621be8;   // RedIndex[]   (float table base)
extern "C" int  g_0x00621c48;   // GreenIndex[]
extern "C" int  g_0x00621ca8;   // BlueIndex[]

// ---- fn-ptr globals ----

typedef int  (__cdecl *t_getdict)(int, const char*);

#include "CEverQuest.h"
#include "EQPMInfo.h"



// 0x004b234b
void CDisplay::SetAmbientLight(float ambientLightIntensity)
{
    CDisplay* self = this;
    unsigned char hasInfravision;   // -0x1
    unsigned char hasUltravision;   // -0x2
    float currentLightLevel;        // -0x8
    float redLightComponent;        // -0xc
    float greenLightComponent;      // -0x10
    float lightModifier;            // -0x14
    float baseLightLevel;           // -0x18
    int gameTimeHour;               // -0x2c
    int gameTimeMinute;             // -0x30
    float ambient[3];               // -0x3c..-0x34 (address-taken aggregate)
    unsigned char colorBytes[4];    // -0x1c..-0x1a
    float ambientColor[3];          // -0x48..-0x40
    float skyTmp;
    short redFogShort, greenFogShort, blueFogShort;
    short redFogShort2, greenFogShort2, blueFogShort2;

    self->GetSkyTime(&gameTimeHour, &gameTimeMinute); // 0x004b1817
    baseLightLevel = self->BaseAmbientLight;
    if (self->World == 0) return;
    if (self->WorldDisplayStarted == 0) return;

    hasInfravision = 0;
    hasUltravision = 0;

    if (self->LightningFlash != 0 && g_0x0063b7c8 != 7 && g_0x0063b7c8 != 8) {
        // ---- fog-preview path (0x004b23a7) ----
        s3dSetPrecalcLighting(0);   // 0x007f9878
        if (self->InfravisionOn != 0) self->TurnInfravisionEffectOff(); // 0x004b1559

        t_getdict getDict = _imp__t3dGetPointerFromDictionary;   // 0x007f9a24
        int lightDefPtr = getDict(self->World, "DEFAULT_LIGHTDEF");   // 0x006052f8
        self->AmbientLightDefinition = lightDefPtr;
        if (lightDefPtr == 0) {
            int lightDef2 = getDict(self->World, "GLOBALAMBIENT_LIGHTDEF");   // 0x006052e0
            self->AmbientLightDefinition = lightDef2;
            if (lightDef2 == 0) return;
        }
        ambientColor[0] = FCON(g_0x005e85ec);
        ambientColor[1] = FCON(g_0x005e85ec);
        ambientColor[2] = FCON(g_0x005e85ec);
        _imp__t3dSetLightDefinitionColorIntensityList(self->AmbientLightDefinition, ambientColor);   // 0x007f9b40

        int actorInst = (int)g_pControlledPlayer->ActorInfo->ActorInstance;
        float lv;
        if (actorInst != 0)
            lv = s3dGetActorScaledAmbient(self->World, self->RenderContext, actorInst);   // 0x007f982c
        else
            lv = 1.0f;
        lv = lv * 255.0f;

        CEverQuest* cev = g_pEverQuest;
        short fogG = cev->FogGreen;
        short fogR = cev->FogRed;
        short fogB = cev->FogBlue;
        short iv = (short)(int)lv;
        if (iv > fogR) fogR = iv;
        if (iv > fogG) fogG = iv;
        if (iv > fogB) fogB = iv;

        char frp = g_0x0063b7c8;
        if (frp == 5)
            g_pDisplay->SetFog(1, 0.0f, FCON(90.0f), fogR, fogG, fogB); // 0x004add26; 0x005e8514
        else if (frp == 6)
            g_pDisplay->SetFog(1, 0.0f, FCON(50.0f), fogR, fogG, fogB); // 0x004add26; 0x005e76d8
        else
            g_pDisplay->SetFog(1, self->FogStart, self->FogEnd, fogR, fogG, fogB); // 0x004add26
        return;
    }

    // ---- normal path (0x004b24cc) ----
    if (g_pCharInfo->Innates[6] != (short)0xff) hasInfravision = 1;
    if (g_pCharInfo->Innates[13] != (short)0xff) { hasInfravision = 0; hasUltravision = 1; }

    if (ambientLightIntensity < FCON(g_0x005e85e4)) {
        s3dSetPrecalcLighting(1);   // 0x007f9878
        if (hasInfravision != 0 && self->InfravisionOn == 0) self->TurnInfravisionEffectOn(); // 0x004b150d
    } else if (ambientLightIntensity > FCON(0.7f)) {   // 0x005e85e0
        s3dSetPrecalcLighting(0);   // 0x007f9878
        if (self->InfravisionOn != 0) self->TurnInfravisionEffectOff(); // 0x004b1559
    }

    if (self->AmbientLightDefinition == 0) {
        t_getdict getDict2 = _imp__t3dGetPointerFromDictionary;   // 0x007f9a24
        int lightDef = getDict2(self->World, "DEFAULT_LIGHTDEF");   // 0x006052f8
        self->AmbientLightDefinition = lightDef;
        if (lightDef == 0) {
            lightDef = getDict2(self->World, "GLOBALAMBIENT_LIGHTDEF");   // 0x006052e0
            self->AmbientLightDefinition = lightDef;
            if (lightDef == 0) return;
        }
    }

    float def = (0.1f);   // 0.1
    if (g_ZoneInfo.TimeType == 2 || g_ZoneInfo.TimeType == 1 || g_ZoneInfo.TimeType == 5) {   // 0x0079892C
        unsigned char prevHour = (unsigned char)gameTimeHour;
        unsigned char idxN = prevHour + 1;
        float fMin = (float)(int)gameTimeMinute;
        if (idxN > 0x18) idxN = 1;
        prevHour = prevHour - 1;
        idxN = idxN - 1;
        float step = FCON(g_0x005e85a8);
        ambient[0]   = ((*(float*)((int)&g_0x00621be8 + idxN*4) - *(float*)((int)&g_0x00621be8 + prevHour*4)) * fMin) * step + *(float*)((int)&g_0x00621be8 + prevHour*4);
        ambient[1] = ((*(float*)((int)&g_0x00621c48 + idxN*4) - *(float*)((int)&g_0x00621c48 + prevHour*4)) * fMin) * step + *(float*)((int)&g_0x00621c48 + prevHour*4);
        ambient[2]  = ((*(float*)((int)&g_0x00621ca8 + idxN*4) - *(float*)((int)&g_0x00621ca8 + prevHour*4)) * fMin) * step + *(float*)((int)&g_0x00621ca8 + prevHour*4);
    } else {
        if (g_ZoneInfo.TimeType == 4) def = FCON(0.5f);   // 0x0079892C; 0x005e60ec
        ambient[1] = def;
        ambient[2] = def;
        ambient[0] = def;
    }
    if (ambient[1] < baseLightLevel) ambient[1] = baseLightLevel;
    if (ambient[0] < baseLightLevel) ambient[0] = baseLightLevel;
    if (ambient[2] < baseLightLevel) ambient[2] = baseLightLevel;
    if (ambient[1] >= FCON(1.0f)) ambient[1] = FCON(g_0x005e85ec);   // 0x005e780c
    if (ambient[0]   >= FCON(1.0f)) ambient[0]   = FCON(g_0x005e85ec);   // 0x005e780c
    if (ambient[2]  >= FCON(1.0f)) ambient[2]  = FCON(g_0x005e85ec);   // 0x005e780c

    int actorInst2 = (int)g_pControlledPlayer->ActorInfo->ActorInstance;
    if (actorInst2 != 0) currentLightLevel = s3dGetActorScaledAmbient(self->World, self->RenderContext, actorInst2);   // 0x007f982c
    else currentLightLevel = 1.0f;

    if (FCON(g_0x006028d0) == FCON((-1.0f))) FCON(g_0x006028d0) = currentLightLevel;   // 0x005e7378
    float t;
    if (currentLightLevel > FCON(g_0x006028d0)) {
        t = FCON(g_0x006028d0) + FCON(g_0x005e577c);
        if (t > currentLightLevel) t = currentLightLevel;
        currentLightLevel = t; FCON(g_0x006028d0) = t;
    } else if (currentLightLevel < FCON(g_0x006028d0)) {
        t = FCON(g_0x006028d0) - FCON(g_0x005e577c);
        if (t < currentLightLevel) t = currentLightLevel;
        currentLightLevel = t; FCON(g_0x006028d0) = t;
    }

    if (g_pCharSelS != 0) {
        hasInfravision = 0;
        hasUltravision = 0;
        self->TurnInfravisionEffectOff(); // 0x004b1559
        g_ZoneInfo.FogColorRed[0] = 0xc0;   // 0x007988FB
        g_ZoneInfo.FogColorGreen[0] = 0xc0;   // 0x007988ff
        ambient[1] = (0.1f);
        ambient[2] = (0.1f);
        ambient[0] = (0.1f);
        g_ZoneInfo.FogColorBlue[0] = 0xc0;   // 0x00798903
        g_ZoneInfo.fogBaseStart[0] = 100.0f;   // 0x00798908, 0x42C80000
        currentLightLevel = 1.0f;
        g_ZoneInfo.fogBaseEnd[0] = 500.0f;   // 0x00798918, 0x43FA0000
    }

    if (hasInfravision != 0) {
        // ================= INFRAVISION PATH (0x004b2782) =================
        redLightComponent = (float)g_0x00798694 * FCON(g_0x005e8518);
        greenLightComponent = (float)g_0x00798698 * FCON(g_0x005e8518);
        lightModifier = (float)g_0x0079869c;
        lightModifier = lightModifier * FCON(g_0x005e8518);
        if (ambient[0] < redLightComponent) ambient[0] = redLightComponent;
        if (ambient[1] < greenLightComponent) ambient[1] = greenLightComponent;
        if (ambient[2] < lightModifier) ambient[2] = lightModifier;
        float oneMinus = 1.0f - currentLightLevel;
        redLightComponent = oneMinus * redLightComponent;
        greenLightComponent = oneMinus * greenLightComponent;
        lightModifier = oneMinus * lightModifier;
        colorBytes[2] = (unsigned char)(long)(redLightComponent * 255.0f);
        colorBytes[1] = (unsigned char)(long)(greenLightComponent * 255.0f);
        colorBytes[0] = (unsigned char)(long)(lightModifier * 255.0f);
        s3dSetWorldSpecialAmbient(self->World, colorBytes);   // 0x007f9888
        _imp__t3dSetLightDefinitionColorIntensityList(self->AmbientLightDefinition, &ambient[0]);   // 0x007f9b40
        float S = (ambient[2] + ambient[1] + ambient[0]) * FCON(0.33333334f);   // 0x005e856c
        char fr = g_0x0063b7c8;
        if (fr == 5) {
            skyTmp = (float)(short)(ambient[0]   * 24.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[1] * 57.0f) * currentLightLevel;
            greenFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[2]  * 37.0f) * currentLightLevel;
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent   * 24.0f) * ambientLightIntensity);
            greenFogShort2 = (short)((float)(short)(greenLightComponent * 57.0f) * ambientLightIntensity);
            blueFogShort2  = (short)((float)(short)(lightModifier       * 37.0f) * ambientLightIntensity);
        } else if (fr == 6) {
            skyTmp = (float)(short)(ambient[0]   * 57.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[1] * 57.0f) * currentLightLevel;
            greenFogShort = (short)(skyTmp * S);
            blueFogShort  = 0;
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent   * 57.0f) * ambientLightIntensity);
            greenFogShort2 = (short)((float)(short)(greenLightComponent * 57.0f) * ambientLightIntensity);
            blueFogShort2  = 0;
        } else if (fr == 7) {
            skyTmp = (float)(short)(ambient[0] * 255.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            greenFogShort = 0;
            blueFogShort  = 0;
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent * 255.0f) * ambientLightIntensity);
            greenFogShort2 = 0;
            blueFogShort2  = 0;
        } else if (fr == 8) {
            redFogShort   = 0;
            greenFogShort = 0;
            skyTmp = (float)(short)(ambient[2] * 125.0f) * currentLightLevel;
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = 0;
            greenFogShort2 = 0;
            blueFogShort2  = (short)((float)(short)(lightModifier * 125.0f) * ambientLightIntensity);
        } else if (fr == 9) {
            skyTmp = (float)(short)(ambient[0]   * 49.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[1] * 52.0f) * currentLightLevel;
            greenFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[2]  * 62.0f) * currentLightLevel;
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent   * 49.0f) * ambientLightIntensity);
            greenFogShort2 = (short)((float)(short)(greenLightComponent * 52.0f) * ambientLightIntensity);
            blueFogShort2  = (short)((float)(short)(lightModifier       * 62.0f) * ambientLightIntensity);
        } else if (fr == 10) {
            skyTmp = (float)(short)(ambient[0]   * 179.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[1] * 193.0f) * currentLightLevel;
            greenFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[2]  * 227.0f) * currentLightLevel;
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent   * 179.0f) * ambientLightIntensity);
            greenFogShort2 = (short)((float)(short)(greenLightComponent * 193.0f) * ambientLightIntensity);
            blueFogShort2  = (short)((float)(short)(lightModifier       * 227.0f) * ambientLightIntensity);
        } else {
            float aR = ambient[0];
            skyTmp = (float)(short)(aR * (float)(int)g_ZoneInfo.FogColorRed[0]) * currentLightLevel;   // 0x007988FB
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)((float)(int)g_ZoneInfo.FogColorGreen[0] * ambient[1]) * currentLightLevel;   // 0x007988ff
            greenFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)((float)(int)g_ZoneInfo.FogColorBlue[0] * ambient[2]) * currentLightLevel;   // 0x00798903
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            float cR = redLightComponent;
            redFogShort2   = (short)((float)(short)(cR * (float)(int)g_ZoneInfo.FogColorRed[0]) * ambientLightIntensity);   // 0x007988FB
            float cG = greenLightComponent;
            greenFogShort2 = (short)((float)(short)(cG * (float)(int)g_ZoneInfo.FogColorGreen[0]) * ambientLightIntensity);   // 0x007988ff
            float cB = lightModifier;
            blueFogShort2  = (short)((float)(short)(cB * (float)(int)g_ZoneInfo.FogColorBlue[0]) * ambientLightIntensity);   // 0x00798903
        }
        if (redFogShort2 > redFogShort) redFogShort = redFogShort2;
        if (greenFogShort2 > greenFogShort) greenFogShort = greenFogShort2;
        if (blueFogShort2 > blueFogShort) blueFogShort = blueFogShort2;
        g_pEverQuest->FogRed = redFogShort;
        g_pEverQuest->FogGreen = greenFogShort;
        g_pEverQuest->FogBlue = blueFogShort;
    } else if (hasUltravision != 0) {
        // ================= ULTRAVISION PATH (0x004b2dbc) =================
        redLightComponent = (float)g_0x007986a0 * FCON(g_0x005e8518);
        greenLightComponent = (float)g_0x007986a4 * FCON(g_0x005e8518);
        lightModifier = (float)g_0x007986a8;
        lightModifier = lightModifier * FCON(g_0x005e8518);
        if (ambient[0] < redLightComponent) ambient[0] = redLightComponent;
        if (ambient[1] < greenLightComponent) ambient[1] = greenLightComponent;
        if (ambient[2] < lightModifier) ambient[2] = lightModifier;
        float oneMinus = 1.0f - currentLightLevel;
        redLightComponent = oneMinus * redLightComponent;
        greenLightComponent = oneMinus * greenLightComponent;
        lightModifier = oneMinus * lightModifier;
        colorBytes[2] = (unsigned char)(long)(redLightComponent * 255.0f);
        colorBytes[1] = (unsigned char)(long)(greenLightComponent * 255.0f);
        colorBytes[0] = (unsigned char)(long)(lightModifier * 255.0f);
        s3dSetWorldSpecialAmbient(self->World, colorBytes);   // 0x007f9888
        _imp__t3dSetLightDefinitionColorIntensityList(self->AmbientLightDefinition, &ambient[0]);   // 0x007f9b40
        float S = (ambient[2] + ambient[1] + ambient[0]) * FCON(0.33333334f);   // 0x005e856c
        char fr = g_0x0063b7c8;
        if (fr == 5) {
            skyTmp = (float)(short)(ambient[0]   * 24.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[1] * 57.0f) * currentLightLevel;
            greenFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[2]  * 37.0f) * currentLightLevel;
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent   * 24.0f) * ambientLightIntensity);
            greenFogShort2 = (short)((float)(short)(greenLightComponent * 57.0f) * ambientLightIntensity);
            blueFogShort2  = (short)((float)(short)(lightModifier       * 37.0f) * ambientLightIntensity);
        } else if (fr == 6) {
            skyTmp = (float)(short)(ambient[0]   * 57.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[1] * 57.0f) * currentLightLevel;
            greenFogShort = (short)(skyTmp * S);
            blueFogShort  = 0;
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent   * 57.0f) * ambientLightIntensity);
            greenFogShort2 = (short)((float)(short)(greenLightComponent * 57.0f) * ambientLightIntensity);
            blueFogShort2  = 0;
        } else if (fr == 7) {
            skyTmp = (float)(short)(ambient[0] * 255.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            greenFogShort = 0;
            blueFogShort  = 0;
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent * 255.0f) * ambientLightIntensity);
            greenFogShort2 = 0;
            blueFogShort2  = 0;
        } else if (fr == 8) {
            redFogShort   = 0;
            greenFogShort = 0;
            skyTmp = (float)(short)(ambient[2] * 125.0f) * currentLightLevel;
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = 0;
            greenFogShort2 = 0;
            blueFogShort2  = (short)((float)(short)(lightModifier * 125.0f) * ambientLightIntensity);
        } else if (fr == 9) {
            skyTmp = (float)(short)(ambient[0]   * 49.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[1] * 52.0f) * currentLightLevel;
            greenFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[2]  * 62.0f) * currentLightLevel;
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent   * 49.0f) * ambientLightIntensity);
            greenFogShort2 = (short)((float)(short)(greenLightComponent * 52.0f) * ambientLightIntensity);
            blueFogShort2  = (short)((float)(short)(lightModifier       * 62.0f) * ambientLightIntensity);
        } else if (fr == 10) {
            skyTmp = (float)(short)(ambient[0]   * 179.0f) * currentLightLevel;
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[1] * 193.0f) * currentLightLevel;
            greenFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)(ambient[2]  * 227.0f) * currentLightLevel;
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            redFogShort2   = (short)((float)(short)(redLightComponent   * 179.0f) * ambientLightIntensity);
            greenFogShort2 = (short)((float)(short)(greenLightComponent * 193.0f) * ambientLightIntensity);
            blueFogShort2  = (short)((float)(short)(lightModifier       * 227.0f) * ambientLightIntensity);
        } else {
            float aR = ambient[0];
            skyTmp = (float)(short)(aR * (float)(int)g_ZoneInfo.FogColorRed[0]) * currentLightLevel;   // 0x007988FB
            redFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)((float)(int)g_ZoneInfo.FogColorGreen[0] * ambient[1]) * currentLightLevel;   // 0x007988ff
            greenFogShort = (short)(skyTmp * S);
            skyTmp = (float)(short)((float)(int)g_ZoneInfo.FogColorBlue[0] * ambient[2]) * currentLightLevel;   // 0x00798903
            blueFogShort = (short)(skyTmp * S);
            ambientLightIntensity = (lightModifier + greenLightComponent + redLightComponent) * FCON(0.33333334f);   // 0x005e856c
            float cR = redLightComponent;
            redFogShort2   = (short)((float)(short)(cR * (float)(int)g_ZoneInfo.FogColorRed[0]) * ambientLightIntensity);   // 0x007988FB
            float cG = greenLightComponent;
            greenFogShort2 = (short)((float)(short)(cG * (float)(int)g_ZoneInfo.FogColorGreen[0]) * ambientLightIntensity);   // 0x007988ff
            float cB = lightModifier;
            blueFogShort2  = (short)((float)(short)(cB * (float)(int)g_ZoneInfo.FogColorBlue[0]) * ambientLightIntensity);   // 0x00798903
        }
        if (redFogShort2 > redFogShort) redFogShort = redFogShort2;
        if (greenFogShort2 > greenFogShort) greenFogShort = greenFogShort2;
        if (blueFogShort2 > blueFogShort) blueFogShort = blueFogShort2;
        g_pEverQuest->FogRed = redFogShort;
        g_pEverQuest->FogGreen = greenFogShort;
        g_pEverQuest->FogBlue = blueFogShort;
    } else {
        // ================= OFF PATH (0x004b3379) =================
        colorBytes[2] = 0;
        colorBytes[1] = 0;
        colorBytes[0] = 0;
        s3dSetWorldSpecialAmbient(self->World, colorBytes);   // 0x007f9888
        _imp__t3dSetLightDefinitionColorIntensityList(self->AmbientLightDefinition, &ambient[0]);   // 0x007f9b40
        ambientLightIntensity = (ambient[2] + ambient[1] + ambient[0]) * FCON(0.33333334f);   // 0x005e856c
        char fr = g_0x0063b7c8;
        if (fr == 5) {
            redFogShort   = (short)(ambient[0]   * 24.0f);
            greenFogShort = (short)(ambient[1] * 57.0f);
            blueFogShort  = 0;
        } else if (fr == 6) {
            redFogShort   = (short)(ambient[0]   * 57.0f);
            greenFogShort = (short)(ambient[1] * 57.0f);
            blueFogShort  = 0;
        } else if (fr == 7) {
            redFogShort   = (short)(ambient[0] * 255.0f);
            greenFogShort = 0;
            blueFogShort  = 0;
        } else if (fr == 8) {
            redFogShort   = 0;
            greenFogShort = 0;
            blueFogShort  = (short)(ambient[2] * 125.0f);
        } else if (fr == 9) {
            redFogShort   = (short)(ambient[0] * 200.0f);
            greenFogShort = 0;
            blueFogShort  = 0;
        } else if (fr == 10) {
            redFogShort   = (short)(ambient[0]   * 179.0f);
            greenFogShort = (short)(ambient[1] * 193.0f);
            blueFogShort  = (short)(ambient[2]  * 227.0f);
        } else {
            redFogShort   = (short)((float)(int)g_ZoneInfo.FogColorRed[0] * ambient[0]);   // 0x007988FB
            greenFogShort = (short)((float)(int)g_ZoneInfo.FogColorGreen[0] * ambient[1]);   // 0x007988ff
            blueFogShort  = (short)((float)(int)g_ZoneInfo.FogColorBlue[0] * ambient[2]);   // 0x00798903
        }
        skyTmp = (float)redFogShort * currentLightLevel;
        g_pEverQuest->FogRed = (short)(skyTmp * ambientLightIntensity);
        skyTmp = (float)greenFogShort * currentLightLevel;
        g_pEverQuest->FogGreen = (short)(skyTmp * ambientLightIntensity);
        skyTmp = (float)blueFogShort * currentLightLevel;
        g_pEverQuest->FogBlue = (short)(skyTmp * ambientLightIntensity);
    }

doneFog:
    g_pEverQuest->SetTimedFog(0); // 0x00543a14
    self->CurrentAmbientLight = ambientLightIntensity;
}
