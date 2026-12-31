extern int g_0x00798618; // g_hoveredEntityID
#include "EQMisc.h"   // StartWorldDisplayZoneIndex
extern int g_0x007b9648; // ZoneID
// 0x004bb9c7 EQ_Character_encum_factor
// thiscall, this=ESI, float math, returns encumbrance factor

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (cdecl) -- own pick-any copy


#include "StringTable.h"


#include "CEverQuest.h"

#include "EQ_Character.h"
#include "EQPlayer.h"
void max_encumbrance();   // the definer's declaration (?max_encumbrance@@YAXXZ, 0x004bb8e3)
// 0x004bb9c7

float EQ_Character::encum_factor()
{
    float currentWeight = (float)((short)cur_encumbrance());
    union { void (__cdecl* f)(); short (EQ_Character::*m)(); } u;   // 0x004bb8e3: the definer's free function (the Str thunk), called with this in ECX as before
    u.f = &::max_encumbrance;   // 0x004bb8e3
    float maxWeight = (float)(this->*u.m)();
    float encumbranceFactor = 1.0f;

    if (SpawnInfo != 0) {
        float currentHP = (float)Cur_HP(SpawnInfo->Type);
        int maxHP = Max_HP(SpawnInfo->Type);
        int d14v = Unknown0D14;
        int threshold = (d14v != 0) ? (d14v - d14v) : 3;

        if (currentHP < (float)maxHP && (int)Level > threshold) {
            float healthRatio = currentHP / (float)maxHP;
            if (healthRatio >= 0.2f || currentHP >= 50.0f) {
                if (healthRatio < 0.33f && currentHP < 100.0f)
                    encumbranceFactor = 0.75f;
            } else {
                encumbranceFactor = 0.5f;
            }
        }

        if (currentWeight <= maxWeight) {
            if (g_0x00798618 >= 0) {
                if (g_0x00798618 != 1)
                    return encumbranceFactor;
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_ENCUMBERED, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            }
            g_0x00798618 = 0;
            return encumbranceFactor;
        }
        if (g_0x00798618 < 0 || g_0x00798618 == 0) {
            g_0x00798618 = 1;
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_ARE_ENCUMBERED, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        }
        do {
            if (maxWeight != 0.0f) {
                float over = currentWeight - maxWeight;
                do {
                    encumbranceFactor = encumbranceFactor - over / (maxWeight + maxWeight);
                    if (encumbranceFactor < 0.0f)
                        encumbranceFactor = 0.0f;
                } while (encumbranceFactor < 0.0f);
                if (StartWorldDisplayZoneIndex != 0x97)   // 0x007b9648
                    return encumbranceFactor;
                return 1.0f;
            }
            EQTRACE((int)"******ERROR max_encumbrance() returned a zero!\n");   // 0x00402314; 0x00606624
        } while (maxWeight != 0.0f);
        return encumbranceFactor;
    }
    return 1.0f;
}
