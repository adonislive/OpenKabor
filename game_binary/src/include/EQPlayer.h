// EQPlayer.h -- shared class header.
// The spawn class: `new 0x160` + ctor 0x00506802 (MMOBUGS EQPlayer__EQPlayer); pointers LocalPlayer 0x007f94cc,
// ControlledPlayer 0x007f94e0, Target 0x007f94ec, the spawn list 0x007f9498, ModelPlayer 0x007f9508,
// EQ_Character +0xD74. No vtable. Members: the folder functions every typed call reaches with an EQPlayer in ecx,
// plus Mac-attested member-form definers whose callers' ecx is untyped (CEverQuest wave-2 rule). Names: the labels
// (most are the Mac's). Signatures: the definers'; stand-in pointers to other spawns as EQPlayer* (Mac signatures).
// Fields: declared below (Phase 10 cosmetic); the definers are moving off their private views one file at a time.
#ifndef EQPLAYER_H
#define EQPLAYER_H

struct chngForm;   // do_change_form's packet, message 0x4091 (Mac chngForm*; Packets.h)
class EQ_Character;   // CharInfo +0x88 (EQ_Character.h)
class EQPMInfo;       // ActorInfo +0x84 (EQPMInfo.h)
class EQ_Spell;       // NotOnSameDeity's spell (EQ_Spell.h)
struct Death_Struct;  // IDied's message 0x404A (Packets.h)
struct Action_Struct; // IWasHit's message 0x4046 (Packets.h)
struct T3D_tagACTORINSTANCE;   // is_player_actor 0x0050837b's actor instance (CDisplay.h)
#ifndef EQ_OFFSET
#define EQ_OFFSET(cls, field) EQ_OFFSET_##cls##_##field   // the same macro as EQ_Character.h
#endif
#define EQ_OFFSET_EQPMInfo_ModelInfo 0x0284   // EQPMInfo::ModelInfo, for a TU the EQPMInfo class changes (DoParticleEffect 0x0052bee2); checked in EQ_PC_data.cpp
#define EQ_OFFSET_EQPMInfo_ParticleClouds 0x0308   // EQPMInfo::ParticleClouds, for DoParticleEffect's byte-offset walk over it; checked in EQ_PC_data.cpp
#define EQ_OFFSET_EQPMInfo_RecastTimeout 0x00D8   // EQPMInfo::RecastTimeout, for byte-offset walkers over it (StopSpellCast, DoPassageOfTime); checked in EQ_PC_data.cpp

class EQPlayer {
public:
    EQPlayer(EQPlayer*, unsigned char, unsigned short, unsigned char, char*);// 0x00506802
    ~EQPlayer();                                                      // 0x0050723d
    void do_change_form(chngForm*);                                   // 0x005074fa
    void DisplayWeaponsAndArmor();                                    // 0x005079b0
    void FollowPlayerAI();                                            // 0x00507b08
    void TurnOffAutoFollow();                                         // 0x00507e0a
    int AimAtTarget(EQPlayer*, void*);                                // 0x00507f3f
    void FacePlayer(EQPlayer*);                                       // 0x00508120
    void CleanUpVehicle();                                            // 0x00508152
    EQPlayer* is_player_actor(T3D_tagACTORINSTANCE*);                 // 0x0050837b
    void GetActorTag(char*);                                          // 0x0050845d
    int NotOnSameDeity(EQPlayer*, EQ_Spell*);                         // 0x005097d2
    void SetAnimVariation();                                          // 0x005098d8
    void SetAfk(int);                                                 // 0x00509951
    bool AllowedToAttack(EQPlayer*, int);                             // 0x0050996a
    bool CanIHitTarget(EQPlayer*, float);                             // 0x00509e09
    unsigned int ModifyAttackSpeed(unsigned int, int);                // 0x0050a039
    int DoAttack(unsigned char, int, EQPlayer*);                            // 0x0050a0f8
    unsigned char HandleAmmo();                                       // 0x0050b0fe
    bool IWasHit(Action_Struct*);                                       // 0x0050b408
    void GetConscious();                                              // 0x0050b52b
    void KnockedOut();                                                // 0x0050b5a7
    void IDied(Death_Struct*);                                      // 0x0050b637
    void HandoverControlToZoneserver(unsigned char, unsigned long);                    // 0x0050b783
    void TouchingSwitch();                                            // 0x0050b7ac
    bool MyFeetAreOnGround();                                         // 0x0050ba07
    void IHaveFallen(float);                                          // 0x0050ba35
    unsigned char SkillUsed(unsigned char);                                    // 0x0050ba7e (unsigned: callers zero-extend the result, movzx)
    void bodyEnvironmentChange(unsigned char);                        // 0x0050baed
    void feetEnvironmentChange(unsigned char);                        // 0x0050bc30
    void headEnvironmentChange(unsigned char);                        // 0x0050bcac
    int LegalPlayerRace(int);                                         // 0x0050bd9d
    void ClearFollowers();                                              // 0x00507acd: clears every other spawn's ActorInfo->Following that points at this one (and turns off the local player's auto-follow); ~EQPlayer calls it
    void CleanUpMyEffects();                                                // 0x005081a8: deletes the effects this spawn owns; ~EQPlayer calls it
    void DeleteMyMissiles();                                                 // 0x0050bddc: takes this spawn off every missile -- its TargetId, the missile actor's Following -- and deletes the missiles it launched (ShooterId); ~EQPlayer calls it
    void ChangeStance(char);                                          // 0x0050be3c
    void ChangeHeight(float);                                         // 0x0050c160
    void PositionOnFloor();                                           // 0x0050c1a9
    bool IsRoleplaying();                                             // 0x0050c1fe
    char IsInvited();                                                 // 0x0050c209
    void SetInvited(bool);                                            // 0x0050c216
    void PlaySoundA(int);                                             // 0x0050c23e
    void SetSounds();                                                 // 0x0050c2c9
    void SetCurrentLoopSound(int);                                    // 0x0051f668
    bool IsFlyer();                                                   // 0x0051f6cb
    void InitSneakMod();                                              // 0x0051f72c
    void SetHeights();                                                // 0x0051f79b
    bool IsUntexturedHorse() const;                                   // 0x0051fc6d
    bool HasInvalidRiderTexture() const;                              // 0x0051fca6
    void ForceInvisible(bool);                                        // 0x0051fcc9
    int IsHorse();                                                    // 0x0051fce6
    void MakeRiderMountUp();                                          // 0x0051fcf5
    void MountEQPlayer(EQPlayer*);                                        // 0x0051fd83
    void Dismount();                                                  // 0x0051ff5f
    int GetArmorType(int);                                            // 0x00520020
    void SetArmorType(int, int);                                      // 0x0052003c
    void SetArmorTint(int, unsigned long);                            // 0x00520059
    void SetAccel(float, int);                                        // 0x00520074
    void SetToRandomRace();                                           // 0x005200da
    unsigned char GetBaseFaceNbr(int, unsigned char*);                         // 0x005203e6
    unsigned char HasAttachedBeard();                                 // 0x00520436
    unsigned char HasAttachedHair();                                  // 0x0052049a
    void SetDefaultFacialFeaturesByFace(int, int, unsigned char);     // 0x005204ee
    void GetAllowedHairColorIndexRange(int, int*, int*);              // 0x00520863
    int CanBeBald();                                                  // 0x00520929
    void SetNoGrav(short);                                            // 0x0052094c
    int IdUsed(unsigned short);                                       // 0x0052099d
    unsigned int GetUnusedID();                                       // 0x005209c7
    void SetAndReserveID(unsigned short);                             // 0x00520a3f
    void InitializeIDArray();                                         // 0x00520a70
    int Levitating();                                                 // 0x00520a85

    // Fields (Phase 10 cosmetic): names from Zeal's Entity (game_structures.h) unless marked; offsets and
    // types checked against the EQPlayer definers' former private views.
    unsigned char  StructType;                        // +0x000 (0x03, set by the ctor)
    char           Name[64];                          // +0x001 (ours: 0x40 bytes -- UnPackNetPlayer copies any name under 0x40 characters into it, ReportSuccessfulHit rejects names over 0x3f)
    unsigned char  Unknown041[3];                     // +0x041 (ours: not accessed through EQPlayer by any function here)
    unsigned int   ZoneId;                            // +0x044
    float          Y;                                 // +0x048 (Zeal: Vec3 Position; our definers: Y, X, Z)
    float          X;                                 // +0x04C
    float          Z;                                 // +0x050
    float          Heading;                           // +0x054
    float          ViewActorPitch;                    // +0x058 (ours: the model's pitch: CreatePlayerActor / UpdatePlayerActor place the actor with it; process_physics adds MovementSpeedPitch each tick; physicsinfo (EQMisc.h, Mac's names) calls it p. "View" is the model, not the camera: that is Pitch, +0x074)
    float          MovementSpeed;                     // +0x05C
    float          MovementSpeedY;                    // +0x060
    float          MovementSpeedX;                    // +0x064
    float          MovementSpeedZ;                    // +0x068
    float          MovementSpeedHeading;              // +0x06C
    float          MovementSpeedPitch;                // +0x070 (ours: process_physics adds it to ViewActorPitch each tick, then clamps that to +-128; the ctor copies it from the template player; cleared with the movement speeds -- KnockedOut, IDied, UnPackNetPlayer, MoveLocalPlayerToSafeCoords, msg_resurrect_complete, msg_translocate, HandleWorldMessage; pack_physics stops at +0x06C, so it is not sent)
    float          Pitch;                             // +0x074 (ours: the camera's pitch: DoCamAi copies it into CameraPitch, GetOnActor sets it to -75; physicsinfo (EQMisc.h, Mac's names) calls it view_pitch)
    EQPlayer*      Prev;                              // +0x078
    EQPlayer*      Next;                              // +0x07C
    void*          Unknown080;                        // +0x080 (ours: not accessed through EQPlayer by any function here)
    EQPMInfo*      ActorInfo;                         // +0x084 (the EQPMInfo the ctor news with the actor tag; Zeal ActorInfo)
    EQ_Character*  CharInfo;                          // +0x088
    float          CameraHeightOffset;                // +0x08C
    float          ModelHeightOffset;                 // +0x090
    unsigned short SpawnId;                           // +0x094
    unsigned short PetOwnerSpawnId;                   // +0x096
    int            HpMax;                             // +0x098
    int            HpCurrent;                         // +0x09C
    short          GuildId;                           // +0x0A0 (-1 = unguilded)
    unsigned short Unknown0A2;                        // +0x0A2 (ours: not accessed through EQPlayer by any function here)
    unsigned int   Unknown0A4;                        // +0x0A4 (ours: only the ctor touches it -- stores a dword 0; Zeal: part of Unknown00A2[6])
    unsigned char  Type;                              // +0x0A8
    unsigned char  Class;                             // +0x0A9
    unsigned short Race;                              // +0x0AA
    unsigned char  Gender;                            // +0x0AC
    unsigned char  Level;                             // +0x0AD
    unsigned char  VisibilityState;                   // +0x0AE
    unsigned char  IsSneaking;                        // +0x0AF
    unsigned char  IsPlayerKill;                      // +0x0B0
    unsigned char  StandingState;                     // +0x0B1
    unsigned char  LightType;                         // +0x0B2
    unsigned char  Face;                              // +0x0B3
    unsigned short EquipmentMaterialType[9];          // +0x0B4 (Zeal: [7] + Primary + Secondary; Get/SetArmorType index all 9)
    unsigned short Unknown0C6;                        // +0x0C6 (ours: not accessed through EQPlayer by any function here)
    unsigned int   EquipmentMaterialColor[9];         // +0x0C8
    unsigned char  Texture;                           // +0x0EC
    unsigned char  Unknown0ED[3];                     // +0x0ED (ours: not accessed through EQPlayer by any function here)
    float          Height;                            // +0x0F0
    float          Unknown0F4;                        // +0x0F4 (ours: only the ctor touches it -- default 3.0f, copied from the template player; never read)
    float          FitHeight;                         // +0x0F8 (ours: CanIFitHere's height for the spawn under a ceiling when > 0, in place of ModelHeightOffset * 2; SetHeights clears it and sets ModelHeightOffset * 0.75 for races 0x24 / 0x5b; the ctor zeroes or copies it; Zeal Unknown)
    char           HeadTexture;                       // +0x0FC (ours: the head texture -- UnPackNetPlayer takes it from spawn-packet byte 0x66, the ctor defaults it to -1; SwapNPCMaterials passes it to SwapHead as the head armorType (SwapHead stores that in slot 0 via SetArmorType), SwapFace puts it in the head material name; signed byte; Zeal: FLOAT Unknown)
    unsigned char  Unknown0FD[3];                     // +0x0FD (ours: not accessed through EQPlayer by any function here)
    float          WalkSpeed;                         // +0x100 (ours: ProcessControls' speed with the run flag 0x0079856d clear -- CActionsWnd's WalkButton clears it, RunButton sets it -- and for backing up, sneaking (times SneakModifier) and ducking (times 0.5); the ctor defaults 0.46 or 0.7; spawn packet +0x20)
    float          RunSpeed;                          // +0x104 (ours: ProcessControls' forward speed while the run flag is set (flag * RunSpeed); PlayAnimationTrack compares MovementSpeed with it; the ctor defaults 0.7 or 1.4; spawn packet +0x24)
    unsigned char  IsLinkDead;                        // +0x108  spawn appearance 18 sets it, /who and SetNameSpriteState test it; UnPackNetPlayer fills it from EQNetPlayer::linkdead
    unsigned char  IsGameMaster;                      // +0x109
    unsigned short LevitationState;                   // +0x10A
    int            BodyType;                          // +0x10C (ours: the body type -- FindClosest compares it with its bodyTypeFilter1..3 arguments; CastSpell checks the target's against what the spell's target type needs (0x19, 9, 0x1e, 0xa, 0x15, 0x16); SwapHead / SwapFace / SetPlayerConstantAmbient choose appearance by it; >= 0x41 is untargetable (CreatePlayerActor, MovePlayer, IsInvisible; signed compares); spawn packet +0x4e)
    unsigned int   Unknown110;                        // +0x110 (ours: only the ctor touches it -- stores 0)
    int            AnonymousState;                    // +0x114 (signed: IsRoleplaying, do_anonymous, do_roleplay compare > 1; Zeal: DWORD)
    unsigned short Unknown118;                        // +0x118 (ours: only the ctor touches it -- stores a word 0; Zeal: DWORD)
    unsigned short Unknown11A;                        // +0x11A (ours: not accessed through EQPlayer by any function here)
    int            IsAwayFromKeyboard;                // +0x11C (SetAfk 0x00509951 stores it)
    int            Unknown120;                        // +0x120 (ours: set from spawn-packet byte 0x61 (signed) and SpawnAppearance type 27; TotalSpellAffects: for an NPC, 0 -> attack-speed cap 0xfa, nonzero -> cap from level plus the pet owner's level; CPetInfoWnd::Update: for race 0x7F with it set, drops its pet flags and uses ability 0xC3; an int -- UnPackNetPlayer stores a signed packet byte widened to int, the ctor zeroes it as int; Zeal: BYTE[4]; still unknown because these uses -- an NPC switch for the attack-speed cap and a race-0x7F pet case -- show no one meaning to name it after)
    unsigned int   AlternateAdvancementRank;          // +0x124  the AA title rank, 0 to 3 (the ctor stores AltAdvManager::GetAbilityTitle, GetTitleDesc takes it); EQNetPlayer::title_nbr (Mac) is the same value
    unsigned char  Unknown128[4];                     // +0x128 (ours: not accessed through EQPlayer by any function here)
    char           LastName[32];                      // +0x12C (ours: 32 bytes -- msg_last_name 0x004e4651 copies the same name into it and into CharInfo->LastName, whose second string starts 32 bytes in)
    unsigned short GuildStatus;                       // +0x14C
    unsigned short Deity;                             // +0x14E
    unsigned char  AnimVariation;                     // +0x150 (ours: SetAnimVariation 0x005098d8 stores it; Zeal Unknown)
    unsigned char  HairColor;                         // +0x151
    unsigned char  BeardColor;                        // +0x152
    unsigned char  EyeColor1;                         // +0x153 (ours: SetDefaultFacialFeaturesByFace 0x005204ee; Zeal Unknown)
    unsigned char  EyeColor2;                         // +0x154 (ours: as +0x153)
    unsigned char  HairStyle;                         // +0x155
    unsigned char  BeardStyle;                        // +0x156
    unsigned char  Unknown157[5];                     // +0x157 (ours: not accessed through EQPlayer by any function here)
    unsigned char  Unknown15C;                        // +0x15C (ours: a byte flag from spawn-packet byte 0x7e (== 1); when 0, an NPC with a PetOwnerSpawnId is linked as its owner's pet (the ctor writes the owner actor's +0x1c2 and updates the pet window), and pet commands / pet-target lookups accept only 0; a byte flag -- the ctor zeroes, copies and tests it as a byte; Zeal: DWORD; still unknown because our code shows what 0 allows -- pet linking, pet commands -- but not what a set flag means)
    unsigned char  Unknown15D[3];                     // +0x15D (ours: not accessed through EQPlayer by any function here)
};                                                                 // 0x160 bytes

// The player globals. Aliases, so the link names stay g_0x...; the globals are declared once at the end of this header.
// Names are the ones our own source gives them (declaration comments, "was g_p..." notes).
#define g_pSelf                 g_0x007f94cc   // 0x007f94cc  the local player's spawn (our code: Self)
#define g_pControlledPlayer     g_0x007f94e0   // 0x007f94e0  the spawn the player controls; stored from g_pSelf 13 times (our code: Controlled)
#define g_pTarget               g_0x007f94ec   // 0x007f94ec  the current target (our code: Target, "was g_pTarget")
#define g_pTradeTarget          g_0x007f94c8   // 0x007f94c8  the trade partner (our code: TradeTarget)
#define g_pMerchant             g_0x007f94f8   // 0x007f94f8  the open merchant; CMerchantWnd::Activate stores it (our code: Merchant)
#define g_pBanker               g_0x007f94fc   // 0x007f94fc  the banker; EQ_3DView::MouseUp stores the right-clicked class-0x10 spawn (our code: Banker)
#define g_pGMSpawn              g_0x007f9504   // 0x007f9504  the guild master being trained with (our code: GMSpawn)
#define g_pTrackingHiddenTarget g_0x007989f0   // 0x007989f0  the tracked spawn; CTrackingWnd stores it (our code: g_trackingHiddenTarget)
#define g_pEntityList           g_0x007f9498   // 0x007f9498  the head of the spawn list; walked through ->Next (our code: EntityList)
#define g_pCorpse               g_0x007f9500   // 0x007f9500  the corpse being looted; CEverQuest::LootCorpse stores it (our code: Corpse)
#define g_pModelPlayer          g_0x007f9508   // 0x007f9508  CEverQuest::StartNetworkGame 0x0053cad1 stores new EQPlayer here and in g_pSelf, and destroys it through here (our code: ModelPlayer_ptr_)
#define g_GroupMembers          g_0x007913f8   // 0x007913f8  EQPlayer*[5], the group member spawns; msg_wldgroup 0x004dc47c fills it from GetPlayerFromName 0x005081db (our code: GroupListStart, GroupMember array)
#define g_EntityArray           g_0x0078c47c   // 0x0078c47c  EQPlayer*[5000], every spawn by spawn id (our code: EQP_IDArray, "was g_entityArray")
#define g_pPreviousTarget       g_0x0063db24   // 0x0063db24  the target DoPassageOfTime last reacted to (our code: PreviousTarget)

#define g_NextUniqueSpawnId     g_0x0060fcfc   // 0x0060fcfc  unsigned short: EQPlayer::GetUnusedID 0x005209c7 returns it and steps it (1 to 4999)

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQPlayer* g_0x0078c47c[];   // g_EntityArray
extern "C" EQPlayer* g_0x007913f8[];   // g_GroupMembers
extern "C" EQPlayer* g_0x007989f0;   // g_pTrackingHiddenTarget
extern "C" EQPlayer* g_0x007f9498;   // g_pEntityList
extern "C" EQPlayer* g_0x007f94c8;   // g_pTradeTarget
extern "C" EQPlayer* g_0x007f94cc;   // g_pSelf
extern "C" EQPlayer* g_0x007f94e0;   // g_pControlledPlayer
extern "C" EQPlayer* g_0x007f94ec;   // g_pTarget
extern "C" EQPlayer* g_0x007f94f8;   // g_pMerchant
extern "C" EQPlayer* g_0x007f94fc;   // g_pBanker
extern "C" EQPlayer* g_0x007f9500;   // g_pCorpse
extern "C" EQPlayer* g_0x007f9504;   // g_pGMSpawn
extern "C" EQPlayer* g_0x007f9508;   // g_pModelPlayer
extern "C" EQPlayer* g_0x0063db24;   // g_pPreviousTarget

#endif // EQPLAYER_H
