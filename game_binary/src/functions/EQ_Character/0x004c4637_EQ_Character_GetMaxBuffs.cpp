
// 0x004c4637 EQ_Character_GetMaxBuffs
// Zeal at this address (int GetMaxBuffs(), game_structures.h:1029; Zeal's names outrank MMOBUGS's).
// Mac (__ZNK12EQ_Character13GetMaxEffectsEv), PPC (GetMaxEffects__12EQ_CharacterCFv) and MMOBUGS's list (EQClasses.cpp:4210) call
// it GetMaxEffects. Ours was GetMaxEffect_Buffs. It returns the number of buff slots.
#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004c4637
unsigned char EQ_Character::GetMaxBuffs() const {
    if(!this) return 15; EQPlayer* spawn=SpawnInfo; if(!spawn) return 15;
    if((char)spawn->Type==1) return 30; return 15; }
