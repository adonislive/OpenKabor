extern int g_0x0063decc;
int __cdecl loadSpellEffectsFromFile();   // definer's C++ declaration; 0x004d77a6

#pragma optimize("a", on)

// Fills the SpellEffectRecord table at g_0x0063dec8 (256 x 0xAE8: p walks the records from Unknown004, r walks sub[0..2] at
// sub + 0x238). Every store goes through these byte-offset walkers on purpose (measured): the same stores by name
// through a typed SpellEffectRecordSub* change the code. Each line names the field it writes. The walker shape itself:
// The group base variable r starts at q-4 and
// the float walker is declared at r+4 (= q) -- a NON-ZERO offset from the group base.
// Measured: when the walker is declared at an offset from the group base, ECX anchors
// at the WALKER's address; when it is declared AT the group base, ECX rebases to q+4.
// Keeping r as the p-derived group IV preserves the original's in-place `add ecx,K`.
// 0x004d725d LoadAllEffects
// Mac (__Z14LoadAllEffectsv, in its EQ_Spell.cpp) and PPC (LoadAllEffects__Fv) name it; ours was EQ_Spell_IsSPAIgnoredByStacking,
// Mac's name for 0x004d7201. It resets the 256 records of the spell-effect table (g_0x0063dec8) to their defaults and reads
// the .eff files (loadSpellEffectsFromFile 0x004d77a6). Caller: CEverQuest::CEverQuest 0x005264cf.
int __cdecl LoadAllEffects()   // 0x004d725d
{
    int zero = 0;
    char* p = (char*)&g_0x0063decc;
    do {
        *(int*)(p - 4) = zero;   // SpellEffectRecord::Unknown000
        *(int*)p = zero;   // SpellEffectRecord::Unknown004
        char* r = p + 0x23C;
        int groupCounter = 3;
        do {
            *(unsigned char*)(r - 0x1D8) = (unsigned char)zero;   // sub[g].roleName[0]  (r = sub[g] + 0x238)
            float* normalPtr = (float*)(r + 4);
            int e = 0;
            do {
                *(unsigned char*)(r - 0x238 + 0x20 * e) = (unsigned char)zero;   // blitSprite[e][0]
                *(int*)(r - 0x1B8 + 4 * e) = -1;   // attachmentType[e]
                *(int*)(r - 0x1AC + 4 * e) = -1;   // effectType[e]
                *(unsigned char*)(r - 0x16 + 4 * e) = (unsigned char)zero;   // colorBGRA[e][2]
                *(unsigned char*)(r - 0x18 + 4 * e) = (unsigned char)zero;   // colorBGRA[e][0]
                *(unsigned char*)(r - 0x17 + 4 * e) = (unsigned char)zero;   // colorBGRA[e][1]
                *(float*)(r - 0xC + 4 * e) = 0.0f;   // gravity[e]
                *(int*)(r + 0x3C + 4 * e) = zero;   // lifespanMs[e]
                *(float*)(r + 0x48 + 4 * e) = 0.0f;   // spawnVelMul[e]
                *(int*)(r + 0x54 + 4 * e) = zero;   // spawnRateMs[e]
                *(float*)(r + 0x60 + 4 * e) = 0.0f;   // spawnScale[e]
                normalPtr[-1] = 0.0f;   // spawnNormal[3e]  (normalPtr = &spawnNormal[3e + 1])
                *(float*)(r + 0x24 + 4 * e) = 0.0f;   // spawnRadius[e]
                *(float*)(r + 0x30 + 4 * e) = 0.0f;   // spawnAngle[e]
                normalPtr[0] = 0.0f;   // spawnNormal[3e + 1]
                normalPtr[1] = 0.0f;   // spawnNormal[3e + 2]
                normalPtr += 3;
                e++;
            } while (e != 3);
            *(int*)(r - 0x20) = -1;   // effectMode
            *(int*)(r - 0x1C) = -1;   // soundRef
            char* scalePtr = r + 0x6D;
            char* colorPtr = r + 0x138;
            char* angleBPtr = r + 0xD8;
            int stateCounter = 12;
            char* spritePtr = r - 0x1A0;
            do {
                *(short*)(angleBPtr - 0x18) = (short)zero;   // spriteAngleA[k]  (angleBPtr = &spriteAngleB[k])
                *(short*)angleBPtr = (short)zero;   // spriteAngleB[k]
                *(float*)(colorPtr - 0x48) = 0.0f;   // spriteRadius[k]  (colorPtr = &spriteScale[k])
                *(short*)(angleBPtr + 0x48) = (short)zero;   // spriteType[k]
                *(float*)colorPtr = 1.0f;   // spriteScale[k]
                *(unsigned char*)spritePtr = (unsigned char)zero;   // spriteEffectSprite[k][0]  (spritePtr)
                *(float*)(colorPtr - 0xA8) = 0.0f;   // spriteSpin[k]
                *(unsigned char*)(scalePtr - 1) = (unsigned char)zero;   // spriteColorBGR[k][0]  (scalePtr = &spriteColorBGR[k][1])
                *(unsigned char*)scalePtr = (unsigned char)zero;   // spriteColorBGR[k][1]
                *(unsigned char*)(scalePtr + 1) = (unsigned char)zero;   // spriteColorBGR[k][2]
                angleBPtr += 2;
                colorPtr += 4;
                scalePtr += 3;
                stateCounter--;
                spritePtr += 0x20;
            } while (stateCounter != 0);
            r += 0x3A0;
            groupCounter--;
        } while (groupCounter != 0);
        p += 0xAE8;
    } while ((int)p < (int)((char*)&g_0x0063decc + 0x100 * 0xAE8));   // 0x006ec6cc
    loadSpellEffectsFromFile();   // 0x004d77a6
    return 1;
}
