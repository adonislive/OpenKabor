extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "CDisplay.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // BindWound_Struct 0x4093, stealMsg 0x40AD / 0x4125, spawnAppearance 0x40F5, Animation_Struct 0x40A1, ClientTarget_Struct 0x413B: all out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "SkillManager.h"   // SkillManager, SkillDict
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
extern "C" unsigned char g_0x007cd844[];   // container of the data around 0x007cd844
extern "C" unsigned char g_0x007cd814[];   // container of the data around 0x007cd814
extern "C" unsigned char g_0x007985ec[];   // container of the data around 0x007985ec
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x006ec740; // pk_server
extern int g_0x00798768; // lastHidingPosX
extern int g_0x0079876c; // lastHidingPosY
extern int g_0x00798770; // lastHidingPosZ
extern int g_0x007cd650[]; // skill timer array (int)
extern int g_0x007cd710; // forage/fish start time
extern int g_0x007cd75c; // forage/fish start time 2
extern char g_0x007cd810; // forage/fish flag
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
// SkillDict[0x19] and SkillDict[0x20] (the branches below) were the separate names g_0x007f7b50 and g_0x007f7b6c
// 0x004bdf2f EQ_Character_UseSkill - monster translation attempt

#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "CCompassWnd.h"
extern "C" {
    // each "extern" line below that names a data file is defined there
    // object pointers (deref to get instance)
#pragma bss_seg(".datz$0063d69c")
class CCompassWnd; extern "C" { CCompassWnd* g_0x0063d69c; }   // 0x0063d69c zero-fill: placed by its section name
#pragma bss_seg()
    // entity pointers
    // scalars / arrays
#pragma bss_seg(".datz$00798780")
extern "C" { char g_0x00798780; }   // 0x00798780 zero-fill: placed by its section name
#pragma bss_seg()
    extern unsigned char g_0x008092d8; // is_new_ui (CEverQuest_data.cpp)
    extern int g_0x007d0258; // g_characterStatusEffect (CEverQuest_data.cpp)
    extern int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (take address) (CEverQuest_data.cpp)
    extern char  g_0x0062ffe0; // EmptyString (EQ_Main_data.cpp)
 extern unsigned char g_0x007cd7e0[];// skill ready byte array
    extern char  g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])

    // free / cdecl helpers
    void  send_message(void*, int, char*, int, int);          // 0x0054e51a; send_message

    void  token_string_to_client_PARAM(int, int, int, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);   // 0x004ef33d
    int   GetTextureSlot(short);                                    // 0x004f0c1f; GetTextureSlot

    // group/track globals
#pragma bss_seg(".datz$0079892c")
extern "C" { char g_0x0079892c; }   // 0x0079892c zero-fill: placed by its section name
#pragma bss_seg()
    EQPlayer* g_GroupMembers[]; // 0x007913f8; GroupListStart member-ptr array (stride 4)
}
float __cdecl get_melee_range(EQPlayer* attacker, EQPlayer* target);   // definer's C++ declaration; 0x004f3898


#include "StringTable.h"
#include "EQ_Main.h"

#include "CEverQuest.h"

#include "EQ_Character.h"

#define ST   g_pStringTable   // 0x007f9490
#define CEQ  g_pEverQuest
#define DSPMSG(id, color) CEQ->dsp_chat(ST->getString((id), 0), (color), 1) // 0x00550efe ; 0x00537f99
#define DSPBUF(buf, color) CEQ->dsp_chat((buf), (color), 1) // 0x00537f99
#define TOKMSG(id) token_string_to_client(this, (int)((id)), (int)(0x10e), (short)(0))
#define SENDMSG(opcode, data, size) send_message(&g_world, (opcode), (char*)(data), (size), 1)   // 0x0054e51a
#include "AltAdvManager.h"
#include "EQPMInfo.h"
// 0x004bdf2f

#include "CTrackingWnd.h"
void EQ_Character::UseSkill(char skillId, EQPlayer* p2)
{
    EQ_Character* TH = this;
    int characterStatus;
    int v;
    char* effectString;
    int functionResult;
    int* itemDataPtr;
    short skillValue;
    void* currentEntity;
    float distance;
    int timeLo;
    double skillFactor;
    stealMsg mb_;   // messages 0x40AD / 0x4125 out
    char chatBuffer[256];
    char directionBuffer[32];
    disarmMsg disarm;   // message 0x40AA out
    feignMsg feign;   // message 0x40AC out (Server's FeignDeath; skill 0x19)
    BindWound_Struct targetParam;   // message 0x4093: Bind Wound on the target
    struct { short pad_; ClientTarget_Struct tauntMsg; spawnAppearance sneakMsg; } tm_;   // tauntMsg 0x413B out, sneakMsg 0x40F5 out
    EQPlayer* targetOrDistance;

    if (TH->SpawnInfo == 0) return;
    if (Cur_HP(0) < 1) return;
    if ((unsigned char)skillId < 100) {
        if (TH->Skills[(unsigned char)skillId] >= (short)0xfe) return;
    }

    if ((char)(TH)->SpawnInfo->StandingState == 'f') { DSPMSG(0x3050, 0xd); return; }

    characterStatus = (int)(TH)->SpawnInfo->ActorInfo;
    if (characterStatus != 0 &&
        ((int)((EQPMInfo*)characterStatus)->Mount != 0 ||
         GetPCSpellAffect(0x71, 0) != 0)) {
        switch ((unsigned char)skillId) {
        case SKILL_BASH:
        case SKILL_DISARM:
        case SKILL_KICK:
        case SKILL_MEND:
        case SKILL_SENSE_HEADING:
        case SKILL_TRACKING:
        case SKILL_FISHING:
        case SKILL_INTIMIDATION:
        case SKILL_TAUNT:
        case 0x69:
        case 0x6b:
            break;
        default:
            DSPMSG(0x3069, 0xd);
            return;
        }
    }

    targetOrDistance = g_pTarget;
    if (skillId == 'k' || skillId == 'i') {
        switch ((unsigned char)skillId) {
        case 'k':
            if (TH->Innates[7] == (short)0xff) return;
            if (g_WaitingForServerAck != 0) return;
            if (g_WaitingForNPC != 0) return;
            if (g_pDisplay->GameTimeMs < TH->SpawnInfo->ActorInfo->RecastTimeout[9]) { DSPMSG(0x2efd, 0x10e); goto LAB_done; }
            CastSpell('\t', 0x57, (void**)(0), -1);
            return;
        case 'i':
            if (TH->Innates[5] == (short)0xff) return;
            if (g_WaitingForServerAck != 0) return;
            if (g_WaitingForNPC != 0) return;
            if (g_pDisplay->GameTimeMs < TH->SpawnInfo->ActorInfo->RecastTimeout[9]) { DSPMSG(0x2efd, 0x10e); goto LAB_done; }
            CastSpell('\t', 0x58, (void**)(0), -1);
            return;
        default:
            return;
        }
    }

    if (skillId != 'o') {
        int skillIdx = (unsigned char)skillId;
        int skillOff = skillIdx * 4;
        if (SkillDict[skillIdx]->AltTimer == 2) goto LAB_attack;
        {
            int savedSkillTimer = *(int*)((char*)g_0x007cd650 + skillOff);
            skillFactor = 0.0;
            if ((skillId != '*' || (char)(TH)->SpawnInfo->IsSneaking == '\0') &&
                (skillId != '\x1d' || g_0x00798780 == '\0')) {
                if (g_DoAbilityAvailable[skillIdx] == '\0') return;   // 0x007cd7e0
                if ((skillId == '>' || skillId == '\x11') &&
                    (characterStatus = GetAbility(0x79)) != 0) {
                    v = SkillDict[skillIdx]->ReuseTimer;
                    characterStatus = GetAbility(0x79);
                    if (characterStatus == 1) v = v * 0x5a / 100;
                    else if (characterStatus == 2) v = v * 0x46 / 100;
                    else if (characterStatus == 3) v = v * 0x32 / 100;
                    *(int*)((char*)g_0x007cd650 + skillOff) = (g_pDisplay->GameTimeMs - SkillDict[skillIdx]->ReuseTimer) + v;
                } else if (skillId == '\x1d') {
                    characterStatus = g_pAltAdvManager->CalculateHideTimeReduce(this); // 0x004b75d8
                    g_0x007cd650[0x1d] = g_pDisplay->GameTimeMs + characterStatus;
                } else if (skillId == '\x19') {
                    characterStatus = GetAbility(100);
                    if (characterStatus == 0) goto LAB_deftimer;
                    {
                        v = SkillDict[0x19]->ReuseTimer;
                        characterStatus = GetAbility(100);
                        if (characterStatus == 1) v = v * 0x5a / 100;
                        else if (characterStatus == 2) v = v * 0x46 / 100;
                        else if (characterStatus == 3) v = v * 0x32 / 100;
                        g_0x007cd650[0x19] = (g_pDisplay->GameTimeMs - SkillDict[0x19]->ReuseTimer) + v;
                    }
                } else {
                    if (skillId == ' ') {
                        g_0x007cd650[0x20] = g_pDisplay->GameTimeMs + SkillDict[0x20]->ReuseTimer;
                    } else if (skillId == 'C' || skillId == '0') {
                        int fishNow = g_pDisplay->GameTimeMs;
                        g_0x007cd810 = 0;
                        g_0x007cd710 = fishNow;
                        g_0x007cd75c = fishNow;
                        (*(char*)((unsigned char*)&g_0x007cd814 + 0xf)) = 0;   // was g_0x007cd823, left by address on purpose: only written (with the fishing timers), never read in our code, so it has no name
                    } else {
LAB_deftimer:
                        *(int*)((char*)g_0x007cd650 + skillOff) = g_pDisplay->GameTimeMs;
                    }
                }
                g_DoAbilityAvailable[skillIdx] = '\0';   // 0x007cd7e0
            }
                    switch ((unsigned char)skillId) {
                    case SKILL_FEIGN_DEATH: {
                        TH->SpawnInfo->ChangeStance('s'); // 0x0050be3c
                        feign.id = (short)(TH)->SpawnInfo->SpawnId;
                        feign.fake = g_LastDamageSource;   // 0x007985ee
                        feign.status = 0;
                        SENDMSG(OP_FeignDeath, &feign, sizeof(feign));
                        return;
                    }
                    case SKILL_DISARM_TRAPS: {
                        SENDMSG(OP_DisarmTraps, 0, 0);
                        goto LAB_done;
                    }
                    case SKILL_DISARM: {
                    if (g_pTarget == 0) { DSPMSG(0x3080, 0x10e); return; }
                    if (g_pTarget == (void*)(TH->SpawnInfo)) { DSPMSG(0x3081, 0x10e); return; }
                    distance = g_pDisplay->PlayerDistance(TH->SpawnInfo, g_pTarget, 0.0f); // 0x004b1f80
                    if (distance > 15.0f) { DSPMSG(0x3082, 0x10e); return; }
                    if (g_pTarget->Type > 1) { DSPMSG(0x3083, 0x10e); return; }
                    characterStatus = TH->SpawnInfo->CanIHitTarget(g_pTarget, 0.0f); // 0x00509e09
                    if ((char)characterStatus == '\0') return;
                    if (TH->SpawnInfo->VisibilityState != 0) {
                        TH->SpawnInfo->VisibilityState = 0;
                        tm_.sneakMsg.spawn_id = (short)(TH)->SpawnInfo->SpawnId;
                        tm_.sneakMsg.type = 3;
                        tm_.sneakMsg.value = (unsigned char)(char)(TH)->SpawnInfo->VisibilityState;
                        short outIdx;
                        effectString = (char*)g_pCharInfo->GetPCSpellAffect('\f', &outIdx);
                        g_pCharInfo->RemovePCAffect((int)(effectString));
                        if (outIdx != -1) g_pCharInfo->NotifyPCAffectChange(outIdx, 1);
                        effectString = (char*)g_pCharInfo->GetPCSpellAffect('\x1c', &outIdx);
                        g_pCharInfo->RemovePCAffect((int)(effectString));
                        if (outIdx != -1) g_pCharInfo->NotifyPCAffectChange(outIdx, 1);
                        effectString = (char*)g_pCharInfo->GetPCSpellAffect('\x1d', &outIdx);
                        g_pCharInfo->RemovePCAffect((int)(effectString));
                        if (outIdx != -1) g_pCharInfo->NotifyPCAffectChange(outIdx, 1);
                        effectString = (char*)g_pCharInfo->GetPCSpellAffect('^', &outIdx);
                        g_pCharInfo->RemovePCAffect((int)(effectString));
                        if (outIdx != -1) g_pCharInfo->NotifyPCAffectChange(outIdx, 1);
                        send_message(&g_world, OP_SpawnAppearance, (char*)&tm_.sneakMsg, sizeof(tm_.sneakMsg), 1);   // 0x0054e51a
                        g_pDisplay->UpdatePlayerVisibility(g_pSelf); // 0x004af894
                    }
                    disarm.source = (short)(TH)->SpawnInfo->SpawnId;
                    disarm.target = (short)g_pTarget->SpawnId;
                    disarm.status = (char)0xff;
                    disarm.skill = TH->Skills[SKILL_DISARM];
                    SENDMSG(OP_Disarm, &disarm, sizeof(disarm));
                    return;
                    }
                    case SKILL_BIND_WOUND: {
                        if (g_SkillInUse == SKILL_BIND_WOUND) return;   // 0x007989e2
                        if (targetOrDistance == 0) { TOKMSG(0x90); goto LAB_done; }
                        if ((char)(targetOrDistance)->Type != 0) { TOKMSG(0x90); return; }
                        if (g_0x006ec740 == 4 &&
                            TH->SpawnInfo->NotOnSameDeity(targetOrDistance, 0) != 0) { // 0x005097d2
                            TOKMSG(0x91); return;
                        }
                        functionResult = ((int)FindItemByClass(0x12, 0, 0));   // 0x004c342a
                        if ((char)functionResult == '\0') { TOKMSG(0x92); return; }
                        if ((char)(targetOrDistance)->Type != 0) return;
                        distance = g_pDisplay->PlayerDistance(TH->SpawnInfo, targetOrDistance, 0.0f); // 0x004b1f80
                        if (distance < 15.0f) {
                        g_WaitingForNPC = g_WaitingForNPC + 1;
                        g_WaitingForServerAck = g_WaitingForServerAck + 1;
                        targetParam.to = (short)(targetOrDistance)->SpawnId;
                        targetParam.type = 0;
                        send_message(&g_world, OP_Bind_Wound, (char*)&targetParam, sizeof(targetParam), 1);   // 0x0054e51a
                        TH->SpawnInfo->ChangeStance('i'); // 0x0050be3c
                        if (targetOrDistance == g_pSelf) {
                            effectString = ST->getString(STR_YOU_BEGIN_TO_BANDAGE_YOURSELF, 0); // 0x00550efe
                            strcpy(chatBuffer, effectString);  // 0x005c63c0
                        } else {
                            build_token_string_PARAM((char*)(chatBuffer), (int)(STR_YOU_BEGIN_TO_BANDAGE), targetOrDistance->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                        }
                        DSPBUF(chatBuffer, 0x10e);
                        return;
                        }
                        token_string_to_client_PARAM((int)this, STR_YOU_MUST_BE_CLOSER_TO_BANDAGE, 0x10e, targetOrDistance->Name, 0, 0, 0, 0, 0, 0, 0, 0, 0);   // 0x004ef33d
                        return;
                    }
                    case SKILL_FORAGE: {
                        if (TH->StandingState != 'd') {
                            TOKMSG(0x95);
                            *(int*)((char*)g_0x007cd650 + skillOff) = savedSkillTimer;
                            *((char*)g_0x007cd650 + 0x1ab) = 1;   // g_DoAbilityAvailable[0x1b] (0x007CD7FB), from the timer array's base on purpose: as g_DoAbilityAvailable[0x1b] the code changes (measured)
                            goto LAB_done;
                        }
                        if (g_EverQuestinfo.AutoAttack != '\0') {   // 0x007f6ffe
                            TOKMSG(0x94);
                            *(int*)((char*)g_0x007cd650 + skillOff) = savedSkillTimer;
                            *((char*)g_0x007cd650 + 0x1ab) = 1;   // g_DoAbilityAvailable[0x1b] (0x007CD7FB), from the timer array's base on purpose: as g_DoAbilityAvailable[0x1b] the code changes (measured)
                            return;
                        }
                        SENDMSG(OP_Forage, 0, 0);
                        return;
                    }
                    case SKILL_SENSE_HEADING: {
                        timeLo = (int)(TH)->SpawnInfo->Heading;
                        characterStatus = RandNbr();
                        skillValue = (short)(characterStatus % 100) + 1;
                        if (skillValue <= 7) skillValue = 0;
                        characterStatus = Skill(SKILL_SENSE_HEADING);
                        if (skillValue > characterStatus || skillValue > 0x5f) { DSPMSG(0x308a, 0x10e); return; }
                        if (g_bNewUI != '\0' && g_pCompassWnd != 0) {   // 0x0063d69c
                            g_pCompassWnd->SenseHeading(); // 0x004158a8; g_pCompassWnd 0x0063d69c
                        }
                        strcpy(directionBuffer, &g_0x0062ffe0);  // 0x005c63c0
                        skillValue = (short)timeLo;
                        if (skillValue >= 0x1e0) {
                            effectString = ST->getString(STR_NORTH, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        } else if (skillValue > 0x1a0) {
                            effectString = ST->getString(STR_NORTHEAST, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        } else if (skillValue > 0x160) {
                            effectString = ST->getString(STR_EAST, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        } else if (skillValue > 0x120) {
                            effectString = ST->getString(STR_SOUTHEAST, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        } else if (skillValue > 0xe0) {
                            effectString = ST->getString(STR_SOUTH, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        } else if (skillValue > 0xa0) {
                            effectString = ST->getString(STR_SOUTHWEST, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        } else if (skillValue > 0x60) {
                            effectString = ST->getString(STR_WEST, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        } else if (skillValue > 0x20) {
                            effectString = ST->getString(STR_NORTHWEST, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        } else if (skillValue >= 0) {
                            effectString = ST->getString(STR_NORTH, 0); // 0x00550efe
                            strcpy(directionBuffer, effectString);  // 0x005c63c0
                        }
                        build_token_string_PARAM((char*)(chatBuffer), (int)(STR_YOU_THINK_YOU_ARE_HEADING), (char*)(directionBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
                        DSPBUF(chatBuffer, 0x10e);
                        SENDMSG(OP_SenseHeading, 0, 0); return;
                    }
                    case SKILL_MEND: {
                        SENDMSG(OP_Mend, 0, 0); return;
                    }
                    case SKILL_HIDE: {
                    if (g_SkillInUse == SKILL_HIDE) {   // 0x007989e2
                        g_0x00798780 = 0;
                        DSPMSG(0x307f, 0x10e);
                        UpdateMyVisibleStatus();
                        g_SkillInUse = (short)0xffff;   // 0x007989e2
                        return;
                    }
                    if (g_EverQuestinfo.AutoAttack != '\0') { DSPMSG(0x3087, 0x10e); return; }   // 0x007f6ffe
                    skillFactor = 0.001;
                    characterStatus = Skill(SKILL_HIDE);
                    if (characterStatus > 0x32) {
                        skillFactor = 0.5 * ((double)(characterStatus - 0x32) * 0.001);
                        if (skillFactor > 0.5) skillFactor = 0.5;
                    }
                    characterStatus = (int)(TH)->SpawnInfo;
                    {
                        double neg = -skillFactor;
                        if (!((((EQPlayer*)characterStatus)->MovementSpeedY >= neg && ((EQPlayer*)characterStatus)->MovementSpeedY <= skillFactor &&
                               ((EQPlayer*)characterStatus)->MovementSpeedX >= neg && ((EQPlayer*)characterStatus)->MovementSpeedX <= skillFactor &&
                               ((EQPlayer*)characterStatus)->MovementSpeedZ >= neg && ((EQPlayer*)characterStatus)->MovementSpeedZ <= skillFactor) ||
                              g_pAltAdvManager->CalculateNimbleEvasionChance(this) != 0)) { // 0x004b7a5d
                            DSPMSG(0x3088, 0x10e); return;
                        }
                    }
                    g_SkillInUse = 0x1d;   // 0x007989e2
                    g_pTrackingHiddenTarget = 0;
                    g_0x00798768 = (int)(TH)->SpawnInfo->Y;
                    g_0x0079876c = (int)(TH)->SpawnInfo->X;
                    g_0x00798770 = (int)(TH)->SpawnInfo->Z;
                    g_0x00798780 = 1;
                    send_message(&g_world, OP_Hide, 0, 0, 1);   // 0x0054e51a
                    DSPMSG(0x3089, 0x10e);
                    UpdateMyVisibleStatus();
                    return;
                    }
                    case SKILL_SNEAK: {
                        characterStatus = (int)(TH)->SpawnInfo;
                        if ((char)((EQPlayer*)characterStatus)->IsSneaking != '\0') {
                            ((EQPlayer*)characterStatus)->IsSneaking = 0;
                            tm_.sneakMsg.spawn_id = (short)(TH)->SpawnInfo->SpawnId;
                            tm_.sneakMsg.type = 0xf;
                            tm_.sneakMsg.value = 0;
                            send_message(&g_world, OP_SpawnAppearance, (char*)&tm_.sneakMsg, sizeof(tm_.sneakMsg), 1);   // 0x0054e51a
                            DSPMSG(0x3032, 0x10e); return;
                        }
                        if (g_EverQuestinfo.AutoAttack != '\0') { DSPMSG(0x3084, 0x10e); return; }   // 0x007f6ffe
                        if ((char)((EQPlayer*)characterStatus)->ActorInfo->BodyEnvironment != '\0') { DSPMSG(0x3085, 0x10e); return; }
                        send_message(&g_world, OP_Sneak, 0, 0, 1);   // 0x0054e51a
                        DSPMSG(0x3086, 0x10e); return;
                    }
                    case SKILL_PICK_POCKETS: {
                if (g_pTarget == 0) { DSPMSG(0x3075, 0x10e); return; }
                if ((char)g_pTarget->IsGameMaster != 0) return;
                {
                    unsigned char entityType = g_pTarget->Type;
                    if (entityType >= 2) { DSPMSG(0x3076, 0x10e); return; }
                    if ((char)(TH)->StunnedState == '\x01') { DSPMSG(0x3077, 0x10e); return; }
                    if (g_EverQuestinfo.AutoAttack != '\0') { DSPMSG(0x3078, 0x10e); return; }   // 0x007f6ffe
                    if (g_pTarget->Type == 0) {
                        if (g_pTarget == (void*)(TH->SpawnInfo)) { DSPMSG(0x3079, 0x10e); return; }
                        if ((char)g_pTarget->IsPlayerKill == 0 && g_0x006ec740 != 4) { DSPMSG(0x307a, 0x10e); return; }
                        if ((char)(TH)->SpawnInfo->IsPlayerKill == 0 && g_0x006ec740 != 4) { DSPMSG(0x307b, 0x10e); return; }
                    }
                    if (g_0x006ec740 == 4) {
                        if (entityType == 0) {
                            characterStatus = g_pTarget->NotOnSameDeity((EQPlayer*)((void*)(TH->SpawnInfo)), 0); // 0x005097d2
                            if (characterStatus == 0) { DSPMSG(0x307c, 0x10e); return; }
                            characterStatus = (unsigned char)(char)g_pTarget->Level ;
                            characterStatus = (int)(unsigned char)(char)g_pTarget->Level;
                            int diff = (unsigned char)(char)g_pTarget->Level - (unsigned char)(char)(TH)->SpawnInfo->Level;
                            if (diff < -5) goto lab307d;
                            if (diff > 5) goto lab307d;
                            if ((unsigned char)(char)g_pTarget->Level < 6) {
lab307d:
                                DSPMSG(0x307d, 0x10e); return;
                            }
                            ; goto LAB_steal40d;
                        }
                    }
LAB_steal40d:
                    distance = g_pDisplay->PlayerDistance(TH->SpawnInfo, g_pTarget, 0.0f); // 0x004b1f80
                    if (distance > 15.0f) { DSPMSG(0x307e, 0x10e); return; }
                    mb_.target = (short)g_pTarget->SpawnId;
                    mb_.source = (short)(TH)->SpawnInfo->SpawnId;
                    mb_.status = (char)0xff;
                    mb_.skill = TH->Skills[SKILL_PICK_POCKETS];
                    mb_.money = 0;
                    strcpy(mb_.data, &g_0x0062ffe0);  // 0x005c63c0
                    g_WaitingForServerAck = g_WaitingForServerAck + 1;
                    send_message(&g_world, OP_PickPocket, (char*)&mb_, 0x12, 1);   // 0x0054e51a; 0x12 bytes: the fixed part and data's first 6, as the original sends
                    MakeMeVisible(0);
                    return;
                }
                }
                case SKILL_TRACKING: {
                    if (g_bNewUI != '\0') {
                        g_pTrackingWnd->Activate();   // 0x0063d67c; 0x004382a1
                    } else {
                        float maxDist;
                        char tt = g_ZoneInfo.TimeType;   // 0x0079892C
                        if (tt == 2 || tt == 1 || tt == 5) {
                            short sv = TH->Skills[SKILL_TRACKING];
                            maxDist = (float)(int)sv * 10.0f + 500.0f;
                            if (sv > 0x64) maxDist = (float)(sv - 0x64) * 10.0f + maxDist;
                        } else {
                            short sv = TH->Skills[SKILL_TRACKING];
                            maxDist = (float)((int)sv / 2) + 500.0f;
                            if (sv > 0x64) maxDist = (float)(sv - 0x64) * 4.0f + maxDist;
                        }
                        g_pEQMain->Deactivate();   // vtable[2]
                        g_pEQMain->CurrentScreen = 0;
                        g_pEQMain->TrackSelectionOpen = 1;
                        g_pEQMain->TrackSelectedIndex = 0;
                        g_pEQMain->MenuPage = 0;
                        int n = 1000;
                        int i = 0;
                        do {
                            i++;
                            g_pEQMain->TrackList[i - 1].Entity = 0;
                            g_pEQMain->TrackList[i - 1].Distance = -1.0f;
                            g_pEQMain->TrackList[i - 1].Index |= 0xffffffff;
                            g_pEQMain->TrackList[i - 1].Flags = 0;
                            n--;
                        } while (n != 0);
                        short trackCount = 0;
                        if (g_GroupLeader[0] != '\0') {
                            int* pGroup = (int*)g_GroupMembers;
                            char* pParty = g_GroupNames[0];   // 0x007912b5
                            int gn = 5;
                            do {
                                if (*pParty != '\0' && *pGroup != 0) {
                                    g_pEQMain->TrackList[trackCount].Distance = g_pDisplay->PlayerDistance((EQPlayer*)(*pGroup), g_pControlledPlayer, 0.0f); // 0x004b1f80
                                    g_pEQMain->TrackList[trackCount].Entity = (EQPlayer*)*pGroup;
                                    g_pEQMain->TrackList[trackCount].Index = trackCount;
                                    trackCount = trackCount + 1;
                                }
                                pParty += 0x40;
                                pGroup++;
                                gn--;
                            } while (gn != 0);
                        }
                        int ent = (int)g_pEntityList;
                        for (; ent != 0; ent = (int)((EQPlayer*)ent)->Next) {
                            if (ent == (int)g_pControlledPlayer) continue;
                            if (((EQPlayer*)ent)->Type > 1) continue;
                            short race = (short)((EQPlayer*)ent)->Race;
                            if (race == (short)0x8f) continue;   // a race id without a client text (GetRaceDesc names none): stays a number
                            if ((int)((EQPlayer*)ent)->ActorInfo->Rider != 0) continue;
                            if (race == (short)RACE_BOAT || race == RACE_SHIP || race == RACE_LAUNCH || race == RACE_GHOST_SHIP || race == (short)0x8e) continue;   // a race id without a client text (GetRaceDesc names none): stays a number
                            if (g_pDisplay->IsInvisible(g_pControlledPlayer, (EQPlayer*)ent) != 0) continue; // 0x004afa90
                            short grouped = 0;
                            if (g_GroupLeader[0] != '\0') {
                                int* pg = (int*)g_GroupMembers;
                                char* pp = g_GroupNames[0];   // 0x007912b5
                                int gn = 5;
                                do {
                                    if (*pp != '\0' && *pg == ent) grouped = 1;
                                    pp += 0x40;
                                    pg++;
                                    gn--;
                                } while (gn != 0);
                            }
                            if (trackCount < 0x3e8 && grouped == 0) {
                                g_pEQMain->TrackList[trackCount].Distance =
                                    g_pDisplay->PlayerDistance((EQPlayer*)ent, g_pControlledPlayer, 0.0f); // 0x004b1f80
                                if (g_pEQMain->TrackList[trackCount].Distance <= maxDist) {
                                    g_pEQMain->TrackList[trackCount].Entity = (EQPlayer*)ent;
                                    g_pEQMain->TrackList[trackCount].Index = trackCount;
                                    trackCount = trackCount + 1;
                                }
                            }
                        }
                        g_pEQMain->TrackCount = (int)trackCount;
                        g_pEQMain->DoTrackSort(); // 0x004851bb
                        g_pEQMain->DoTrackFilter(); // 0x00485464
                        g_pEQMain->Activate();   // vtable[1]
                    }
                    SENDMSG(OP_Track, 0, 0); return;
                }
                case SKILL_FISHING: {
                    characterStatus = (int)(TH)->SpawnInfo;
                    if ((char)((EQPlayer*)characterStatus)->ActorInfo->FishingEvent != '\0') {
                        if ((char)((EQPlayer*)characterStatus)->Type != '\0') return;
                        TOKMSG(0x9c); return;
                    }
                    if ((char)((EQPlayer*)characterStatus)->ActorInfo->BodyEnvironment != '\0') {
                        if ((char)((EQPlayer*)characterStatus)->Type != '\0') return;
                        TOKMSG(0x9d); return;
                    }
                            if ((char)((EQPlayer*)characterStatus)->Type == '\0') {
                                short fishOut;
                                short fishTemp;
                                if (TH->Inventory[0] != 0) { TOKMSG(0x9e); return; }
                                if (g_EverQuestinfo.AutoAttack != '\0') { TOKMSG(0x9f); return; }   // 0x007f6ffe
                                functionResult = ((int)FindItemByClass(0x24, &fishTemp, &fishOut));   // 0x004c342a
                                if ((char)functionResult == '\0') { TOKMSG(0xa0); return; }
                                if (fishOut != -1 || (fishTemp != 0xd && fishTemp != 0xe)) { TOKMSG(0xa1); return; }
                                functionResult = ((int)FindItemByClass(0x25, 0, 0));   // 0x004c342a
                                if ((char)functionResult == '\0') { TOKMSG(0xa2); return; }
                                if (TH->SpawnInfo != 0) {
                                    ((g_pDisplay)->*(int (CDisplay::*)(void*, unsigned char, void*))(void (CDisplay::*)(EQPlayer*, int, int))&CDisplay::UpdateItemSlot)((void*)(TH->SpawnInfo), (unsigned char)GetTextureSlot(fishTemp), (int*)TH->Inventory[fishTemp]->IDFile);   // 0x004f0c1f; 0x004a9e55 (overload selected, then re-typed: the caller's types kept)
                                }
                                TOKMSG(0xa3);
                                g_SkillInUse = 0x37;   // 0x007989e2
                                g_pTrackingHiddenTarget = 0;
                                g_0x00798768 = (int)(TH)->SpawnInfo->Y;
                                g_0x0079876c = (int)(TH)->SpawnInfo->X;
                                g_0x00798770 = (int)(TH)->SpawnInfo->Z;
                            }
                            if (TH->StandingState == 'd') {
                                Animation_Struct animMsg;   // message 0x40A1 out
                                animMsg.spawnid = (short)(TH)->SpawnInfo->SpawnId;
                                animMsg.action = 5;
                                animMsg.anim_speed = 0.5f;
                                ((g_pDisplay)->*(void (CDisplay::*)(void*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(TH->SpawnInfo, 5, 1, 0, 0.5f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's types kept)
                                send_message(&g_world, OP_Animation, (char*)&animMsg, sizeof(animMsg), 1);   // 0x0054e51a
                            }
                            characterStatus = EqGetTime();
                            TH->SpawnInfo->ActorInfo->FishingTimer = characterStatus + 2000;
                            TH->SpawnInfo->ActorInfo->FishingEvent = 1;
                            SENDMSG(OP_Fishing, 0, 0);
                            return;
                }
                case SKILL_SENSE_TRAPS: {
                    SENDMSG(OP_SenseTraps, 0, 0); return;
                }
                case SKILL_BEGGING: {
                    if (g_pTarget == 0) goto lab3071;
                    if (g_pTarget->Type != 1) {
lab3071:
                        DSPMSG(0x3071, 0x10e); return;
                    }
                    if (g_EverQuestinfo.AutoAttack != '\0') { DSPMSG(0x3072, 0x10e); return; }   // 0x007f6ffe
                    distance = g_pDisplay->PlayerDistance(TH->SpawnInfo, g_pTarget, 0.0f); // 0x004b1f80
                    if (distance > 15.0f) { DSPMSG(0x3073, 0x10e); return; }
                    if (TH->SpawnInfo->VisibilityState > 0) { DSPMSG(0x3074, 0x10e); return; }
                    mb_.target = (short)g_pTarget->SpawnId;
                    mb_.source = (short)(TH)->SpawnInfo->SpawnId;
                    mb_.status = (char)0xff;
                    mb_.skill = TH->Skills[SKILL_BEGGING];
                    mb_.money = 0;
                    strcpy(mb_.data, &g_0x0062ffe0);  // 0x005c63c0
                    g_WaitingForServerAck = g_WaitingForServerAck + 1;
                    send_message(&g_world, OP_Begging, (char*)&mb_, 0x12, 1);   // 0x0054e51a; 0x12 bytes: the fixed part and data's first 6, as the original sends
                    return;
                }
                case SKILL_INTIMIDATION: {
                    if (g_pTarget == 0) {
                        DSPMSG(0x306e, 0x10e);
                        TH->SpawnInfo->ActorInfo->IntimidationTimer = 0;
                        TH->SpawnInfo->ActorInfo->IntimidationStage = 0;
                        goto LAB_done;
                    }
                    if (g_pTarget == g_pSelf || g_pTarget == g_pControlledPlayer) {
                        DSPMSG(0x3193, 0x10e);
                        TH->SpawnInfo->ActorInfo->IntimidationTimer = 0;
                        TH->SpawnInfo->ActorInfo->IntimidationStage = 0;
                        return;
                    }
                    if ((char)g_pSelf->StandingState != 100) {
                        DSPMSG(0x3070, 0x10e);
                        TH->SpawnInfo->ActorInfo->IntimidationTimer = 0;
                        TH->SpawnInfo->ActorInfo->IntimidationStage = 0;
                        return;
                    }
                    TH->SpawnInfo->ActorInfo->IntimidationStage = 6;
                    SENDMSG(OP_InstillDoubt, 0, 0);
                    return;
                }
                case SKILL_TAUNT: {
                if (g_pTarget == 0) goto lab306b;
                if (g_pTarget->Type != 1) {
lab306b:
                    DSPMSG(0x306b, 0x10e); return;
                }
                distance = g_pDisplay->PlayerDistance(TH->SpawnInfo, g_pTarget, 0.0f); // 0x004b1f80
                {
                    float mr = get_melee_range((EQPlayer*)((void*)(TH->SpawnInfo)), g_pTarget);   // 0x004f3898
                    if (distance > mr) { DSPMSG(0x182, 0x10e); return; }
                    {
                        short raceId = (short)g_pTarget->Race;
                        if (raceId != (short)RACE_BOAT && raceId != RACE_SHIP && raceId != RACE_LAUNCH) {
                            build_token_string_PARAM((char*)(chatBuffer), (int)(STR_YOU_TAUNT_TO_IGNORE_OTHERS_AND), (char*)(CEQ->trimName(g_pTarget->Name)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x00537d39
                            DSPBUF(chatBuffer, 0x10e);
                            tm_.tauntMsg.new_target = (short)g_pTarget->SpawnId;
                            SENDMSG(OP_Taunt, &tm_.tauntMsg, sizeof(tm_.tauntMsg));
                        } else {
                            DSPMSG(0x306c, 0x10e);
                        }
                        return;
                    }
                }
                }
                default: return;
            }
        }
        return;
    }

LAB_attack:
    g_AltTimerReady = 0;   // 0x007cd846
    switch ((unsigned char)skillId) {
        case SKILL_BASH: {
        EQ_Equipment* slot13Item = (EQ_Equipment*)((TH)->Inventory[13]);
        EQ_Equipment* slot14Item = (EQ_Equipment*)((TH)->Inventory[14]);
        if (slot13Item != 0 && TH->SpawnInfo != 0 && (int)(TH)->SpawnInfo->ActorInfo != 0) {
            if (GetAbility(0x4f) != 0) {
                char st = (char)slot13Item->Skill;
                if (st == 1 || st == 4 || st == 0x23) {
                    (TH->SpawnInfo->*(void (EQPlayer::*)(int, unsigned char, int))&EQPlayer::DoAttack)(0x64, 0xa, (int)g_pTarget); return;   // 0x0050a0f8 (re-typed: the caller's types kept)
                }
            }
        }
        if (slot14Item != 0 && slot14Item->Type == 0 && slot14Item->Skill == 8) goto LAB_atk;
        {
            EQ_Item* dac = (TH)->Inventory[13];
            if (dac != 0) {
                short itemId = dac->ID;
                if (itemId == 0x2b2a || itemId == 0x2773 || itemId == 0x382f) goto LAB_atk;
            }
        }
        DSPMSG(0x306a, 0x10e); return;
        }
        case 0x6f: {
            if (TH->Innates[11] == (short)0xff) return;
            (TH->SpawnInfo->*(void (EQPlayer::*)(int, unsigned char, int))&EQPlayer::DoAttack)(0x64, 0xa, (int)g_pTarget); goto LAB_done;   // 0x0050a0f8 (re-typed: the caller's types kept)
        }
        case SKILL_BACKSTAB: case SKILL_DRAGON_PUNCH: case SKILL_EAGLE_STRIKE: case SKILL_FLYING_KICK:
        case SKILL_KICK: case SKILL_ROUND_KICK: case SKILL_TIGER_CLAW: {
LAB_atk:
            (TH->SpawnInfo->*(void (EQPlayer::*)(int, unsigned char, int))&EQPlayer::DoAttack)(0x64, (unsigned char)skillId, (int)g_pTarget); return;   // 0x0050a0f8 (re-typed: the caller's types kept)
        }
        default: return;
    }
LAB_done: ;

}
