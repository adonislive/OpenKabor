extern int g_0x00763ba8; // zone restriction flag
// 0x004ba03a EQ_Character_InitMyLanguages

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

#include "EQ_Character.h"
// 0x004ba03a

void EQ_Character::InitMyLanguages()
{
    unsigned char cls = Class;
    if ((cls == CLASS_WARRIOR || cls == CLASS_PALADIN || cls == CLASS_RANGER) && Skills[SKILL_TAUNT] >= 254)
        Skills[SKILL_TAUNT] = 0;

    unsigned char *langs = Languages;
    int *fillp = (int *)langs;
    for (int rem = 8; rem != 0; rem--)
        *fillp++ = 0;

    if (Class == CLASS_ROGUE)
        Languages[10] = 100;

    if (g_0x00763ba8 != 0) {
        // SIMPLE switch (table 0x4ba2f6)
        int race = (unsigned short)Race;
        if (race <= 0x80) {
            int idx = race - 1;
            if (race != RACE_IKSAR) {
                switch (idx) {
                case 0:
                    langs[0] = 100;
                    goto end;
                case 1:
                    Languages[1] = 100; langs[0] = 100;
                    goto end;
                case 2:
                    Languages[2] = 100; langs[0] = 100;
                    goto end;
                case 3:
                    Languages[3] = 100;
                    goto end;
                case 4:
                    Languages[3] = 100; Languages[12] = 0x19;
                    goto end;
                case 5:
                    Languages[4] = 100; Languages[12] = 0x19;
                    goto end;
                case 6:
                    Languages[3] = 100; langs[0] = 100;
                    goto end;
                case 7:
                    Languages[5] = 100; Languages[8] = 0x19;
                    goto end;
                case 8:
                    Languages[6] = 100;
                    goto end;
                case 9:
                    Languages[7] = 100;
                    goto end;
                case 10:
                    Languages[9] = 100;
                    goto end;
                case 11:
                    Languages[8] = 100; Languages[5] = 0x19;
                    goto end;
                }
            } else {
                Languages[18] = 100;
            }
        } else {
            if (race != RACE_VAH_SHIR) {
                if (race == 0x14a) {   // a race id without a client text (GetRaceDesc names none): stays a number
                    Languages[13] = 100;
                }
            } else {
                Languages[24] = 100; Languages[16] = 100;
            }
        }
    } else {
        // FULL switch (table 0x4ba326)
        int race = (unsigned short)Race;
        if (race <= 0x80) {
            int idx = race - 1;
            if (race != RACE_IKSAR) {
                switch (idx) {
                case 0:
                    langs[0] = 100;
                    goto end;
                case 1:
                    Languages[1] = 100; langs[0] = 100;
                    goto end;
                case 2:
                    Languages[2] = 100; langs[0] = 100;
                    goto end;
                case 3:
                    Languages[3] = 100; langs[0] = 100;
                    goto end;
                case 4:
                    Languages[3] = 100; langs[0] = 100; Languages[4] = 0x19; Languages[12] = 0x19;
                    goto end;
                case 5:
                    Languages[4] = 100; Languages[3] = 0x19; langs[0] = 100; Languages[12] = 0x19; Languages[23] = 100;
                    break;
                case 6:
                    Languages[3] = 100; langs[0] = 100;
                    goto end;
                case 7:
                    Languages[5] = 100; Languages[8] = 0x19; langs[0] = 100;
                    goto end;
                case 8:
                    Languages[6] = 100; langs[0] = 0x5f; Languages[23] = 100;
                    break;
                case 9:
                    Languages[7] = 100; langs[0] = 0x5f; Languages[23] = 100;
                    break;
                case 10:
                    Languages[9] = 100; langs[0] = 100;
                    goto end;
                case 11:
                    Languages[8] = 100; Languages[5] = 0x19; langs[0] = 100;
                    goto end;
                }
            } else {
                Languages[18] = 100; Languages[23] = 100; langs[0] = 0x5f;
            }
        } else {
            if (race != RACE_VAH_SHIR) {
                if (race == 0x14a) {   // a race id without a client text (GetRaceDesc names none): stays a number
                    Languages[13] = 100; langs[0] = 100; Languages[6] = 0x19;
                }
            } else {
                Languages[24] = 100; langs[0] = 100; Languages[2] = 0x19; Languages[16] = 100;
            }
        }
    }
end:

    if (g_0x00763ba8 == 0) {
        short bonus;
        if (((((short)Int()) - 0x4b) & ~1) < 0)
            bonus = 0;
        else if (((((short)Int()) - 0x4b) & ~1) > 0x3c)
            bonus = 0x1e;
        else
            bonus = (short)((((short)Int()) - 0x4b) >> 1);

        EQTRACE((int)"int_bonus = %d\n", bonus);   // 0x00402314; 0x00606614

        int n = 0x20;
        do {
            unsigned char b = *langs;
            if (b > 0 && b < 100) {
                int nv = b + bonus;
                if (nv > 100)
                    nv = 100;
                *langs = (unsigned char)nv;
            }
            langs++;
            n--;
        } while (n != 0);
    }
}
