// COMPILE_FLAGS: /O1 /EHa
// 0x00520aaf EQPMInfo_EQPMInfo

extern "C" void* __cdecl memset(void*, int, unsigned int);

#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype)
extern "C" long __cdecl time(long*);  // 0x005c664d _time (the library_names.h prototype)
#include "EqSoundManager.h"
extern "C" float g_0x0079857c; // MovementFrictionSlidingB (the other users declare it float too)
extern "C" float g_0x00798578; // MovementFrictionSlidingA

void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);

#include "EqMobileEmitter.h"
#include "EQPMInfo.h"

// 0x00520aaf
EQPMInfo::EQPMInfo(char* actorDef)
{
    int zero = 0;
    memset(this, 0, 0x48c);  // 0x005c6810
    FloorZ = 0.0f;
    ZCeiling = 0.0f;

    EqMobileEmitter* em = new EqMobileEmitter(g_pEqSoundManager);   // 0x004d66b0

    MobileEmitter = em;
    UnderFloorZ = -1e27f;
    BecomeNpcLevel = zero;

    unsigned int t = ((unsigned int)EqGetTime());
    Unknown064 = t;
    Last6000msTick = t;
    LastTick = t;
    PhysicsTimer = t;
    RegenTimer = t;
    LastUpdateStatsTime = t;
    strcpy(ActorDef, actorDef);  // 0x005c63c0

    HeadEnvironment = zero;
    BodyEnvironment = zero;
    FeetEnvironment = zero;
    HeadRegion = zero;
    BodyRegion = zero;
    FeetRegion = zero;
    LastAttack = zero;
    Unknown314 = 1.0f;
    Unknown434 = zero;
    Unknown318 = zero;
    IsBerserk = zero;
    Unknown430 = zero;
    LastRealTime = time(0);  // 0x005c664d

    for (int i1 = 0; i1 < 0xe3; i1++)
        AltAdvAbilities[i1] = 0;

    Unknown330 = zero;
    Unknown334 = -1;

    DeathTimer = zero;
    PrimaryAttackTimer = zero;

    LevitationMovementCounter = -1;

    Unknown44C = zero;

    DrunkMovementCounter = -1;

    DrunkMovementModifier = 0.35f;
    DrunkMovementSize = 0x20;
    LevitationMovementModifier = 0.1f;
    LevitationSize = 0x10;

    InPvpRegion = zero;
    Unknown18A = zero;
    ParticleClouds[0] = zero;
    ParticleClouds[1] = zero;
    ParticleClouds[2] = zero;
    AttachedEntity = (EQPlayer*)(zero);
    Mount = (EQPlayer*)(zero);
    Rider = (EQPlayer*)(zero);
    Sounds[0] = zero;
    Sounds[1] = zero;
    Sounds[2] = zero;
    Sounds[3] = zero;
    Sounds[4] = zero;
    Sounds[5] = zero;
    Sounds[6] = zero;
    Sounds[7] = zero;
    Sounds[8] = zero;
    Sounds[9] = zero;
    Sounds[10] = zero;
    Sounds[11] = zero;
    Sounds[15] = zero;
    Sounds[16] = zero;
    Sounds[17] = zero;
    Sounds[12] = zero;
    Sounds[13] = zero;
    Sounds[14] = zero;
    AlternateFootstep = zero;
    CurrentLoopSound = zero;
    Unknown258 = zero;
    LastFootstepTime = zero;

    unsigned int t2 = ((unsigned int)EqGetTime());

    ScaleFactor = 1.0f;
    LastRenderTime = t2;
    Unknown1AC = 200.0f;
    MovementSpeedModifier = 0.0f;
    LastAttackerName[0] = zero;
    IdleAnimation = 0x20;
    Unknown0C0 = 0.0f;
    Unknown270 = zero;
    SneakModifier = 0.5f;
    IsCorpseHidden = zero;
    IsInvited = zero;
    DelayedSpellEffectTime = zero;
    DelayedSpellEffectDuration = zero;

    DelayedSpellEffectSpellId = -1;

    PrimaryItemType = zero;
    SecondaryItemType = zero;
    PrimaryItemNumber = zero;
    SecondaryItemNumber = zero;

    PetID = -1;

    CurrentSwitch = (EQSwitch*)(zero);
    LastCollisionType = zero;

    JumpHeightModifier = 1.6f;
    SwimJumpHeightModifier = 3.2f;

    StunEndTime = zero;

    MovementFriction2 = g_0x0079857c;
    MovementFriction1 = g_0x00798578;

    SecondaryAttackTimer = zero;
    LastAimTime = zero;

    for (int i2 = 0; i2 < 0x88; i2++)
        ((char*)RecastTimeout)[i2] = 0;   // 0x88 bytes, RecastTimeout[10] + Unknown100, in one byte loop on purpose (measured): two named loops change the code

    FizzleTimeout = zero;
    CastingSpellCastTime = zero;
    CastingItemSlot = -1;
    LastAbilityTime = zero;
    AbilityDelay = zero;
    CastingTimeout = zero;

    CastingSpellId = (short)-1;
    CastingSpellGemNumber = zero;
    BardSongModifier = 0xa;

    LastSwitchTime = zero;
    FishingTimer = zero;
    IntimidationTimer = zero;
    Unknown174 = zero;
    FishingEvent = zero;
    IntimidationStage = zero;
    IsBlind = zero;
    Unknown18E = zero;
    SwimStartTime = zero;
    MissileAnimationEndTime = zero;

    NextSwimJumpTime = zero;
    StanceChangeTime = zero;

    Animation = 0xfe;
    AnimationFlags = zero;
    Prototype = (void*)(zero);
    ModelInfo = (void*)(zero);
    DagHeadPoint = (void*)(zero);
    DagHead = (void*)(zero);
    Unknown290 = (void*)(zero);
    DagRightPoint = (void*)(zero);
    DagLeftPoint = (void*)(zero);
    DagBlood = (void*)(zero);
    DagShieldPoint = (void*)(zero);
    DagTunicPoint = (void*)(zero);
    DagHairPoint = (void*)(zero);
    DagBeardPoint = (void*)(zero);
    DagChestPoint = (void*)(zero);
    DagGauntletLeftPoint = (void*)(zero);
    DagGauntletRightPoint = (void*)(zero);
    DagShoulderLeftPoint = (void*)(zero);
    DagShoulderRightPoint = (void*)(zero);
    DagLegLeftPoint = (void*)(zero);
    DagLegRightPoint = (void*)(zero);
    DagPelvisPoint = (void*)(zero);
    DagChest1 = (void*)(zero);
    DagChest2 = (void*)(zero);
    DefaultEyeMaterial[0] = -1;
    DefaultEyeMaterial[1] = -1;
    MissileFinished = zero;
    MissileShooter = (EQPlayer*)zero;
    Following = (EQPlayer*)(zero);

    ActorInstance = (void*)(zero);
    LightInfo = (void*)(zero);

    Unknown300 = zero;

    Unknown2FC = 0.0f;

    IsAffectedByGravity = 1;

    IsLookingForGroup = zero;
    IsTrader = zero;
    TraderBusy = zero;
    Unknown444 = zero;
    Unknown448 = zero;
}
