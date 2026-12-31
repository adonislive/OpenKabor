#include "EQ_Equipment.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Item.h"
#include "EQ_Note.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // _stricmp, strcat, strcpy, strlen (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x006ec740; // pk_server flag
extern int g_0x00763ba8; // zone restriction dword
extern int g_0x00799784; // camp exit code
// 0x004c8492 EQ_Character_HitBySpell
// this=ESI (/Os), RET 4, EBX=zero cache.

extern "C" int g_0x0062ffe0;       // EmptyStringValue
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x00798734;      // g_needsUIRefresh
#include "EQ_Main.h"
extern "C" int g_0x008060d4;       // SwitchManager/DoorSpawnList
extern "C" int g_0x00806154;       // EQP_IDArray
extern "C" unsigned char g_0x008092d8;      // is_new_ui
#include "SkillManager.h"
extern "C" char g_0x00799774;      // group flag

#include "EQGfx_Dx8.h"   // t3dFloatFastCosine, t3dFloatFastSine

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int DoSpellCheck(int spellId, int* spellDataBuffer, int);   // definer's C++ declaration; 0x004f1f7f
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration; 0x0054050c
// CEverQuest::dsp_chat (0x00537f99, 0x005380fd) is a member (see struct EQ_Character)
int __cdecl IsSpellEffectValid(EQ_Spell* spell, int effectIndex);   // definer's C++ declaration; 0x004c6290
#include "EQMisc.h"
// SavePC 0x00535eca is a member (see struct EQ_Character)
extern "C" int  send_message(int, int, char*, int, char); // 0x0054e51a
extern "C" int __stdcall EQ_Character_NoMezMe(int p0, int p1, int p2);   // NoMezMe -- the definer's declaration (_EQ_Character_NoMezMe@12, 0x005586ed; this line declared it cdecl with no parameters and nothing used it -- the call below spelled the stand-in member ?EQ_Character_NoMezMe@EQ_Character_h_004c8492@@QAEHHHH@Z)

// IsValidSpellIndex
extern "C" bool IsValidSpellIndex(int);   // 0x004d79ea

#define ZONEID (ZoneId)// ContainerItem[0x20]



#include "StringTable.h"
#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQWorldData.h"
#include "EQSwitch.h"
#include "EQPMInfo.h"
#include "Packets.h"   // resurrectMsg, message 0x412A out
// 0x004c8492

void EQ_Character::HitBySpell(Action_Struct* hit)   // hit: the hit, message 0x4046's record
{
    int zero = 0;
    char messageBuffer[256];
    struct { int spellData[12]; char tempBuffer[128]; } spellCheckBuf;   // DoSpellCheck (0x004f1f7f) clears and fills all 0xB0 bytes (spellData runs on into tempBuffer); tempBuffer is later reused for each stat line's text

    resurrectMsg pkt;   // message 0x412A: resurrect the targeted corpse
    char messageBuffer1[256];
    char messageBuffer2[256];
    struct HitBySpellLocals { float m0; int m1; int m2; unsigned char m3; } frameLocals;   // four locals kept together (the defines below)
    float targetX;
    float targetZ;
    char casterLevel;
    unsigned char spellEffectCounter;
    float spellDuration;
    unsigned int bodyTypeFilter1;
    short spellId;
    int isGroupSpell = 0;
    EQ_Spell* spellInfo;
    int casterEntity;
    int spellEffectModifiedValue = 0;
    char* _9;
    EQ_Character* casterCharInfo;
#define bodyTypeFilter2 frameLocals.m1
    int currentEntity;
    short currentSpellId;
    unsigned char effectIndex;
#define bodyTypeFilter3 frameLocals.m2
    unsigned char spellEffectType_;
    EQPlayer* targetEntityPointer;
    EQPlayer* targetEntity;
    EQ_Spell* spellRecord;
    EQ_Spell* sb;
    EQ_Spell* existingSpell;
    EQSwitch* currentDoor;
    int operationResult;
    short durationValue;
    int totalSpellAffects;
    int spellEffectResult;
    _GAMEBUFFINFO* buff;
    EQ_Character* charInfo;
#define characterLevel frameLocals.m3
#define targetY_ frameLocals.m0
    float calculatedFloatValue;
    int Item;
    short value; short unusedValue;
    char casterLevel_;
    EQ_Character* tokenThis;
    union { int (__stdcall* f)(int, int, int); int (EQ_Character::*m)(int, int, int); } uMez;   // 0x005586ed: the definer's stdcall C function, called with this in ECX as before (the reverse union)
    uMez.f = &EQ_Character_NoMezMe;   // 0x005586ed
    tokenThis = this;
    bodyTypeFilter1 = 0xffffffff;
    bodyTypeFilter2 = -1;
    bodyTypeFilter3 = -1;
    if ((SpawnInfo == 0) || ((int)SpawnInfo->ActorInfo == 0)) goto LAB_004ca73f;
    currentSpellId = hit->spell;
    operationResult = (int)currentSpellId;
    if (!IsValidSpellIndex(operationResult)) goto LAB_004ca73f;   // 0x004d79ea
    if ((operationResult < 0) || (operationResult >= 4000))
        spellInfo = g_pSpellManager->DefaultSpell;
    else
        spellInfo = g_pSpellManager->Spells[operationResult];
    if (spellInfo == 0) goto LAB_004ca73f;
    {
        unsigned short casterSpawnId = hit->source;
        if ((casterSpawnId <= 0) || (casterSpawnId >= 5000))
            casterEntity = 0;
        else
            casterEntity = (int)g_EntityArray[casterSpawnId];
        casterEntity = casterEntity + 0;
        if (casterEntity == 0) {
            EQTRACE((int)"Caster is NULL in HitBySpell()!\n");   // 0x00402314; 0x00607248
            goto LAB_004ca73f;
        }
    }
    if (spellInfo->Attrib[0] == 0x91) isGroupSpell = 1;
    if (((0 < (short)TotalSpellAffects(0x28, 1, (short*)(0))) && (currentSpellId != 0x3d6)) && (isGroupSpell == 0))
        goto LAB_004ca73f;
    characterLevel = ((EQPlayer*)casterEntity)->Level; // Level (casterEntity->Level)
    if (((currentSpellId >= 0x4e4) && (currentSpellId <= 0x4f2)) &&
        ((durationValue = (short)hit->level, 0 < durationValue && (durationValue <= 0x3c))))
        characterLevel = *(unsigned char*)&hit->level;
    if ((casterEntity == (int)SpawnInfo) && (spellInfo->Attrib[0] == 0x17))
        goto LAB_004ca73f;
    if (((currentSpellId == 0x29a) || (currentSpellId == 0x2a2)) && (Level < 0x2e)) {
        if ((SpawnInfo == 0) || (SpawnInfo->Type != 0))
            goto LAB_004ca73f;
        token_string_to_client(this, (int)(STR_YOU_ARE_NOT_YET_EXPERIENCED_ENOUGH), (int)(0x121), (short)(0));
        goto LAB_004ca73f;
    }
    if (((spellInfo->TargetType == 0x14) && (SpawnInfo != 0)) &&
        ((SpawnInfo->Type == 0) && (((EQPlayer*)casterEntity)->Type == 0))) {
        charInfo = SpawnInfo->CharInfo;
        casterCharInfo = ((EQPlayer*)casterEntity)->CharInfo;
        if (casterCharInfo != charInfo) {
            if (g_0x006ec740 != 0) {
                if ((casterCharInfo == 0) || (charInfo == 0)) goto LAB_004c8684;
                operationResult = ((EQ_PC*)casterCharInfo)->IsAGroupMember(charInfo->Name);
                if (operationResult == 0) {
                    goto LAB_004c8684;






                }
                token_string_to_client(casterCharInfo, (int)(STR_THIS_SPELL_CANNOT_BE_CAST_ON), (int)(0x121), (short)(0));
                goto LAB_004ca73f;
            } else {
                if (casterCharInfo == 0) goto LAB_004ca73f;
                token_string_to_client(casterCharInfo, (int)(STR_CANNOT_AFFECT_PC), (int)(0x121), (short)(0));
                goto LAB_004ca73f;
            }
        } else {
            goto LAB_004c8684;






        }
    }
LAB_004c8684:
    operationResult = DoSpellCheck((int)currentSpellId, spellCheckBuf.spellData, 1);   // 0x004f1f7f
    if (operationResult == 0) {
        fdebug("*** DISCONNECTING: HitBySpell() is throwing a CMD_EXITGAME at %s:%lu\n", "C:\\EverQuest\\EverQuest\\EQ_Character_MagicSystem.cpp", 0x2c6a);   // 0x00564b10 fdebug; 0x006071cc; 0x00607214
        ExecuteCmd(0xca, 0, 0);   // 0x0054050c
    }
LAB_rdB_dsc:
    {
        unsigned short id2 = hit->spell_id_unused;
        EQ_Spell* existingEffect;
        if (id2 != 0) {
            operationResult = id2;
            if ((operationResult < 0) || (operationResult >= 4000)) existingEffect = g_pSpellManager->DefaultSpell;
            else existingEffect = g_pSpellManager->Spells[operationResult];
        }
        if (existingEffect != 0) spellRecord = spellInfo; else spellRecord = spellInfo;

    }
    {
        unsigned char targetType = spellRecord->TargetType; // TargetType
        if (!((((targetType == 0xd) || (targetType == 0x14)) && (casterEntity == (int)SpawnInfo)) ||
              (((((spellRecord->SpellType != 1) || (((EQPlayer*)casterEntity)->Type != 0)) ||
                 (SpawnInfo->Type != 0)) ||
                (((spellEffectType_ = spellRecord->Attrib[0], spellEffectType_ != 0xc) &&
                  (spellEffectType_ != 0x1c)) &&
                 (((spellEffectType_ != 0x1d) && (currentSpellId != 0x628)) &&
                  (((char)spellRecord->SpellAffectIndex(0x1b) == 0) || // 0x004d79c8
                   ((char)((EQPlayer*)casterEntity)->IsGameMaster != 0))))) ||
               (operationResult = ((EQ_PC*)(this))->IsAGroupMember(((EQPlayer*)casterEntity)->Name), operationResult != 0)) &&
              (spellEffectResult = ((EQPlayer*)casterEntity)->AllowedToAttack(SpawnInfo, (int)currentSpellId), // 0x0050996a
               (char)spellEffectResult != 0)))
            goto LAB_004ca717;
    }

    if (spellRecord->SpellType == 0) {
        buff = GetPCSpellAffect('\f', (short*)(0));
        RemovePCAffect((int)(buff));
        buff = GetPCSpellAffect('\x1c', (short*)(0));
        RemovePCAffect((int)(buff));
        buff = GetPCSpellAffect('\x1d', (short*)(0));
        RemovePCAffect((int)(buff));
        SpawnInfo->IsSneaking = 0;
        SpawnInfo->ActorInfo->Unknown18E = 0;
        SpawnInfo->VisibilityState = 0;
    }
    targetEntityPointer = SpawnInfo;
    Cur_HP(targetEntityPointer->Type);
    durationValue = CalculateSpellDuration(spellRecord, characterLevel, 0);
    if ((spellRecord->SpellType == 0) &&
        ((char)spellRecord->SpellAffectIndex(0x7b) != 0)) { // 0x004d79c8
        short buffCount = (unsigned char)spellRecord->SpellAffectIndex(0x7b); // 0x004d79c8
        short screechTotal;
        screechTotal = TotalSpellAffects('{', 1, (short*)(0));   // 0x004c6b6d
        if ((short)(CalcAffectChange(spellRecord, Level, (unsigned char)(buffCount - 1), 0)
                    + screechTotal) >= 0) {
            build_token_string_PARAM((char*)(messageBuffer2), (int)(STR_SCREECH_BUFF_BLOCK), spellRecord->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(messageBuffer2, 0x121, 1); // 0x00537f99
            goto LAB_004ca73f;
        }
    }
    if (spellInfo->DurationType == 0) {   // DurationType
        EQ_Character* existingEffect_; existingEffect_ = 0;
        if (SpawnInfo->Type == 0) existingEffect_ = this;
        spellEffectCounter = 0;
        for (; spellEffectCounter < 0xc; spellEffectCounter = spellEffectCounter + 1) {
            if (SpawnInfo == 0) goto LAB_004ca73f;
            operationResult = IsSpellEffectValid(spellInfo, spellEffectCounter);
 // g_0x004c6290
            if (operationResult != 0) {
                spellEffectModifiedValue = (short)CalcAffectChange(spellInfo, characterLevel, spellEffectCounter, 0);
                if (currentSpellId != 0xad7) {
                    if (((currentSpellId == 0x57) || (currentSpellId == 0xad7)) && (((EQPlayer*)casterEntity)->Level > 0x28)) {
                        if (((int)((EQPlayer*)casterEntity)->ActorInfo == 0) ||
                            ((char)((EQPlayer*)casterEntity)->ActorInfo->AltAdvAbilities[74] == 0)) {
                            operationResult = (((EQPlayer*)casterEntity)->Level - 0x28) * 0x2c;
                            if (operationResult < 0) operationResult = 0;
                            spellEffectModifiedValue = (spellEffectModifiedValue + operationResult);
                        } else {
                            spellEffectModifiedValue = 0x2710;
                        }
                    } else if (((currentSpellId == 0x58) || (currentSpellId == 0xad6)) &&
                               (((EQPlayer*)casterEntity)->Level > 0x28)) {
                        operationResult = (((EQPlayer*)casterEntity)->Level - 0x28) * 0x14;
                        if (operationResult < 0) operationResult = 0;
                        else if (400 < operationResult) operationResult = 400;
                        spellEffectModifiedValue = (spellEffectModifiedValue - operationResult);
                        operationResult = (int)((EQPlayer*)casterEntity)->ActorInfo;
                        if ((operationResult != 0) && (((EQPMInfo*)operationResult)->ActiveDiscipline == 0x1a)) {
                            spellEffectModifiedValue = ((spellEffectModifiedValue * 6) / 4);
                            ((EQPMInfo*)operationResult)->ActiveDiscipline = 0;
                        }
                    } else if (((currentSpellId != 0xace) && (currentSpellId == 0x2e6)) &&
                               (((EQPlayer*)casterEntity)->Level > 0x2d)) {
                        operationResult = (((EQPlayer*)casterEntity)->Level - 0x2d) * 10;
                        if (operationResult < 0) operationResult = 0;
                        else if (200 < operationResult) operationResult = 200;
                        spellEffectModifiedValue = (spellEffectModifiedValue - operationResult);
                        if (((int)((EQPlayer*)casterEntity)->ActorInfo != 0) &&
                            (((EQPlayer*)casterEntity)->ActorInfo->ActiveDiscipline == 0x1d)) {
                            spellEffectModifiedValue = ((spellEffectModifiedValue * 6) / 5);
                        }
                    }
                }
                if (((spellInfo->TargetType == 0x14) || (spellInfo->TargetType == 0xd)) &&
                    (casterEntity == (int)SpawnInfo)) {
                    if (spellInfo->Attrib[spellEffectCounter] == 0) {
                        if ((hit->tap_amount & 0x8000) != 0) {
                            spellEffectModifiedValue = (unsigned int)hit->tap_amount | 0xffff0000;
                        } else {
                            spellEffectModifiedValue = (unsigned int)hit->tap_amount;
                        }
                    } else {
                        spellEffectModifiedValue = -(int)(unsigned int)hit->tap_amount;
                    }
                } else {
                    if ((BardCastBard(spellInfo, ((EQPlayer*)casterEntity)->Class) != 0) &&
                        (spellInfo->Attrib[spellEffectCounter] != 0x1b)) {
                        operationResult = hit->base_damage;
                        if ((0 < operationResult && (operationResult < 0x28))) {
                            { float f = (float)operationResult; f *= 0.1f; f *= spellEffectModifiedValue; spellEffectModifiedValue = (short)(int)f; }
                        }
                    }
                }
                currentEntity = (int)SpawnInfo;
                if (currentEntity == 0) goto LAB_004ca73f;
                switch (spellInfo->Attrib[spellEffectCounter]) {
                case 0x1a:
                                if (((char)((EQPlayer*)currentEntity)->Type != 0) || (existingEffect_ == 0)) goto LAB_004ca73f;
                                operationResult = RandNbr();
                                if (operationResult % 100 + 1 < 0x62) {
                                    targetEntityPointer->ActorInfo->AttachedEntity = (EQPlayer*)(0);
                                    calculatedFloatValue = ((EQ_PC*)existingEffect_)->BindY[0];
                                    existingEffect_->VehicleName[0] = 0;
                                    targetEntityPointer->Y = calculatedFloatValue;
                                    ZoneEnterY = calculatedFloatValue; // Buffs[8].Counters
                                    calculatedFloatValue = ((EQ_PC*)existingEffect_)->BindX[0];
                                    targetEntityPointer->X = calculatedFloatValue;
                                    ZoneEnterX = calculatedFloatValue;
                                    calculatedFloatValue = ((EQ_PC*)existingEffect_)->BindZ[0];
                                    targetEntityPointer->Z = calculatedFloatValue;
                                    ZoneEnterZ = calculatedFloatValue;
                                    targetEntityPointer->PlaySoundA(0x89); // 0x0050c23e
                                    if (((EQ_PC*)existingEffect_)->BindZoneId[0] == ZONEID) goto LAB_004c9fcc;

                                    g_pEverQuest->MoveToZone(((EQ_PC*)existingEffect_)->BindZoneId[0], "gate spell", 0, '\x06'); // 0x00546081; 0x006071c0
                                    goto LAB_004ca01c;
                                }
                                token_string_to_client(this, (int)(STR_GATE_FAIL), (int)(0x121), (short)(0));
                    break;
                case 0x19:
                                if (((char)((EQPlayer*)currentEntity)->Type != 0) || (existingEffect_ == 0)) goto LAB_004ca73f;
                                if (g_pEQWorldData->IsNoBindZone(ZONEID) != 0) { // 0x00523f23
                                    token_string_to_client(this, (int)(STR_YOU_CANNOT_SEEM_TO_DEVELOP_AN_AFFINITY_NO_BIND_ZONE), (int)(0x121), (short)(0));
                                    goto LAB_004ca73f;
                                }
                                EQ_Character* ee; ee = existingEffect_;
                                if ((casterEntity == (int)SpawnInfo) || ((char)((EQPlayer*)casterEntity)->IsGameMaster != 0)) {
                                    if (g_0x00763ba8 == 0) {
                                        if (g_ZoneInfo.TimeType == 1) operationResult = 0;   // 0x0079892C
                                        else {
                                            operationResult = g_pEQWorldData->ExpansionZone(ZONEID); // 0x00523ec1
                                            if (g_0x006ec740 == 4) goto LAB_004c8c92;
                                        }
                                    } else {
LAB_004c8c92:
                                        operationResult = 1;
                                    }
                                    if (((((char)((EQPlayer*)casterEntity)->IsGameMaster != 0) || (operationResult == 0)) ||
                                         (g_ZoneInfo.TimeType == 2)) ||   // 0x0079892C
                                        (((g_ZoneInfo.TimeType == 3 || (g_ZoneInfo.TimeType == 4)) ||   // 0x0079892C
                                          (operationResult = InSpecialBindSpot(targetEntityPointer), operationResult != 0)))) {
                                        ((EQ_PC*)ee)->BindZoneId[0] = ZONEID;
                                        ((EQ_PC*)ee)->BindY[0] = targetEntityPointer->Y;
                                        ((EQ_PC*)ee)->BindX[0] = targetEntityPointer->X;
                                        ((EQ_PC*)ee)->BindZ[0] = targetEntityPointer->Z;
                                        g_0x00799784 = 7;
                                        g_pEverQuest->SavePC(0, 1, 0xe); // 0x00535eca
                                        goto LAB_004ca01c;
                                    }
                                    token_string_to_client(this, (int)(STR_YOU_CANNOT_SEEM_TO_DEVELOP_AN_AFFINITY_NOT_BIND_SPOT), (int)(0x121), (short)(0));
                                    goto LAB_004ca73f;
                                } else {
                                    if (((g_ZoneInfo.TimeType == 2) || (g_ZoneInfo.TimeType == 3)) ||   // 0x0079892C
                                        ((g_ZoneInfo.TimeType == 4 ||   // 0x0079892C
                                          (operationResult = InSpecialBindSpot(targetEntityPointer), operationResult != 0)))) goto LAB_bind2;
                                }
                                token_string_to_client(this, (int)(STR_YOU_CANNOT_SEEM_TO_DEVELOP_AN_AFFINITY_NOT_BIND_SPOT), (int)(0x121), (short)(0));
                                goto LAB_004ca73f;
LAB_bind2:
                                ((EQ_PC*)ee)->BindZoneId[0] = ZONEID;
                                ((EQ_PC*)ee)->BindY[0] = targetEntityPointer->Y;
                                ((EQ_PC*)ee)->BindX[0] = targetEntityPointer->X;
                                ((EQ_PC*)ee)->BindZ[0] = targetEntityPointer->Z;
                                goto LAB_004ca73f;
                    break;
                case 0x18:
                            if ((char)((EQPlayer*)currentEntity)->Type == 0) {
                                ((EQ_PC*)(this))->SetFatigue((int)((EQ_PC*)this)->Fatigue + spellEffectModifiedValue);
                            }
                    break;
                case 0x14:
                            if ((spellEffectModifiedValue < 0) &&
                                (buff = GetPCSpellAffect('\x14', (short*)(0)), buff != 0)) {
                                spellId = (((short)(unsigned char)characterLevel - (short)(unsigned char)buff->CasterLevel) + 10) * 5;
                                if (spellId < 5) value = 5;
                                else {
                                    value = 95;
                                    if (spellId <= 95) value = spellId;
                                }
                                operationResult = number_percent();
                                if (value < operationResult) goto LAB_004ca01c;
                                goto LAB_004c9dbb;
                            }
                    break;
                case 0xf:
                            if ((char)Class != CLASS_BARD) {  // Class
                                if ((char)((EQPlayer*)currentEntity)->Type == 1) { // Type==1
                                    unsigned char casterLevelF = Level; // Level
                                    if (casterLevelF <= 0x34) {
LAB_004c8dc0:
                                        if (casterLevelF <= 0x36) goto LAB_004c8dd7;
                                    } else if (casterLevelF <= 0x36) {
                                        spellEffectModifiedValue = (spellEffectModifiedValue / 2);
                                        goto LAB_004c8dc0;
                                    }
                                    spellEffectModifiedValue = (spellEffectModifiedValue / 3);
                                    if (spellEffectModifiedValue < -0x69) spellEffectModifiedValue = -0x69;
                                }
LAB_004c8dd7:
                                Mana = Mana + (short)spellEffectModifiedValue; // Mana
                                ((int)Cur_Mana());
                            }
                    break;
                case 0x26:
                            strcpy(messageBuffer, g_pStringTable->getString(STR_NOT_HOLDING_ITEM, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                            if (Inventory[0] != 0) {
                                strcpy(messageBuffer, g_pStringTable->getString(STR_THE_ITEM_YOU_ARE_HOLDING_DOES, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                                if ((Inventory[0]->Type == 0) &&
                                    ((((EQ_Equipment*)Inventory[0])->Magic & 1) != 0)) {
                                    strcpy(messageBuffer, g_pStringTable->getString(STR_THE_ITEM_YOU_ARE_HOLDING_IS, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                                }
                            }
LAB_004c8e69:
                            g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); // 0x005380fd
                    goto LAB_004ca01c;
                case 0x34:
                                    if ((short)bodyTypeFilter1 != -1) goto LAB_004c8f3f;
                                    bodyTypeFilter1 = BODYTYPE_UNDEAD;
                                    bodyTypeFilter2 = 8; bodyTypeFilter3 = BODYTYPE_VAMPYRE;   // 8: a body type without a client text
                                    strcpy(messageBuffer, g_pStringTable->getString(STR_SENSE_UNDEAD, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                case 0x36:
                                    if ((short)bodyTypeFilter1 != -1) goto LAB_004c8f3f;
                                    bodyTypeFilter1 = BODYTYPE_ANIMAL;
                                    strcpy(messageBuffer, g_pStringTable->getString(STR_SENSE_ANIMAL, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                case 0x35:
                                    if ((short)bodyTypeFilter1 != -1) goto LAB_004c8f3f;
                                    bodyTypeFilter1 = 0x1b;   // a body type without a client text
                                    bodyTypeFilter2 = 8; bodyTypeFilter3 = BODYTYPE_SUMMONED_CREATURE;   // 8: a body type without a client text
                                    strcpy(messageBuffer, g_pStringTable->getString(STR_SENSE_SUMMONED, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
LAB_004c8f3f:
                                    targetEntity = (EQPlayer*)FindClosest(1, (int)(short)bodyTypeFilter1, (int)(short)bodyTypeFilter2, (int)(short)bodyTypeFilter3);
                                    if (targetEntity != 0) {
                                        g_pTarget = targetEntity;
                                        float br = get_bearing(SpawnInfo->Y, SpawnInfo->X, targetEntity->Y, targetEntity->X);
                                        SpawnInfo->Heading = br;
                                        if (((int)SpawnInfo->ActorInfo != 0) &&
                                            (operationResult = (int)SpawnInfo->ActorInfo->Mount, operationResult != 0)) {
                                            float br2 = get_bearing(((EQPlayer*)operationResult)->Y, ((EQPlayer*)operationResult)->X, targetEntity->Y, targetEntity->X);
                                            ((EQPlayer*)operationResult)->Heading = br2;
                                        }
                                        goto LAB_004c9c3e;
                                    }
                                    g_pEverQuest->dsp_chat((char*)g_pStringTable->getString(STR_SENSE_NOTHING, 0), 0x121, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    goto LAB_004ca01c;
                case 0x33:
                            currentDoor = g_pSwitchList;
                                for (; currentDoor != 0; currentDoor = currentDoor->Next) {
                                    durationValue = currentDoor->GetSwitchDamage(); // 0x005217ba
                                    if (durationValue != 0) {
                                        if (currentDoor != 0) {
                                            float br = get_bearing(SpawnInfo->Y, SpawnInfo->X, currentDoor->Y, currentDoor->X);
                                            SpawnInfo->Heading = br;
                                            operationResult = (int)SpawnInfo->ActorInfo;
                                            if ((operationResult != 0) && (operationResult = (int)((EQPMInfo*)operationResult)->Mount, operationResult != 0)) {
                                                ((EQPlayer*)operationResult)->Heading = SpawnInfo->Heading;
                                            }
                                            g_pEverQuest->dsp_chat((char*)g_pStringTable->getString(STR_SENSE_TRAP, 0), 0x10e, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    goto LAB_004ca01c;
                                        }
                                        break;
                                    }
                                }
                                g_pEverQuest->dsp_chat((char*)g_pStringTable->getString(STR_DO_NOT_SENSE_TRAP, 0), 0x10e, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                    goto LAB_004ca01c;
                case 0x48:
                                if ((g_pTarget != 0) && (g_pTarget->Type >= 2)) {
                                send_message((int)&g_world, OP_HitBySpell, (char*)&g_pTarget->SpawnId, 2, 1);   // 0x0054e51a
                                build_token_string_PARAM((char*)(messageBuffer), (int)(STR_LOOKS_AS_IF_ITS_BEEN_FRESHENED), g_pTarget->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                                g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
                                } else {
                                g_pEverQuest->dsp_chat((char*)g_pStringTable->getString(STR_NOTHING_HAPPENS, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                                }
                                goto LAB_004ca01c;
                case 0x2a:
                            calculatedFloatValue = ((EQPlayer*)currentEntity)->Z;
                            isGroupSpell = 0;
                            int validTeleport;
                            float teleportX;
                            do {
                                int rv = (int)spellInfo->Range;
                                rv = rv + 5;
                                float heading;
                                if (rv <= 4) *(int*)&heading = 4;
                                else { *(int*)&heading = RandNbr() % (rv - 3) + 4; }
                                (*(float*)&spellEffectModifiedValue) = (float)*(int*)&heading;
                                int randomHeading;
                                randomHeading = (RandNbr() % 0x200);   // 0x004f3662
                                heading = (float)randomHeading;
                                float cv = t3dFloatFastCosine((float)randomHeading);   // 0x007f9990
                                EQPlayer* spawnAlias = SpawnInfo; EQPlayer** spawnAliasPtr = &SpawnInfo;   // aliases of SpawnInfo on purpose (measured): with SpawnInfo->Y and currentEntity = (int)SpawnInfo the code differs
                                targetY_ = (float)(cv * (*(float*)&spellEffectModifiedValue) + spawnAlias->Y);
                                currentEntity = (int)spawnAlias + ((int)*spawnAliasPtr - (int)spawnAlias);
                                float sv = t3dFloatFastSine(heading);   // 0x007f9994
                                teleportX = (float)(sv * (*(float*)&spellEffectModifiedValue) + ((EQPlayer*)currentEntity)->X);
                                validTeleport = g_pDisplay->IsValidTeleport((EQPlayer*)(currentEntity), targetY_, teleportX, calculatedFloatValue, heading, (*(float*)&spellEffectModifiedValue)); // 0x004af646
                                if ((char)validTeleport != 0) goto LAB_004c9161;
                                isGroupSpell = isGroupSpell + 1;
                            } while ((short)isGroupSpell <= 0x2710);
                            if ((char)validTeleport != 0) {
LAB_004c9161:
                            {
                                    targetEntityPointer->PlaySoundA(0x89); // 0x0050c23e
                                    SpawnInfo->Y = targetY_;
                                    ZoneEnterY = targetY_;
                                    SpawnInfo->X = teleportX;
                                    ZoneEnterX = teleportX;
                                    SpawnInfo->Z = calculatedFloatValue;
                                    targetEntity = SpawnInfo;
                                    ZoneEnterZ = calculatedFloatValue;
                                    float fh = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, char))&CDisplay::GetPlayerFloorHeight)((int)targetEntity, targetEntity->Y, targetEntity->X, targetEntity->Z, 1);   // 0x004b3a84 (re-typed: the caller's types kept)
                                    if (fh != -1e+27f) {
                                        SpawnInfo->ActorInfo->FloorZ = fh;
                                        SpawnInfo->Z = fh + SpawnInfo->ModelHeightOffset;
                                    }
                                    g_pDisplay->UpdatePlayerActor(SpawnInfo); // 0x004af76e
                                    goto LAB_004ca01c;
                            }
                            } else {
                            g_pEverQuest->dsp_chat((char*)g_pStringTable->getString(STR_NOTHING_HAPPENS, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                            goto LAB_004ca01c;
                            }
                    break;
                case 0x38:
                        ((EQPlayer*)currentEntity)->Heading = 0.0;
                        SpawnInfo->MovementSpeedHeading = 0.0;
                        if (((int)SpawnInfo->ActorInfo != 0) &&
                            (operationResult = (int)SpawnInfo->ActorInfo->Mount, operationResult != 0)) {
                            ((EQPlayer*)operationResult)->Heading = 0.0;
                            ((EQPlayer*)operationResult)->MovementSpeedHeading = 0.0;
                        }
                    break;
                case 0x4d:
                                eqspa_locate_corpse();
                    break;
                case 0x4a:
                                SpawnInfo->ChangeStance(0x73); // 0x0050be3c
                    break;
                case 0x3e:
                            strcpy(messageBuffer, g_pStringTable->getString(STR_NOT_HOLDING_ITEM, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
                            {
                            EQ_Item** pHeld = Inventory;
                            if ((int)pHeld > 0) { if (*pHeld == 0) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); break; } } else { if (*pHeld == 0) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); break; } } // 0x005380fd



                            g_pEverQuest->dsp_chat((char*)((int)"-------------------")); // 0x005380fd; 0x006071ac
                            Item = (int)*pHeld;
                            }
                            if (((EQ_Item*)Item)->Type == 0) {
                                g_pEverQuest->dsp_chat(((EQ_Item*)Item)->Name); // 0x005380fd
                                g_pEverQuest->dsp_chat((char*)((int)"-------------------")); // 0x005380fd; 0x006071ac
                                operationResult = g_pSelf->SkillUsed(((EQ_Equipment*)Item)->Skill); // 0x0050ba7e
                                unsigned short cs = (unsigned short)(unsigned char)operationResult;
                                if (cs != 0x1c) {
                                    value = 0; unusedValue = 0;
                                    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_SKILL_ITEM), (char*)(g_pStringTable->getString(SkillDict[(short)cs]->nName, 0)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x007f9490; 0x00550efe
                                    g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); // 0x005380fd
                                }
                                if (0 < ((EQ_Equipment*)Item)->Damage) {
                                    if (((EQ_Equipment*)Item)->ArmorClass != 0) {
                                        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_DMG_AC_IDENTIFY), (char*)(_itoa((int)((EQ_Equipment*)Item)->Damage, (char*)((int)&g_0x00806154), 10)), (char*)(_itoa((int)((EQ_Equipment*)Item)->ArmorClass, (char*)((int)&g_0x008060d4), 10)), 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                                    } else {
                                        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_DMG_IDENTIFY), (char*)(_itoa((int)((EQ_Equipment*)Item)->Damage, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                                    }
                                } else {
                                    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_AC_IDENTIFY), (char*)(_itoa((int)((EQ_Equipment*)Item)->ArmorClass, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                                }
                                g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); // 0x005380fd
                                value = 0;
                                strcpy(messageBuffer, (char*)&g_0x0062ffe0);  // 0x005c63c0
                                if ((char)((EQ_Equipment*)Item)->Strength != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_STR), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->Strength, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if ((char)((EQ_Equipment*)Item)->Dexterity != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_DEX), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->Dexterity, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if ((char)((EQ_Equipment*)Item)->Stamina != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_STA), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->Stamina, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->Charisma != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_CHA), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->Charisma, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->Wisdom != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_WIS), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->Wisdom, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->Intelligence != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_INT), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->Intelligence, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->Agility != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_AGI), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->Agility, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if (((EQ_Equipment*)Item)->Health != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_HP), (char*)(_itoa((int)((EQ_Equipment*)Item)->Health, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if (((EQ_Equipment*)Item)->Mana != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_MANA), (char*)(_itoa((int)((EQ_Equipment*)Item)->Mana, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->SaveFire != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_SV_FIRE), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->SaveFire, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->SaveDisease != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_SV_DISEASE), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->SaveDisease, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->SaveCold != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_SV_COLD), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->SaveCold, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); value=0; strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->SaveMagic != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_SV_MAGIC), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->SaveMagic, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); value=value+1; strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (value >= 4) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c63c0; 0x005380fd
                                if ((char)((EQ_Equipment*)Item)->SavePoison != 0) { build_token_string_PARAM((char*)(spellCheckBuf.tempBuffer), (int)(STR_SV_POISON), (char*)(_itoa((int)(char)(char)((EQ_Equipment*)Item)->SavePoison, (char*)((int)&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0); strcat(messageBuffer,spellCheckBuf.tempBuffer); }  // 0x005c63d0; 0x005d65ab
                                if (strlen(messageBuffer) > 0) { g_pEverQuest->dsp_chat((char*)((int)messageBuffer)); strcpy(messageBuffer,(char*)&g_0x0062ffe0); }  // 0x005c69d0; 0x005c63c0; 0x005380fd
                                g_pEverQuest->dsp_chat((char*)((int)"-------------------")); // 0x005380fd; 0x006071ac
                            } else {
                                g_pEverQuest->dsp_chat((char*)((int)"-------------------")); // 0x005380fd; 0x006071ac
                            }
                    break;
                case 0x3d:
                        strcpy(messageBuffer, "You are not holding an item!");  // 0x005c63c0; 0x0060718c
                        if (Inventory[0] != 0) {
                            {
                            char* itemName = Inventory[0]->LoreName;
                            char nameChar = *itemName;
                            if (((nameChar == '~') || (nameChar == '*')) ||
                                (((nameChar == '#') || (nameChar == '&')) || (nameChar == '!'))) {
                                itemName = Inventory[0]->LoreName + 1;
                                if (((*itemName == '~') || (*itemName == '*')) ||
                                    (((*itemName == '#') || (*itemName == '&')) || (nameChar == '!'))) {
                                    sprintf(messageBuffer, (const char*)((int)"Item Lore: %s."), Inventory[0]->LoreName + 2);  // 0x005c5f6c; 0x0060717c
                                    goto LAB_itemdone;
                                }
                            }
                            sprintf(messageBuffer, (const char*)((int)"Item Lore: %s."), itemName);  // 0x005c5f6c; 0x0060717c
LAB_itemdone:
                            Item = (int)Inventory[0];
                            if ((int)itemName > 0) {
                            if (((EQ_Item*)Item)->Type == 2) {
                                value = 0; unusedValue = 0;
                                build_token_string_PARAM((char*)(messageBuffer1), (int)(STR_THIS_ITEM_APPEARS_TO_BE_WRITTEN), (char*)g_pEverQuest->GetLangDesc((short)(char)((EQ_Note*)Item)->Language), 0, 0, 0, 0, 0, 0, 0, 0); // 0x0052d997
                                g_pEverQuest->dsp_chat((char*)((int)messageBuffer1)); // 0x005380fd
                            }
                            } else {
                            if (((EQ_Item*)Item)->Type == 2) {
                                value = 0; unusedValue = 0;
                                build_token_string_PARAM((char*)(messageBuffer1), (int)(STR_THIS_ITEM_APPEARS_TO_BE_WRITTEN), (char*)g_pEverQuest->GetLangDesc((short)(char)((EQ_Note*)Item)->Language), 0, 0, 0, 0, 0, 0, 0, 0); // 0x0052d997
                                g_pEverQuest->dsp_chat((char*)((int)messageBuffer1)); // 0x005380fd
                            }
                            }
                            }
LAB_004c9c3e:
                            g_pEverQuest->dsp_chat(messageBuffer, 0x108, 1); // 0x00537f99
                        }
                    break;
                case 0x51:
                        if (((char)((EQPlayer*)currentEntity)->Type != 0) || (existingEffect_ == 0)) goto LAB_004ca73f;
                        if ((g_pTarget != 0) && (g_pTarget->Type >= 2)) {
                            pkt.id = g_pTarget->SpawnId;
                            pkt.zoneid = ZONEID;
                            pkt.x = g_pTarget->Y;   // the wire x is EQPlayer::Y
                            pkt.y = g_pTarget->X;
                            pkt.z = g_pTarget->Z;
                            strcpy(pkt.caster, Name);  // 0x005c63c0
                            pkt.percentback = spellEffectModifiedValue;
                            pkt.spellnum = currentSpellId;
                            strcpy(pkt.corpsename, g_pTarget->Name);  // 0x005c63c0
                            pkt.name[0] = 0;
                            pkt.consent = 0;
                            pkt.explost = 0;
                            send_message((int)&g_world, OP_RezzRequest, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
                        }
                    break;
                case 0x23:
                case 0x24:
                case 0x74:
LAB_004c9d47:
                        if ((spellEffectModifiedValue < 0) &&
                            (buff = GetPCSpellAffect((char)spellInfo->Attrib[spellEffectCounter], (short*)(0)), buff != 0)) {
                            operationResult = (int)buff->SpellId;
                            EQ_Spell* cs2;
                            if ((operationResult < 0) || (operationResult >= 4000)) cs2 = g_pSpellManager->DefaultSpell;
                            else cs2 = g_pSpellManager->Spells[operationResult];
                            if (cs2 != 0) {
                                spellEffectResult = CalcAffectChange(cs2, (unsigned char)buff->CasterLevel, spellEffectCounter, 0);
                                if (((short)((short)spellEffectResult + (short)spellEffectModifiedValue) < 7) &&
                                    (buff->Counters = buff->Counters + (short)spellEffectModifiedValue, buff->Counters < 1)) {
LAB_004c9dbb:
                                    RemovePCAffect((int)(buff));
                                }
                            } else {
                                EQTRACE((int)"temp_spell is NULL!!\n");   // 0x00402314; 0x00607164
                            }
                        }
                    break;
                case 0x53:
                case 0x58:
                case 0x91:
LAB_004c9dd8:
                    operationResult = RandNbr();
                    operationResult = operationResult % 100 + 1;
                    if (((char)spellInfo->Attrib[spellEffectCounter] == 'S') || ((char)spellInfo->Attrib[spellEffectCounter] == -0x6f)) operationResult = 0;
                    if (operationResult != 1) {
                        if (((SpawnInfo->Type != 0) || (existingEffect_ == 0)) ||
                            (((currentSpellId == 0x9fe || (currentSpellId == 0xcac)) &&
                              (operationResult = ((EQ_PC*)(existingEffect_))->IsAGroupMember(((EQPlayer*)casterEntity)->Name), operationResult == 0)))) goto LAB_004ca73f;
                        if (strlen(spellInfo->Extra) > 0) {  // 0x005c69d0; Target
                            targetEntityPointer->ActorInfo->AttachedEntity = (EQPlayer*)(0);
                            existingEffect_->VehicleName[0] = 0;
                            sb = spellInfo;
                            ZoneEnterY = targetEntityPointer->Y = (float)sb->Base[0]; // Base[0]
                            ZoneEnterX = targetEntityPointer->X = (float)sb->Base[1];
                            ZoneEnterZ = targetEntityPointer->Z = (float)sb->Base[2];
                            ZoneEnterHeading = targetEntityPointer->Heading = (float)sb->Base[3];
                            isGroupSpell = g_pEQWorldData->GetIndexFromZoneName(spellInfo->Extra); // 0x00523fa4
                            if (((((((currentSpellId == 0x9fe) || (currentSpellId == 0x61f)) || (currentSpellId == 0x65a)) ||
                                   ((currentSpellId == 0x65b || (currentSpellId == 0x65c)))) || (currentSpellId == 0xad3)) ||
                                 (((currentSpellId == 0x61e || (currentSpellId == 0x887)) ||
                                   ((currentSpellId == 0x888 || ((currentSpellId == 0xcac || (currentSpellId == 0xc01)))))))) &&
                                (operationResult = _stricmp(spellInfo->Extra, "same"), operationResult == 0)) {  // 0x005ca3d0; 0x0060715c
                                isGroupSpell = g_pCharInfo->ZoneId;
                                targetEntityPointer->Y = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
                                ZoneEnterY = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
                                targetEntityPointer->X = g_ZoneInfo.SafeCoordsX;   // 0x00798970
                                ZoneEnterX = g_ZoneInfo.SafeCoordsX;   // 0x00798970
                                targetEntityPointer->Z = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
                                ZoneEnterZ = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
                                targetEntityPointer->Heading = 0.0;
                                ZoneEnterHeading = 0.0f;
                                g_pEverQuest->MoveToZone(isGroupSpell, "portal spell", 0, '\a'); // 0x00546081; 0x0060714c
                            }
                            targetEntityPointer->PlaySoundA(0x89); // 0x0050c23e
                            if (ZONEID != isGroupSpell) {
LAB_004c8bf3_a:
                                g_pEverQuest->MoveToZone(isGroupSpell, "portal spell", 0, '\a'); // 0x00546081; 0x0060714c
                                goto LAB_004ca01c;
                            } else {
                                if (currentSpellId != 0x5c4) {
LAB_004c9fcc:
                                    float fh = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, char))&CDisplay::GetPlayerFloorHeight)((int)targetEntityPointer, targetEntityPointer->Y, targetEntityPointer->X, targetEntityPointer->Z, 1);   // 0x004b3a84 (re-typed: the caller's types kept)
                                    if (fh != -1e+27f) {
                                        targetEntityPointer->ActorInfo->FloorZ = fh;
                                        targetEntityPointer->Z = fh + targetEntityPointer->ModelHeightOffset;
                                    }
                                }
LAB_004ca011:
                                g_pDisplay->UpdatePlayerActor(targetEntityPointer); // 0x004af76e
                            }
                        }
                    }
                    break;
                case 0x44:
                    operationResult = 0;
                    break;
                case 0x5b:
                    spellEffectResult = 0;
                    break;
                }
            }
LAB_004ca01c: ;
        }
    } else {
        _GAMEBUFFINFO* buffSlot;
        float playerEntity;
        int outIdx;
        int durMs;
        ((int)IsSpellAffectingPC(currentSpellId));   // 0x004c70e7
        buffSlot = (_GAMEBUFFINFO*)FindAffectSlot(currentSpellId, (void*)(casterEntity), &outIdx, 0);
        if (buffSlot != 0) {
            buffSlot->Counters = 0;
            playerEntity = 1.0f;
            SetBuffSourceID((unsigned char)outIdx, ((EQPlayer*)casterEntity)->SpawnId);   // 0x004c46bb
            if (((spellInfo->TargetType == 0xd) || (spellInfo->TargetType == 0x14)) &&
                (casterEntity == (int)SpawnInfo)) { buffSlot->BuffType = 4; buffSlot->Modifier = 10; buffSlot->SpellId = currentSpellId; buffSlot->CasterLevel = characterLevel; buffSlot->Ticks = durationValue; }
            else { buffSlot->BuffType = 2; buffSlot->Modifier = 10; buffSlot->SpellId = currentSpellId; buffSlot->CasterLevel = characterLevel; buffSlot->Ticks = durationValue; }
            effectIndex = 0;
            buffSlot->Activated = (char)spellInfo->Activated; // Activated
            for (; effectIndex < 0xc; effectIndex = effectIndex + 1) {
                if (SpawnInfo == 0) goto LAB_004ca73f;
                operationResult = IsSpellEffectValid(spellInfo, effectIndex);
 // g_0x004c6290
                if (operationResult != 0) {
                    spellEffectResult = CalcAffectChange(spellInfo, characterLevel, effectIndex, 0);
                    spellEffectModifiedValue = (short)spellEffectResult;
                    if (((char)((EQPlayer*)casterEntity)->Class == CLASS_BARD) &&
                        (spellInfo->Attrib[effectIndex] != 0x3a) &&
                        ((operationResult = hit->base_damage, 0 < operationResult && (operationResult < 0x28)))) {
                        playerEntity = (float)operationResult * 0.1f;
                        spellEffectModifiedValue = (short)(int)((float)spellEffectModifiedValue * playerEntity);
                    }
                    {
                    unsigned char effectType2 = spellInfo->Attrib[effectIndex];
                    switch (effectType2) {
                    case 0x16:
                        if ((int)SpawnInfo == casterEntity) goto LAB_004ca73f;
                        SpawnInfo->HandoverControlToZoneserver(1, ((EQPlayer*)casterEntity)->SpawnId); // 0x0050b783
                        goto LAB_004ca5a3;
                    case 0xd:
                        g_pDisplay->UpdatePlayerVisibility(SpawnInfo); // 0x004af894
                        break;
                    case 3:
                        if ((short)TotalSpellAffects(0x63, 1, (short*)(0)) == 0) {
                            if (*(float*)&playerEntity > 1.0f) buffSlot->Modifier = *(char*)&hit->base_damage;
                            (this->*(void (EQ_Character::*)(int))&EQ_Character::eqspa_movement_rate)((short)TotalSpellAffects(3, 1, (short*)(0)));   // 0x004caaba (re-typed: the caller's types kept)
                        }
                        break;
                    case 0x17:
                        SpawnInfo->HandoverControlToZoneserver(2, ((EQPlayer*)casterEntity)->SpawnId); // 0x0050b783
                        break;
                    case 0x14:
                    case 0x22:
                        SpawnInfo->ActorInfo->IsBlind = 1;
                        break;
                    case 0x1f:
                        durMs = durationValue * 6000;
                        operationResult = (this->*uMez.m)((int)spellInfo->Max[0], casterEntity, (int)spellInfo);   // 0x005586ed
                        if (operationResult != 0) {
                            if ((((EQPlayer*)casterEntity)->Type == 0) &&
                                (charInfo = ((EQPlayer*)casterEntity)->CharInfo, charInfo != 0)) {
                                if (operationResult == 1) token_string_to_client(charInfo, (int)(STR_CANNOT_MEZ), (int)(0x121), (short)(0));
                                else token_string_to_client(charInfo, (int)(STR_CANNOT_MEZ_WITH_SPELL), (int)(0x121), (short)(0));
                            }
                        } else { StunMe(durMs); }
                        break;
                    case 0xc:
                    case 0x1c:
                    case 0x1d:
                        UpdateMyVisibleStatus();
                        break;
                    case 0x39:
                        eqspa_levitation();   // 0x004cac0d
                        break;
                    case 0x41:
                        Innates[6] = 0;
                        break;
                    case 0x42:
                        Innates[13] = 0;
                        break;
                    case 0x49:
                        if (g_pTarget == 0) {
                            token_string_to_client(this, (int)(STR_SPELL_NEED_TAR), (int)(0x121), (short)(0));
                            buffSlot->SpellId = (short)0xffff;
                            buffSlot->BuffType = 0; buffSlot->CasterLevel = 0; buffSlot->Ticks = 0;
                            buffSlot->Modifier = 0; buffSlot->Counters = 0;
                            goto LAB_004ca73f;
                        }
                        g_pDisplay->SetViewActorByName(g_pTarget->Name); // 0x004b3527
                        break;
                    case 0x40:
                        if (SpawnInfo->StandingState == 0x64) { EQTRACE((int)"total_duration = %d, stun_duration = %d\n", (int)durationValue, 0x1d4c); SpawnInfo->MovementSpeedHeading = 32.0f; }   // 0x00402314; 0x00607120
                        break;
                    case 0x3a:
                        operationResult = eqspa_change_form(spellInfo, currentSpellId, spellEffectModifiedValue, buffSlot);
                        if (operationResult == 0) goto LAB_004ca73f;
                        break;
                    case 0x4d:
                        eqspa_locate_corpse();
                        break;
                    default:
                        if (*(float*)&playerEntity > 1.0f) buffSlot->Modifier = *(char*)&hit->base_damage;
                        break;
                    case 0x23:
                    case 0x24:
                    case 0x74:
                        (*(int*)&calculatedFloatValue) = spellEffectModifiedValue;
                        if (0 < spellEffectModifiedValue) {
                            buffSlot->Counters = (short)(*(int*)&calculatedFloatValue);
                            break;
                        }
                        if (((spellEffectModifiedValue < 0) &&
                             (operationResult = RandNbr(), operationResult % 100 + 1 <= 0xa)) &&
                            (buff = GetPCSpellAffect(spellInfo->Attrib[effectIndex], (short*)(0)), buff != 0)) {
                            operationResult = (int)buff->SpellId;
                            if ((operationResult < 0) || (operationResult >= 4000)) existingSpell = g_pSpellManager->DefaultSpell;
                            else existingSpell = g_pSpellManager->Spells[operationResult];
                            if (existingSpell != 0) {
                                short sr = CalcAffectChange(existingSpell, (unsigned char)buff->CasterLevel, effectIndex, 0);
                                if (((0 < sr) &&
                                     ((short)(sr + (short)spellEffectModifiedValue) < 7)) &&
                                    (buff->Counters = buff->Counters + (short)spellEffectModifiedValue, buff->Counters < 1)) {
                                    RemovePCAffect((int)(buff));
                                    if ((SpawnInfo != 0) && (SpawnInfo->Type == 0)) {
                                        token_string_to_client(this, (int)(STR_YOUR_AFFLICTION_HAS_BEEN_CURED_BY), (int)(0x111), (short)(0));
                                    }
                                }
                            } else {
                                EQTRACE((int)"temp_spell is NULL!!\n");   // 0x00402314; 0x00607164
                            }
                        }
                        break;
                    case 0x63:
                        (*(int*)&calculatedFloatValue) = spellEffectModifiedValue;
                        if ((int)((EQPlayer*)casterEntity)->CharInfo != 0) {
                            SetLocalVar("POP_AA_EnhancedRootOnMe", ((EQPlayer*)casterEntity)->CharInfo->GetAbility(0xbe));   // 0x00607108
                            (*(int*)&calculatedFloatValue) = spellEffectModifiedValue;
                        }
                        this->eqspa_movement_rate(*(int*)&calculatedFloatValue);   // 0x004caaba
                        goto LAB_004ca5a3;
                    case 0x57:
                        g_pDisplay->SetViewAngle((short)spellEffectModifiedValue); // 0x004acaa6
                        break;
                    case 0x37:
                    case 0x4e:
                        (*(int*)&calculatedFloatValue) = spellEffectModifiedValue;
                        buffSlot->Counters = (short)(*(int*)&calculatedFloatValue);
                        break;
                    }
LAB_004ca5a3: ;
                    }
                }
            }
            if (((g_bNewUI == 0) && (g_pEQMain != 0)) && (g_0x00798734 == 0)) {
                g_0x00798734 = 1;
                if ((g_pEQMain->CurrentScreen >= 0) && (g_pEQMain->CurrentScreen <= 3)) {
                    g_pEQMain->Deactivate();   // vtable[2]
                    g_pEQMain->Activate();   // vtable[1]
                }
            }
        }
    }
    if ((spellInfo->PushBack != 0.0f) || (spellInfo->PushUp != 0.0f)) { // PushBack, PushUp
        if ((int)SpawnInfo->ActorInfo->Mount != 0) {
            SpawnInfo->ActorInfo->Mount->MovementSpeedY = (float)(t3dFloatFastCosine(hit->hit_heading) * spellInfo->PushBack + SpawnInfo->ActorInfo->Mount->MovementSpeedY);   // 0x007f9990
            SpawnInfo->ActorInfo->Mount->MovementSpeedX = (float)(t3dFloatFastSine(hit->hit_heading) * spellInfo->PushBack + SpawnInfo->ActorInfo->Mount->MovementSpeedX);   // 0x007f9994
            Item = (int)SpawnInfo->ActorInfo->Mount;
        } else {
            SpawnInfo->MovementSpeedY = (float)(t3dFloatFastCosine(hit->hit_heading) * spellInfo->PushBack + SpawnInfo->MovementSpeedY);   // 0x007f9990
            Item = (int)SpawnInfo;
            ((EQPlayer*)Item)->MovementSpeedX = (float)(t3dFloatFastSine(hit->hit_heading) * spellInfo->PushBack + ((EQPlayer*)Item)->MovementSpeedX);   // 0x007f9994; Item: the spawn (SpawnInfo)
            Item = (int)SpawnInfo;
        }
        ((EQPlayer*)Item)->MovementSpeedZ = spellInfo->PushUp + ((EQPlayer*)Item)->MovementSpeedZ;   // Item: the mount or the spawn
        if ((SpawnInfo == g_pSelf) && (g_pSelf != g_pControlledPlayer)) g_SelfPositionChanged = 1;   // 0x00799775
        else if (SpawnInfo == g_pControlledPlayer) g_ControlledPositionChanged = 1;   // 0x00799774
    }
LAB_004ca717:
LAB_004ca73f:
    return;
}
