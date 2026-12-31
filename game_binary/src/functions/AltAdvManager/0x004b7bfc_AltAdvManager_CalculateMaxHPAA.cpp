extern const double g_0x005e8608;   // 0x005e8608 .rdata 1.5 (const: the binary holds it in .rdata; defined in AltAdvManager_data.cpp)
extern const double g_0x005e8610;   // 0x005e8610 .rdata 1.25 (const; defined in AltAdvManager_data.cpp)
extern const double g_0x005e8618;   // 0x005e8618 .rdata 10.0 (const; shared with 0x004b961b, 0x00530fd3, 0x0054e6ac; defined once, after its last caller)
extern const double g_0x005e8620;   // 0x005e8620 .rdata 5.0 (const; defined in AltAdvManager_data.cpp)

// 0x004b7bfc AltAdvManager_CalculateMaxHPAA - attempt t11
// Use switch + int cls to trigger DEC chain + MOVZX

#pragma optimize("s", on)

extern "C" double g_0x005e7950;

#include "EQ_Character.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
int AltAdvManager::CalculateMaxHPAA(EQ_PC* character, int multiplier)   // 0x004b7bfc
{
    double bonus = 0.0;
    int rv = 0;
    if (character == 0) goto end;
    {
        EQPlayer* charInfo = character->SpawnInfo;
        if (charInfo == 0) goto end;
        if (charInfo->Type != 0) goto end;
        if ((int)charInfo->ActorInfo == 0) goto end;
    }

    {
        int rank = ((EQ_Character*)character)->GetAbility(0x1c); // 0x004c3fb0
        if (rank != 0) {
            if (rank == 1)      bonus = 2.0;   // 0x005e8628: the literal the runtime's powhlp shares
            else if (rank == 2) bonus = g_0x005e8620;
            else if (rank == 3) bonus = g_0x005e8618;

            if (((EQ_Character*)character)->GetAbility(0x78)) { // 0x004c3fb0
                double tmp = bonus;
                tmp += 2.0;   // 0x005e8628
                bonus = tmp;
            }
        }
    }

    {
        int pts = ((EQ_Character*)character)->GetAbility(0x8f); // 0x004c3fb0
        if (pts != 0) {
            int cap = (int)Abilities[0x8f]->RanksPerLevel
                    * ((int)character->Level - 0x3c);
            if (pts > cap) pts = cap;
            if (pts != 0) {
                double addPart = 0.0;
                int cls = character->Class;
                switch (cls) {
                case CLASS_WARRIOR:
                    addPart = (double)pts * g_0x005e8608;
                    break;
                case CLASS_PALADIN:
                case CLASS_SHADOWKNIGHT:
                    addPart = (double)pts * g_0x005e8610;
                    break;
                }
                bonus += addPart;
            }
        }
    }
    {
        double conv = (double)multiplier;
        conv *= bonus;
        conv *= g_0x005e7950;
        rv = (int)conv;
    }
end:
    return rv;
}
