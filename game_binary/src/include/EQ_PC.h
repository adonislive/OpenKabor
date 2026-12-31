// EQ_PC.h -- shared class header.
// Not polymorphic (Mac: no vtable). Derived from EQ_Character (ctor 0x004ce53e calls the base ctor, memsets 0x2104;
// dtor 0x004ce927 ends with ~EQ_Character). Size 0x2104. Member names: Mac names, else the callgraph's labels;
// signatures: the definitions'. Field names: Zeal GAMECHARINFO names where our code agrees, else names our own
// byte-identical code proves (evidence in each comment); UnknownXXXX where no functions here proves a name. The character global
// g_0x007f94e8 is an EQ_PC*: callers read it as ((EQ_PC*)g_0x007f94e8)->Field.
#ifndef EQ_PC_H
#define EQ_PC_H

#include "EQ_Character.h"

class EQ_Item;

class EQ_PC : public EQ_Character {
public:
    EQ_PC(EQ_PC* profile);                                                  // 0x004ce53e  (Mac EQ_PC(EQ_PC*); int* gives the same bytes)
    ~EQ_PC();                                                               // 0x004ce927
    int IsAGroupMember(char* playerName);                                   // 0x004ce9d6
    void InitPlayerStart(short raceId, unsigned char classId, int cityId);  // 0x004cea24
    void EmptyPossessionSlots();                                            // 0x004cfef0 (MMOBUGS's and PPC's name; ours: InitializeInventorySlots)
    void RefreshMe(int shouldResetMana);                                    // 0x004cff43 (MMOBUGS's name; ours: ResetPlayerStats)
    void PrepareForRepop(int* killerType);                                  // 0x004cff9d
    void RefitNewbieEQ();                                                   // 0x004d020f
    char RemoveMyAffect(short buffSlot);                                    // 0x004d0337
    void ProcessFatigue();                                                  // 0x004d0424
    void DetermineQuestExpGained(int expAmount);                            // 0x004d0565
    void ProcessAirSupply();                                                // 0x004d0568
    int MaxAirSupply();                                                     // 0x004d064f
    void SetFatigue(int fatigueValue);                                      // 0x004d06c8
    int numInParty();                                                       // 0x004d06f0
    char AtSkillLimit(short skillId);                                       // 0x004d0808  (Mac EQ_PC::AtSkillLimit(short))
    void CheckSkillImprove(short skillId, float amount);                    // 0x004d0c0e  (empty; same code as EQ_Overlay slot 0)
    int GetArmorType(int slot);                                             // 0x004d0c11
    void SetArmorType(int slot, int material);                              // 0x004d0c5d
    void InitializeNewPCVariables(int flag);                                // 0x004d0c85 (MMOBUGS's and PPC's name; ours: InitializePlayerCharacterData)
    void DestroyHeldItemOrMoney();                                          // 0x004d0d88
    int can_use_item(EQ_Item* itemPtr);                                          // 0x004bb8e8  (the callgraph's can_use_item; was the stand-in EQ_ci -- this = the character: it reads Race, Class, Level, Deity)

    int            BindZoneId[5];         // +0x0EC4  [0] = Zeal ZoneBoundId, [4] = Zeal ZoneBirthId (InitPlayerStart 0x004cea24 sets [0] and copies it into [1..4]; PrepareForRepop 0x004cff9d moves the player to [0]; HitBySpell's bind affinity sets [0] to the current zone)
    float          BindY[5];              // +0x0ED8  (Zeal: [0] ZoneBoundY, [4] ZoneBirthY; EQ_PC ctor 0x004ce53e zeroes all five)
    float          BindX[5];              // +0x0EEC  (Zeal: [0] ZoneBoundX, [4] ZoneBirthX)
    float          BindZ[5];              // +0x0F00  (Zeal: [0] ZoneBoundZ, [4] ZoneBirthZ; EQ_PC ctor sets all five to 9.0)
    float          Unknown0F14[5];        // +0x0F14  (ours: InitPlayerStart 0x004cea24 sets [0] to 0 together with the bind Y/X/Z for race 0x82; still unknown because nothing reads it)
    _GAMEBUFFINFO  BankItemState[8];      // +0x0F28  the bank item's buff record (EQ_Equipment +0x114, EffectBuffType .. HouseLockID) as SavePC 0x00535eca saves it
    _GAMEBUFFINFO  BankBagItemState[80];  // +0x0F78  the same for the 8 bank bags x 10 slots
    int            Unknown1298;           // +0x1298  (ours: the EQ_PC ctor stores time(0) - 0x1E0; still unknown because nothing reads it)
    short          BankItemId[8];         // +0x129C  the bank item's ID (+0xB4) as SavePC saves it, 0xFFFF = empty
    short          BankBagItemId[80];     // +0x12AC  the same for the 8 bank bags x 10 slots
    short          Deity;           // +0x134C  Zeal Deity (ctor: 0x18C)
    short          GuildId;               // +0x134E  (Zeal; ours: GuildInvite 0x0052edc0 / GuildRemove 0x0052f075 send it as the packet's guildId; ctor 0xFFFF = no guild)
    int            CreationTime;          // +0x1350  (EQ_PC ctor 0x004ce53e, new-character path: time(0); HandleWorldMessage sends it beside MinutesPlayed)
    int            Unknown1354;           // +0x1354  (ours: not accessed by any function here; still unknown because nothing reads or writes it)
    int            MinutesPlayed;         // +0x1358  (DoPassageOfTime 0x004c131d adds 1 every 60000 ms; ctor zeroes it)
    unsigned char  Unknown135C;           // +0x135C  (ours: FinalizeNewPCAndSendToWorld 0x0040c966 / DoCharacterCreation 0x0053901e set 0x7F for a new character, next to Hunger / Thirst = 4500; still unknown because nothing reads it)
    unsigned char  Unknown135D;           // +0x135D  (ours: the same 0x7F at creation; still unknown because nothing reads it)
    char           Fatigue;               // +0x135E  (ours: fatigue -- SetFatigue 0x004d06c8 stores it, clamped 0..100; ProcessFatigue 0x004d0424 raises it when hungry, thirsty or running; the inventory label shows 100 - it; ProcessControls refuses to run at 0x5a or above; ctor 0x64)
    char           IsPlayerKill;          // +0x135F  (HandleSpawnAppearanceMessage 0x004df52a type 4: the player's EQPlayer::IsPlayerKill is copied here)
    unsigned char  HighestLevel;          // +0x1360  (LevelUpAffects 0x004eff2d raises it to the new level; HasSkill 0x004b9f08 lets a lower level use skills up to min(level + 2, this); ctor 1)
    char           AnonymousState;        // +0x1361  (Zeal; ours: HandleSpawnAppearanceMessage copies the player's EQPlayer::AnonymousState here)
    char           IsGameMaster;          // +0x1362  (HandleSpawnAppearanceMessage copies the player's EQPlayer::IsGameMaster here; SavePC 0x00535eca tests it)
    unsigned char  GuildStatus;           // +0x1363  (Zeal; ours: sent as the packet's guildRank, 2 = leader (GuildLeader / GuildWar / GuildPeace require it); ctor 0xFF)
    short          Drunkness;             // +0x1364  (Zeal: BYTE; ours: short -- DoDrinkEatPoison 0x004223ca adds alcohol, capped at 200; DoPassageOfTime counts it down; the stat functions scale by it)
    char           pad1366[0x2];          // +0x1366  (alignment before the int SpellGemCanUseOffset; not accessed by any function here)
    int            SpellGemCanUseOffset[10]; // +0x1368  (ours: the EQPlayer ctor 0x00506802 adds the time base to each into ActorInfo+0xD8.. -- the per-gem times CCastSpellWnd::RefreshSpellGemButtons 0x0040a7d3 compares the timer with, StopSpellCast clears -- the same offset + time base as CanUseOffset; PrepareForRepop zeroes them with MemorizedSpell)
    char           GroupMemberName[6][0x40]; // +0x1390  (IsAGroupMember 0x004ce9d6 / numInParty 0x004d06f0 compare against it; AddGroupMember 0x004f1b5b copies a name in)
    int            GroupMember[6];        // +0x1510  group member spawn pointers (numInParty; msg_wldgroup clears them with the names)
    int            AlternateAdvancementExperience;           // +0x1528  Zeal AlternateAdvancementExperience
    char           Unknown152C;           // +0x152C  (ours: InitializeNewPCVariables 0x004d0c85 zeroes it with the AA experience; still unknown because only that clear touches it)
    char           AlternateAdvancementShareOfExpPercent;           // +0x152D  Zeal AA share of exp
    unsigned char  HairColor;             // +0x152E  (SetPlayerAppearanceFromNewPC 0x0040c68b copies these six into the EQPlayer fields of the same name; CFacePick's view names them too; InitializeNewPCVariables 0x004d0c85 sets them to 0xFF)
    unsigned char  BeardColor;            // +0x152F
    unsigned char  EyeColor1;             // +0x1530
    unsigned char  EyeColor2;             // +0x1531
    unsigned char  HairStyle;             // +0x1532
    unsigned char  BeardStyle;            // +0x1533
    char           pad1534[0x4];          // +0x1534  (unknown bytes: not accessed by any function here)
    int            ArmorType[22];         // +0x1538  per equipment slot (GetArmorType 0x004d0c11 / SetArmorType 0x004d0c5d)
    int            Unknown1590[22];       // +0x1590  (ours: InitializeNewPCVariables 0x004d0c85 zeroes it with ArmorType; still unknown because nothing reads it)
    unsigned short AlternateAdvancementAbility[120]; // +0x15E8  (EQPlayer ctor 0x00506802: low 12 bits = AA ability index, high 4 bits = rank, applied into ActorInfo+0x338+index; EQ_PC ctor 0x004ce53e / InitializeNewPCVariables 0x004d0c85 zero them)
    int            Unknown16D8[12];       // +0x16D8  (ours: InitializeNewPCVariables 0x004d0c85 zeroes them; still unknown because nothing reads them)
    short          AirSupply;           // +0x1708  Zeal AirSupply
    short          AlternateAdvancementUnspent; // +0x170A  (Zeal; ours: CanTrainAbility 0x004b812a compares the cost against it, msg_altexpup 0x004e44a0 sets it, drawAltAdvance prints it)
    int            Unknown170C;           // +0x170C  (ours: InitializeNewPCVariables 0x004d0c85 zeroes it; still unknown because only that clear touches it)
    char           pad1710[0x324];        // +0x1710  (unknown bytes: not accessed by any function here)
    int            Unknown1A34;           // +0x1A34  (ours: InitializeNewPCVariables 0x004d0c85 zeroes it; still unknown because only that clear touches it)
    int            Unknown1A38;           // +0x1A38  (ours: InitializeNewPCVariables 0x004d0c85 zeroes it; still unknown because only that clear touches it)
    int            Unknown1A3C;           // +0x1A3C  (ours: CastSpell 0x004c483b keeps a time stamp here, re-armed when 300 apart; msg_trade_final_ieq stores a time difference; still unknown because our code shows the re-arm but not what it times)
    char           pad1A40[0x66C];        // +0x1A40  (unknown bytes: InitializeNewPCVariables 0x004d0c85 clears them with Unknown20AC / Unknown20B0 in one byte loop; nothing else touches them)
    int            Unknown20AC;           // +0x20AC  (ours: InitializeNewPCVariables 0x004d0c85(0) returns early when it or Unknown20B0 is 0, and clears both with pad1A40; still unknown because nothing in our code sets them)
    int            Unknown20B0;           // +0x20B0  (ours: the same as Unknown20AC; still unknown because nothing in our code sets it)
    EQ_Item*       InventoryBankItem[8];        // +0x20B4  any item, despite the name Zeal gives it; the dtor deletes them by Type
    int            Unknown20D4;           // +0x20D4  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    int            Unknown20D8;           // +0x20D8  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    int            Unknown20DC;           // +0x20DC  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    char           pad20E0[0x8];          // +0x20E0  (unknown bytes: not accessed by any function here)
    int            Unknown20E8;           // +0x20E8  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 1; still unknown because nothing reads it)
    int            Unknown20EC;           // +0x20EC  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    int            Unknown20F0;           // +0x20F0  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    short          Unknown20F4;           // +0x20F4  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    short          Unknown20F6;           // +0x20F6  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    short          Unknown20F8;           // +0x20F8  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    short          Unknown20FA;           // +0x20FA  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
    char           pad20FC[0x4];          // +0x20FC  (unknown bytes: not accessed by any function here)
    int            Unknown2100;           // +0x2100  (ours: only the EQ_PC ctor 0x004ce53e touches it -- stores 0; still unknown because nothing reads it)
};   // 0x2104 bytes

// Byte offsets of EQ_PC fields for the sites that must keep the int arithmetic (see EQ_OFFSET in EQ_Character.h).
#define EQ_OFFSET_EQ_PC_BankItemState     0x0F28
#define EQ_OFFSET_EQ_PC_BankBagItemState  0x0F78
#define EQ_OFFSET_EQ_PC_BankItemId        0x129C
#define EQ_OFFSET_EQ_PC_BankBagItemId     0x12AC
#define EQ_OFFSET_EQ_PC_SpellGemCanUseOffset       0x1368
#define EQ_OFFSET_EQ_PC_InventoryBankItem 0x20B4

// The local player's character: CEverQuest::StartNetworkGame 0x0053cad1 and ProcessGameLoop 0x00543cb9 store new EQ_PC(0) here.
// An alias, so the link name stays g_0x007f94e8; the global is declared once at the end of this header.
#define g_pCharInfo g_0x007f94e8   // 0x007f94e8

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_PC* g_0x007f94e8;   // g_pCharInfo

#endif // EQ_PC_H
