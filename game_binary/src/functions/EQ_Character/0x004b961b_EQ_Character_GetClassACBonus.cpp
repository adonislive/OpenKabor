extern const double g_0x005e8618;   // 0x005e8618 .rdata 10.0 (const; shared with 0x004b7bfc, 0x00530fd3, 0x0054e6ac; defined once, after its last caller)
extern const double g_0x005e8650;   // 0x005e8650 .rdata 6.66667 (const; defined in EQ_Character_data.cpp)
// 0x004b961b EQ_Character_GetClassACBonus - real C++

extern "C" double g_0x005e7950;

#include "EQ_Character.h"
// 0x004b961b

short EQ_Character::GetClassACBonus(short agility)
{
    int acBonus = 0;
    char classId = (char)Class;
    if (classId == CLASS_MONK) {
        unsigned char level = Level;
        int cap = 0x1e;
        int softcap = 0xe;
        if (level > 0xe)  { cap = 0x20; softcap = 0xf; }
        if (level > 0x1d) { cap = 0x22; softcap = 0x10; }
        if (level > 0x2c) { cap = 0x24; softcap = 0x11; }
        if (level > 0x32) { cap = 0x26; softcap = 0x12; }
        if (level > 0x36) { cap = 0x28; softcap = 0x14; }
        if (level > 0x3b) { cap = 0x2d; softcap = 0x18; }
        if (level > 0x3d) { cap = 0x2f; softcap = 0x18; }
        if (level > 0x3f) { cap = 0x32; softcap = 0x18; }
        if (level > 0x40) { cap = 0x35; softcap = 0x18; }

        int enc = ((short)cur_encumbrance());
        if (enc < cap - 1) {
            unsigned char lv = Level;
            double bonus;
            if (lv < 0x1e)
                bonus = (double)(lv + 5);
            else
                bonus = (double)(lv + 5);
            if (enc > softcap) {
                double over = (double)(enc - softcap) * g_0x005e8650;
                if (over > 100.0) over = 100.0;   // 0x005e61f8
                bonus = (100.0 - over) * g_0x005e7950 * bonus;   // 0x005e61f8
                if (bonus < 0.0) bonus = 0.0;   // 0x005e84f0
            }
            bonus = bonus * 4.0;
            acBonus = (int)(bonus * 0.3333333333333333);
        }
        int enc2 = ((short)cur_encumbrance());
        if (enc2 > cap + 1) {
            unsigned char lv = Level;
            double bonus2;
            if (lv < 0x1e)
                bonus2 = (double)(lv + 5);
            else
                bonus2 = (double)(lv + 5);
            double frac = ((double)enc2 - ((double)cap - g_0x005e8618)) * g_0x005e7950;
            if (frac > 1.0) frac = 1.0;   // 0x005e8638
            bonus2 = bonus2 * 4.0;
            bonus2 = bonus2 * 0.3333333333333333;
            acBonus -= (int)(bonus2 * frac);
        }
    }
    else if (classId == CLASS_ROGUE) {
        int ag = agility;
        if (ag > 0x4b) {
            unsigned char level = Level;
            if (level > 0x1d) {
                int v = level - 0x1a;
                if (ag >= 0x50) {
                    if (ag < 0x55) v = v * 2;
                    else if (ag < 0x5a) v = v * 3;
                    else if (ag < 0x64) v = v * 4;
                    else v = v * 5;
                }
                int r = v / 4;
                if (r > 0xc) r = 0xc;
                acBonus = r;
            }
        }
    }
    else if (classId == CLASS_BEASTLORD) {
        unsigned char level = Level;
        int ag = agility;
        if (level > 0xa) {
            int v = level - 6;
            if (ag >= 0x50) {
                if (ag < 0x55) v = v * 2;
                else if (ag < 0x5a) v = v * 3;
                else if (ag < 0x64) v = v * 4;
                else v = v * 5;
            }
            int r = v / 5;
            if (r > 0x10) r = 0x10;
            acBonus = r;
        }
    }

    if (Race == RACE_IKSAR) {
        int lv = Level;
        if (lv > 0x23) lv = 0x23;
        if (lv < 0xa) lv = 0xa;
        acBonus += lv;
    }
    return (short)acBonus;
}
