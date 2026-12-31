// EQ_Spell.h -- shared class header.
// No base (the ctor 0x004d6b40 calls no base ctor); `new 0x110`. One record per line of the spell file; SpellManager holds them.
// SpellEffectRecord: the 256-record table at g_0x0063dec8 that OldParticleEffect points into; record 61 (0x00667810) is the splash StartCasting and DoFishingEvent play.
#ifndef EQ_SPELL_H
#define EQ_SPELL_H


struct SpellParticleSlot {        // one particle of a SpellParticleRecord block, 16 bytes (DoParticleEffectNew reads them; loadSpellEffectsFromFile defaults them)
    int particleId;               // +0x0  the particle definition index; <= 0 = an empty slot
    int minCasterLevel;           // +0x4  skipped while the caster's level is below it (an NPC caster counts as level 1)
    int attachTarget;             // +0x8  0 the position, 1 the caster (the default), 2 the target location, 3 the target
    int attachPoint;              // +0xC  0 none, 1 the model's DAG 0, 2 CH / CHEST_POINT, 3 HEAD_POINT, 4 L_POINT, 5 R_POINT, 6 BO_L / BOFOOTL, 7 BO_R / BOFOOTR, 8 WEAPON_POINT (the DAG names DoParticleEffectNew builds); any other value skips the slot
};

struct SpellParticleBlock {       // 0x44 bytes, one per effect type
    int soundId;                  // +0x00  DoSpellEffect plays it for that effect type
    SpellParticleSlot slots[4];   // +0x04
};

struct SpellParticleRecord {      // 0x10C bytes: the records at g_0x006ec6dc that EQ_Spell::NewParticleEffect points into (loadSpellEffectsFromFile 0x004d77a6 reads them)
    char name[0x40];              // +0x00  the ctor treats an empty name as no record
    SpellParticleBlock blocks[3]; // +0x40
};

struct SpellEffectRecordSub {
    char blitSprite[3][0x20];
    char roleName[0x20];          // +0x060  DoParticleEffect 0x0052bee2 compares it with "Source" / "Target" to pick the caster or the target
    int attachmentType[3];
    int effectType[3];
    char spriteEffectSprite[12][0x20];
    int effectMode;
    int soundRef;
    unsigned char colorBGRA[3][4];
    float gravity[3];
    float spawnNormal[9];
    float spawnRadius[3];
    float spawnAngle[3];
    int lifespanMs[3];
    float spawnVelMul[3];
    int spawnRateMs[3];
    float spawnScale[3];
    unsigned char spriteColorBGR[12][3];
    float spriteSpin[12];
    short spriteAngleA[12];
    short spriteAngleB[12];
    float spriteRadius[12];
    short spriteType[12];
    float spriteScale[12];
};

struct SpellEffectRecord {
    int Unknown000;               // +0x000  (ours: only the table initialiser 0x004d725d writes it -- 0; still unknown because nothing reads it)
    int Unknown004;               // +0x004  (ours: the same; still unknown because nothing reads it)
    SpellEffectRecordSub sub[3];
};

class EQ_Spell {
public:
    EQ_Spell(char* spellDataString);                                          // 0x004d6b40
    ~EQ_Spell();                                                              // 0x004d71a1 (frees the eight strings)
    unsigned char SpellAffectIndex(int) const;                                         // 0x004d79c8
    static bool IsSPAIgnoredByStacking(int);                                  // 0x004d7201 (MMOBUGS's, Mac's and PPC's name, a static member; ours: the free isAttributeStackable)
    bool IsStackableDot() const;                                              // 0x004c82dc (its this is the spell; MMOBUGS's name; ours: ICanSpellStackMultipleTimes)
    int SpellUsesDragonBreathEffect();                                        // 0x004d6b29 (OldParticleEffectIndex 0x3D..0x40)
    int IsPermIllusionSpell() const;                                          // 0x004d7a00 (MMOBUGS's, Mac's and PPC's name; ours: IsSpellWithShapeChangeEffect)

    int            ID;                                // +0x000  column 0; FindAffectSlot, IsStackBlocked, DoSpellEffect read it
    float          Range;                             // +0x004  column 9; CastSpell fld
    float          AERange;                           // +0x008  column 10; MoveMissile reads it as the area range. For an illusion spell the column holds the texture instead: eqspa_change_form 0x004ca8b2 passes (char)AERange as the new texture
    float          PushBack;                          // +0x00C  column 11; HitBySpell fmul
    float          PushUp;                            // +0x010  column 12; HitBySpell fld
    int            CastTime;                          // +0x014  column 13; item window prints it; GetFocusCastingTimeModifier
    int            FizzleTime;                        // +0x018  column 14; msg_launchspell_info. Zeal: RecoveryTime
    int            RecastTime;                        // +0x01C  column 15; msg_launchspell_info; CSpellBookWnd memorize code
    int            DurationType;                      // +0x020  column 16; CalcAffectChange, GetAACastingTimeModifier. Zeal: DurationFormula on Lucy
    int            DurationValue1;                    // +0x024  column 17; CalculateSpellDuration
    int            AoeDuration;                       // +0x028  column 18; EQMissile adds it to the clock; the icon colour tests it against 3000. For an illusion spell the column holds the gender code instead: eqspa_change_form 0x004ca8b2 keeps the gender for 0, swaps it for 4, else uses the value - 1
    short          Mana;                              // +0x02C  column 19; printed "Mana Cost: %d"
    short          Base[12];                          // +0x02E  column 20..31; CalcAffectChange, HitBySpell
    short          Max[12];                           // +0x046  column 32..43; CalcAffectChange, IsStackBlocked
    short          BookIcon;                          // +0x05E  column 44; EQ_3DView::DisplaySpells; every widened read is signed
    short          GemIcon;                           // +0x060  column 45; EQ_Main::draw 0x00454aa1, EQ_DragItem::draw 0x0044c2fe
    short          ReagentId[4];                      // +0x062  column 46..49; CastingRequirementsMet; ctor -1
    short          ReagentCount[4];                   // +0x06A  column 50..53; DoSpellCheck
    short          NoExpendReagent[4];                // +0x072  column 54..57; CastingRequirementsMet; ctor -1
    unsigned char  Calc[12];                          // +0x07A  column 58..69; CalcAffectChange, IsStackBlocked
    unsigned char  LightType;                         // +0x086  column 70; parser and Zeal; no other reader
    unsigned char  SpellType;                         // +0x087  column 71; 0 detrimental, 1 beneficial, 2 group only (Zeal); FindAffectSlot, CastSpell
    unsigned char  Activated;                         // +0x088  column 72; HitBySpell copies it to byte 3 of the buff record, which Zeal names Activated and says comes from the spell
    unsigned char  Resist;                            // +0x089  column 73; DoesSpellMatchFocusFilters
    unsigned char  Attrib[12];                        // +0x08A  column 74..85; SpellAffectIndex(int) searches it; ctor tests Attrib[0] == 0x4C
    unsigned char  TargetType;                        // +0x096  column 86; CastSpell, HitBySpell
    unsigned char  FizzleAdj;                         // +0x097  column 87; SpellFizzled
    unsigned char  Skill;                             // +0x098  column 88; printed "Skill: %s"; SpellFizzled
    unsigned char  Location;                          // +0x099  column 89; parser and Zeal; no other reader
    unsigned char  Environment;                       // +0x09A  column 90; parser and Zeal; no other reader
    unsigned char  TimeOfDay;                         // +0x09B  column 91; parser and Zeal; no other reader
    unsigned char  ClassLevel[16];                    // +0x09C  column 92..106; indexed by class id, so [0] is unused; printed "Level: %d"; 0xFF is CANNOT USE
    unsigned char  Unknown0AC[16];                    // +0x0AC  no access. Zeal: possibly more ClassLevel
    unsigned char  CastingAnim;                       // +0x0BC  column 107; StartCasting
    unsigned char  TargetAnim;                        // +0x0BD  column 108; ReportSuccessfulHit
    unsigned char  TravelType;                        // +0x0BE  column 109; EQMissile::ProcessMissile tests 3
    unsigned char  DisallowSit;                       // +0x0BF  column 111; parser and Zeal; no other reader
    unsigned char  Uninterruptible;                   // +0x0C0  column 133; CastingRequirementsMet reads it. Spelling fixed from Zeal's typo
    unsigned char  DotStackingExempt;                 // +0x0C1  column 135; parser and Zeal; IsStackableDot 0x004c82dc returns 0 when set
    unsigned char  Deleteable;                        // +0x0C2  column 136; CSpellBookWnd::HandleRightClickOnSpell returns when 0
    unsigned char  Unknown0C3;                        // +0x0C3  no access
    int            RecourseSpellId;                   // +0x0C4  column 137; CastSpell
    int            NoPartialResist;                   // +0x0C8  column 138; parser and Zeal; no other reader
    unsigned char  Unknown0CC;                        // +0x0CC  column 140; the last column; no other reader
    unsigned char  Unknown0CD;                        // +0x0CD  column 139; the column before it; no other reader
    short          Unknown0CE;                        // +0x0CE  no access. The CRC covers the first 0xCE bytes, so this is where the checked part ends
    char*          Name;                              // +0x0D0  column 1; printed "Spell: %s"; the dtor reads it
    char*          Target;                            // +0x0D4  column 2; parser and Zeal; only the dtor reads it
    char*          Extra;                             // +0x0D8  column 3; HitBySpell passes it to GetIndexFromZoneName; a zone short name for portals
    char*          YouCast;                           // +0x0DC  column 4; StartCasting; ctor default "You cast Unknown Spell."
    char*          OtherCasts;                        // +0x0E0  column 5; StartCasting; ctor default " casts Unknown Spell."
    char*          CastOnYou;                         // +0x0E4  column 6; ReportSuccessfulHit; ctor default "You feel bogus ..."
    char*          CastOnAnother;                     // +0x0E8  column 7; ReportSuccessfulHit; ctor default " is the victim of ..."
    char*          WearOff;                           // +0x0EC  column 8; RemovePCAffectex; ctor default "An unknown spell is gone."
    SpellEffectRecord* OldParticleEffect;                 // +0x0F0  ctor: table + index * 0xAE8; DoSpellEffect
    int            OldParticleEffectIndex;            // +0x0F4  column 110; ctor: 0..255 picks OldParticleEffect. Zeal says SpellAffectIndex, but the method SpellAffectIndex(int) has that name
    SpellParticleRecord* NewParticleEffect;           // +0x0F8  ctor: the SpellAnim'th record at g_0x006ec6dc, 0 when its name is empty; DoSpellEffect (blocks[type].soundId), DoParticleEffectNew (the slots)
    int            SpellAnim;                         // +0x0FC  column 132; ctor: picks NewParticleEffect
    int            Deities;                           // +0x100  column 112..128; ctor builds a bit mask from 17 columns; Zeal; no other reader
    unsigned char  NpcNoCast;                         // +0x104  column 129; parser and Zeal; no other reader
    unsigned char  Unknown105;                        // +0x105  no access
    short          AiPtBonus;                         // +0x106  column 130; parser and Zeal; no other reader
    int            Icon;                              // +0x108  column 131; CBuffWindow, CSpellBookWnd, CCursorAttachment
    int            ResistDiff;                        // +0x10C  column 134; parser and Zeal; no other reader. MMOBUGS: ResistAdj
};                                                                // 0x110 bytes

#endif // EQ_SPELL_H
