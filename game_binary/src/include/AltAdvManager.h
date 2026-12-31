// AltAdvManager.h -- shared class header.
// No base (the ctor 0x004b74f9 calls no base ctor); one object, `new 0x38c` in CEverQuest::CEverQuest, held in
// g_pAltAdvManager (below). The table of abilities, one AltAdvEntry per ability id.
// Methods: the folder's definers (the free handler msg_update_alt_abils 0x004e33eb, once filed here, is in CEverQuest/).
#ifndef ALTADVMANAGER_H
#define ALTADVMANAGER_H

#include "CXStr.h"
#include "CXRect.h"

class EQPlayer; class EQ_Character; class EQ_PC; class AltAdvEntry;
class AltAdvManager {
public:
    AltAdvManager();                                 // ctor 0x004b74f9
    char IsAbilityReady(EQ_PC*, int*, int*);                                     // 0x004b755b
    int CalculateHideTimeReduce(EQ_Character*);                                         // 0x004b75d8
    unsigned int GetCalculatedTimer(EQ_PC*, short);                            // 0x004b761a
    int GetNextAbilityCost(short, short);                                     // 0x004b7802 (MMOBUGS's, Mac's and PPC's name; ours: CalculateAbilityPointCost)
    int TotalPointsInSkill(int, int);                                         // 0x004b78a9
    int CalculateStalwartEnduranceChance(EQ_Character*);                                // 0x004b78fd
    int CalculateLoHHarmTouchReuseTimer(EQ_PC*, int);                          // 0x004b7952 (MMOBUGS's, Mac's and PPC's name; ours: AdjustSpellRecastTimeByClassAbility)
    int CalculateSingingMasteryMod(EQ_Character*, int);                               // 0x004b79ab (MMOBUGS's, Mac's and PPC's name; ours had it swapped with 0x004b7a1a)
    int CalculateInstrumentMasteryMod(EQ_Character*);                                   // 0x004b7a1a (MMOBUGS's, Mac's and PPC's name; ours had it swapped with 0x004b79ab)
    int CalculateFleetOfFoot(EQ_Character*);                                          // 0x004b7a4c (MMOBUGS's, Mac's and PPC's name; ours: GetRunSpeedAbilityLevel)
    int CalculateNimbleEvasionChance(EQ_Character*);                                  // 0x004b7a5d (MMOBUGS's, Mac's and PPC's name; ours: CheckHidingSkillBonus)
    int CalculateDoubleAttackChance(EQ_Character*, int, int);                         // 0x004b7a9c (MMOBUGS's, Mac's and PPC's name; ours: CalculateArcheryBonusFromAbilities)
    int CalculateMitigationBoost(EQ_Character*, int);                                 // 0x004b7b48
    int CalculateSpellCastingMastery(EQ_Character*);                                  // 0x004b7bb8
    int CalculateMaxHPAA(EQ_PC*, int);                                           // 0x004b7bfc
    int CalculateMaxStatAA(EQ_Character*, int);                                         // 0x004b7d0c
    int GetAbilityTitle(EQPlayer*);                                               // 0x004b7db5
    int AltSkillReqs(EQ_PC*, int);                                               // 0x004b7e8a (MMOBUGS's, Mac's and PPC's name; ours: CheckAbilityRequirements)
    int GetAALevelNeeded(EQ_PC*, short);                                         // 0x004b805e  (MMOBUGS's, Mac's and PPC's name; ours: GetAbilityRequiredLevel; every caller runs it on the AltAdvManager, and it reads the manager's ability table)
    int CheckCharacterMeetsAbilityLevelRequirement(EQ_PC*, int, int);            // 0x004b80f0
    int CanTrainAbility(EQ_PC*, int);                                            // 0x004b812a
    int AbilitiesByClass(int, int);                                           // 0x004b8231 (MMOBUGS's, Mac's and PPC's name; ours: Add_MGB_for_Beastlords_fix)
    void GetAbilityReqs(char*, int);                                          // 0x004b8b78

    AltAdvEntry* Abilities[0xE3];                 // +0x000  indexed by ability id; the ctor news each
};                                                                // 0x38C bytes

#define g_pAltAdvManager       g_0x0063d724   // 0x0063d724  the one AltAdvManager; CEverQuest::CEverQuest news it

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" AltAdvManager* g_0x0063d724;   // g_pAltAdvManager

#endif // ALTADVMANAGER_H
