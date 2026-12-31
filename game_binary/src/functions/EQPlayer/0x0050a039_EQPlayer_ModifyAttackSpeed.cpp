#include "EQ_Container.h"
extern const float g_0x005e85ac;   // .rdata 0.0025f (was extern int read as *(float*)&g)
// 0x0050a039 EQPlayer_ModifyAttackSpeed

extern "C" int g_0x005e577c;

#include "EQ_Character.h"

#include "EQPlayer.h"
#include "EQ_PC.h"
unsigned int EQPlayer::ModifyAttackSpeed(unsigned int baseAttackDelay, int isRangedAttack)   // 0x0050a039
{
    EQ_Character *charInfo = CharInfo;

    if (baseAttackDelay != 0) {
        short spellMod = charInfo->TotalSpellAffects(0x0b, true, 0);
        if (spellMod > 0) {
            double dMod = (double)(int)spellMod;
            dMod *= (double)*(float*)&g_0x005e577c;
            baseAttackDelay = (unsigned int)((double)baseAttackDelay / dMod);
        }

        if (isRangedAttack != 0) {
            EQ_Item** slots = &((EQ_PC*)charInfo)->Inventory[22];
            int slotIndex = 0x16;
            while (slotIndex <= 0x1D) {
                EQ_Container* item = (EQ_Container*)*slots;
                if (item != 0) {
                    if (item->Type == 1) {
                        if (item->Combine == 2) {
                            if (item->WeightReduction > 0) {
                                int speedVal = (int)item->WeightReduction;
                                float fSpeed = (float)speedVal;
                                fSpeed *= g_0x005e85ac;
                                fSpeed *= (float)baseAttackDelay;
                                int r = (int)fSpeed + 1;
                                if (baseAttackDelay - (unsigned int)r > 1000u) {
                                    baseAttackDelay -= (unsigned int)r;
                                }
                                goto done;
                            }
                        }
                    }
                }
                slotIndex++;
                slots++;
            }
        }
    }

done:
    return baseAttackDelay;
}
