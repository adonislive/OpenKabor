#include "EQ_Character.h"   // the constants this file now names
// 0x004ef2aa
int __cdecl TradeSkill(int skillId)   // PPC TradeSkill__Fi: is skillId a tradeskill
{
    if (skillId != SKILL_TINKERING) {
        if (skillId > 0x3a) {
            if (skillId > 0x3d) {
                if (skillId > 0x3e) {
                    if (skillId > 0x41) {
                        if (skillId > 0x43) {
                            if (skillId > 0x45) {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    }
                } else {
                    return 0;
                }
            }
        } else {
            return 0;
        }
    }
    return 1;
}
