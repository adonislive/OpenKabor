// SkillManager.h -- shared class header (Phase 10 cosmetic).
// One skill's record: CEverQuest::CEverQuest 0x005264cf news 100 of them (0xD8 bytes each, `new SkillManager(skill)`)
// into SkillDict below., SkillManager field table (our code first, MMOBUGS / Mac as hints).
// A struct, as both local declarations it replaces were (the ctor 0x004d0e88 and CEverQuest's `new`).
#ifndef SKILLMANAGER_H
#define SKILLMANAGER_H

struct SkillManager {   // 0xD8 bytes
    SkillManager(short skill);   // 0x004d0e88 the ctor: fills the record for one skill id
    ~SkillManager();             // 0x0043777e: empty, the shared lone ret; on purpose no body here, as ~EQ_Button / ~CRaid:
                                 // a copy of it in an object can move a fold group's keeper, so dedefine.txt renames
                                 // ~CEverQuest's call

    int            nName;                 // +0x00  the skill's name string id: every skill window shows getString(SkillDict[skill]->nName); the ctor sets it per skill (MMOBUGS nName)
    int            ReuseTimer;            // +0x04  the skill's reuse time: DoPassageOfTime compares elapsed time with it, DoAttack reads it; the ctor sets it per skill (MMOBUGS ReuseTimer)
    char           Unknown08;             // +0x08  (ours: the ctor sets it per skill; still unknown because nothing reads it and no hint names it)
    char           Unknown09;             // +0x09  (ours: the ctor sets it for some skills; CSkillsSelectWnd::SetTypesToDisplay 0x004325c0 lists a skill the player has only while it is non-zero, splitting the list on AltTimer; still unknown because that filter is all our code shows and no hint names it)
    char           AltTimer;              // +0x0A  tested against 2 by EQ_Main::drawHotButton 0x004932bf, CActionsWnd and CHotButtonWnd; EQ_Main::draw 0x00454aa1 and CombatPageOnProcessFrame 0x00403775 read it (MMOBUGS AltTimer)
    char           Unknown0B;             // +0x0B  (ours: default 1; at 0 GetSkillLimit 0x004efa1a goes to GetMaxSkill 0x004ef9e6 and AtSkillLimit 0x004d0808 to its trade-skill path; still unknown because that branch is all our code shows and no hint names it)
    unsigned char  MinLevel[0x20];        // +0x0C  by class: the level the class gets the skill (setskill, setSkillsByLevel, BitchCanTrain, CTrainWnd, HasSkill)
    unsigned char  Unknown2C[0x20];       // +0x2C  (ours: the ctor writes it by class for classes 1 to 15; still unknown because nothing reads it)
    short          SkillCapsPre50[0x20];  // +0x4C  by class: the skill cap below level 50 (GetMaxSkill 0x004ef9e6, GetKunarkThreshold 0x004d074f, HasSkill 0x004b9f08); default 0xFF (MMOBUGS SkillCapsPre50)
    short          BaseDamage;            // +0x8C  GetSkillBaseDamage reads it into baseDamage; DoAttack
    short          ImageIndex;            // +0x8E  index into the image table at 0x0079541C in drawHotButton 0x004932bf; EQ_DragItem::draw 0x0044c2fe and EQ_Main::draw 0x00454aa1 read it; default 0x74
    short          ImageIndex2;           // +0x90  the same in drawHotButton 0x004932bf; EQ_Main::draw 0x00454aa1 reads it; default 0x75
    char           pad092[2];             // +0x92  (alignment before the float Accuracy; not accessed by any function here)
    float          Accuracy;              // +0x94  the ctor sets it, and nothing reads it (MMOBUGS Accuracy)
    short          SkillCapsPost50[0x20]; // +0x98  by class: the skill cap above level 50 when the expansions allow it (GetMaxSkill 0x004ef9e6, GetKunarkThreshold 0x004d074f); default -1 (MMOBUGS SkillCapsPost50)
};                                                                // 0xD8 bytes

// The skill table: SkillManager* [100], one record per skill id, filled by CEverQuest::CEverQuest 0x005264cf
// (Mac / MMOBUGS SkillDict). An alias, so the link name stays g_0x007f7aec; the global is declared once at the end of this header,
// as  extern "C" SkillManager* g_0x007f7aec[100];
#define SkillDict g_0x007f7aec   // 0x007f7aec

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" SkillManager* g_0x007f7aec[100];   // SkillDict

#endif // SKILLMANAGER_H
