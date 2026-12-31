#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007ce458[];   // container of the data around 0x007ce458
#include <time.h>  // time (the real C runtime header)
extern const float g_0x005e8700;   // 0x005e8700 .rdata 39.99f (const; shared with DoAttack 0x0050a0f8; defined in EQ_Character_data.cpp)
extern int g_0x006ec740; // pk_server_ptr
extern "C" int g_0x007d0254; // counter; C, decided for this address
// 0x004c483b EQ_Character_CastSpell
// member function, ECX=this (ESI), RET 0x10 cleans 4 stack args. Returns AL (char).

extern "C" unsigned char g_0x008092d8;   // is_new_ui (byte)
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World object
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" int g_0x007d0258;   // counter

// free / cdecl callees
extern "C" bool IsValidSpellIndex(int idx);                    // 0x004d79ea; IsValidSpellIndex (cdecl)
extern "C" void send_message(int world, int op, void* buf, int len, int flag); // 0x0054e51a; send_message (cdecl)
int __cdecl CastRay(EQPlayer* sourceEntity, float targetY, float targetX, float targetZ);   // definer's C++ declaration; 0x004f20db
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (cdecl) -- own pick-any copy


#include "StringTable.h"
#include "EQ_Main.h"

#include "CEverQuest.h"
extern "C" char CEverQuest_IsOkToTransact();   // the definer's declaration (_CEverQuest_IsOkToTransact, 0x0054825c CEverQuest_IsOkToTransact, a C name)

#include "EQ_Character.h"
char __stdcall EQ_Character_LaunchSpell(int a, int b, int c);   // the definer's declaration (?EQ_Character_LaunchSpell@@YGDHHH@Z, 0x004c62b8)
#include "EQMisc.h"   // token_string_to_client 0x004ef3bd
#include "EQPMInfo.h"
#include "Packets.h"   // spawnAppearance 0x40F5, castspellmsg 0x417E (out)
// 0x004c483b

char EQ_Character::CastSpell(int spellGemNumber, int spellId, void** itemPtr, short itemSlot)
{
    EQ_Character* T = this;
    char msgbuf[512];
    spawnAppearance ap;   // message 0x40F5: the caster's visibility (appearance type 3)
    EQ_Equipment* focusRangeResult;
    EQPlayer* casterSaved;
    char cp[12];
    short spellPacked;
    EQ_Spell* spellData;
    float frange;
    int actor;
    EQPMInfo* s84;
    float heightDiff;
    int totalCast;
    int aaMod;
    int focusTime;
    unsigned char tt;
    int tt2;
    int idx;
    int strId;
    char* affp;
    short castingId;
    EQ_Equipment* it0;
    EQ_Item* itB;

    focusRangeResult = 0;
    actor = (int)(T)->SpawnInfo;
    if (actor == 0 || (int)((EQPlayer*)actor)->ActorInfo == 0) return 0;
    if (itemPtr == 0) (*(int*)(cp + 8)) = 0; else (*(int*)(cp + 8)) = *(int*)itemPtr;

    if (g_bNewUI != 0) {
        union { char (__cdecl* f)(); char (CEverQuest::*m)(); } uOk;   // 0x0054825c: the definer's C function, called with the CEverQuest pointer in ECX as before (the reverse union)
        uOk.f = &CEverQuest_IsOkToTransact;   // 0x0054825c
        if ((g_pEverQuest->*uOk.m)() != 0) goto L48d6;
        goto L4889;
    }
    if (g_pEQMain == 0) goto L48d6;
    if (g_pEQMain->CanTransact() != 0) goto L48d6; // 0x004930b5
    if ((char)(T)->Class == CLASS_BARD) goto L48d6;
L4889:
    if (itemPtr != 0) return 0;
    g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_TOO_DISTRACTED, 0)), 0x121, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    return 0;

L48d6:
    actor = (int)(T)->SpawnInfo;
    if (actor != 0 && (char)((EQPlayer*)actor)->StandingState != 0x64) {
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_MUST_BE_STANDING_TO_CAST, 0)), 0x121, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        actor = (int)(T)->SpawnInfo;
        if ((char)((EQPlayer*)actor)->StandingState != 0x66) return 0;
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_NOT_IN_CONTROL, 0)), 0x121, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return 0;
    }

    if ((short)TotalSpellAffects(0x28, 1, (short*)(0)) > 0) {
        token_string_to_client(this, (int)(STR_YOU_CANT_CAST_SPELLS_WHILE_INVULNERABLE), (int)(0x121), (short)(0));
        return 0;
    }
    actor = (int)(T)->SpawnInfo;
    if (actor != 0 && ((EQPlayer*)actor)->Type == 0 && (char)(T)->StunnedState == 1) {
        token_string_to_client(this, (int)(STR_YOU_CANT_CAST_SPELLS_WHILE_STUNNED), (int)(0x121), (short)(0));
        goto L48b1;
    }
    RemovePCAffect(((int)GetPCSpellAffect(0x5e, (short*)(0))));
    RemovePCAffect(((int)GetPCSpellAffect(0xc, (short*)(0))));
    RemovePCAffect(((int)GetPCSpellAffect(0x1c, (short*)(0))));
    RemovePCAffect(((int)GetPCSpellAffect(0x1d, (short*)(0))));
    actor = (int)(T)->SpawnInfo;
    if (((EQPlayer*)actor)->VisibilityState == 0) goto L4b00;
    ((EQPlayer*)actor)->VisibilityState = 0;
    actor = (int)(T)->SpawnInfo;
    ap.spawn_id = (short)((EQPlayer*)actor)->SpawnId;
    ap.type = 3;
    ap.value = (unsigned char)(char)((EQPlayer*)actor)->VisibilityState;

    {
    short w2;
    g_pCharInfo->RemovePCAffect((int)(g_pCharInfo->GetPCSpellAffect(0xc, (short*)((int*)&w2)))); // 0x004cb0d4 ; 0x004c69fe
    if (w2 != -1) g_pCharInfo->NotifyPCAffectChange(w2, 1); // 0x004c09b6
    g_pCharInfo->RemovePCAffect((int)(g_pCharInfo->GetPCSpellAffect(0x5e, (short*)((int*)&w2)))); // 0x004cb0d4 ; 0x004c69fe
    if (w2 != -1) g_pCharInfo->NotifyPCAffectChange(w2, 1); // 0x004c09b6
    g_pCharInfo->RemovePCAffect((int)(g_pCharInfo->GetPCSpellAffect(0x1c, (short*)((int*)&w2)))); // 0x004cb0d4 ; 0x004c69fe
    if (w2 != -1) g_pCharInfo->NotifyPCAffectChange(w2, 1); // 0x004c09b6
    g_pCharInfo->RemovePCAffect((int)(g_pCharInfo->GetPCSpellAffect(0x1d, (short*)((int*)&w2)))); // 0x004cb0d4 ; 0x004c69fe
    if (w2 != -1) g_pCharInfo->NotifyPCAffectChange(w2, 1); // 0x004c09b6
    }

    send_message((int)&g_world, OP_SpawnAppearance, &ap, sizeof(ap), 1);   // 0x0054e51a
    g_pDisplay->UpdatePlayerVisibility((T)->SpawnInfo); // 0x004af894

L4b00:
    g_pEverQuest->CancelSneakHide(); // 0x00537dc9
    itB = (EQ_Item*)(*(int*)(cp + 8));
    if (itB != 0) {
    T->Unknown0CFC = 0;
    if (itB->Type != 0) return 0;
    if (((EQ_Equipment*)*(int*)(cp + 8))->Skill == 0x14) return 0;
    castingId = T->SpawnInfo->ActorInfo->CastingSpellId;
    if (castingId == -1) goto L4baf;
    if (IsValidSpellIndex((int)castingId) == 0) return 0;   // 0x004d79ea
    idx = (int)(T)->SpawnInfo->ActorInfo->CastingSpellId;
    if (idx < 0 || idx >= 0xfa0)
        spellData = g_pSpellManager->DefaultSpell;
    else
        spellData = g_pSpellManager->Spells[idx];
    if (BardCastBard(spellData, T->Class) == 0) return 0;

L4baf:
    {
    int* ip = (int*)(cp + 8);
    it0 = (EQ_Equipment*)ip[0];
    if ((char)(T)->SpawnInfo->Type != 0) goto L4c2e;
    switch (it0->EffectTypeEx) {
    default:
        goto L4c2e;
    case 5:
        if (((EQ_PC*)this)->can_use_item(it0) != 0) goto L4c12; // 0x004bb8e8
        token_string_to_client(this, (int)(STR_CANNOT_USE_ITEM), (int)(0xd), (short)(0));
        goto L48b1;
    case 4:
    {
        int found = 0;
        int i;
        EQ_Item** eq = &T->Inventory[1];
        for (i = 0x15; i != 0; i--) {
            if ((int)it0 == (int)*eq) found = 1;
            eq++;
        }
        if (found == 0) {
            token_string_to_client(this, (int)(STR_MUST_EQUIP_ITEM), (int)(0xd), (short)(0));
            goto L48b1;
        }
    }
    }

L4c12:
    if (it0->CastingLevelEx > T->Level) {
        token_string_to_client(this, (int)(STR_ITEMS_INSUFFICIENT_LEVEL), (int)(0xd), (short)(0));
        goto L48b1;
    }

L4c2e:
    if (it0->EffectBuffType < 2) return 0;
    }
    {
    short* sidp = &((EQ_Equipment*)*(int*)(cp + 8))->SpellId;
    if (IsValidSpellIndex((int)*sidp) == 0) return 0;   // 0x004d79ea
    short castingId = *sidp;
    idx = (int)*sidp;
    if (idx < 0 || idx >= 0xfa0)
        spellData = g_pSpellManager->DefaultSpell;
    else
        spellData = g_pSpellManager->Spells[idx];
    if (spellData == 0) return 0;
    spellPacked = castingId;
    }
    if (((EQ_Equipment*)*(int*)(cp + 8))->StackCount > 0) goto L4d90;
    token_string_to_client(this, (int)(STR_ITEM_OUT_OF_CHARGES), (int)(0x111), (short)(0));
    goto L48b1;
    }

L4cb2:
    actor = (int)(T)->SpawnInfo;
    s84 = ((EQPlayer*)actor)->ActorInfo;
    if (s84->CastingSpellId != -1 && (char)(T)->Class != CLASS_BARD) {
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_ALREADY_CASTING, 0)), 0x121, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return 0;
    }
    if ((unsigned char)spellGemNumber > 0x21) return 0;
    if ((unsigned char)spellGemNumber <= 7)
        spellPacked = T->MemorizedSpell[(unsigned char)spellGemNumber];
    else
        spellPacked = spellId;
    idx = spellPacked;
    if (idx < 0 || idx >= 0xfa0)
        spellData = g_pSpellManager->DefaultSpell;
    else
        spellData = g_pSpellManager->Spells[idx];
    if (spellData == 0) return 0;
    if ((unsigned char)spellGemNumber <= 7 &&
        spellData->ClassLevel[T->Class] > T->Level) {
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_ARE_NOT_HIGH_ENOUGH_LEVEL_TO_CAST, 0)), 0x121, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        return 0;
    }
    actor = (int)(T)->SpawnInfo;
    if (actor != 0) {
        if (((EQPlayer*)actor)->Type == 1) goto L4d90;
    }
    actor = (int)(T)->SpawnInfo;
    if (actor != 0u && (char)((EQPlayer*)actor)->Type == 0u)
        T->Unknown0CFC &= 0u;
L4d90:
    if ((spellPacked == 0x5de || spellPacked == 0xa9c) && this != 0) {
        if ((int)spellData->Base[0] + T->SpawnInfo->HpMax <= 0) {
            token_string_to_client(this, (int)(STR_SPELL_NO_HOLD), (int)(0x121), (short)(0));
            goto L48b1;
        }
        {
            unsigned int tnow = (unsigned int)time(0);  // 0x005c664d
            if (tnow - (unsigned int)((EQ_PC*)T)->Unknown1A3C >= 0x12c || (unsigned int)((EQ_PC*)T)->Unknown1A3C > tnow) {
                ((EQ_PC*)T)->Unknown1A3C = (int)tnow;
                goto L4dfc;
            }
            token_string_to_client(this, (int)(STR_SPELL_RECAST), (int)(0x121), (short)(0));
            goto L48b1;
        }
    }

L4dfc:
    tt = spellData->TargetType;
    if (tt == 5 || (tt > 6 && (tt <= 0x17 || (tt > 0x1a && (tt <= 0x1c || tt == 0x1e))))) {
        actor = (int)(T)->SpawnInfo;
        if (actor != 0 && g_pTarget != 0 && ((EQPlayer*)actor)->Type == 0 &&
            ((char)spellData->SpellType != 1 || spellData->SpellAffectIndex(0x1b) != 0) && // 0x004d79c8
            (g_pTarget == 0 ||
             CastRay((T)->SpawnInfo, g_pTarget->Y,   // 0x004f20db
                          g_pTarget->X, g_pTarget->Z) == 0)) {
            g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_CANT_SEE_TARGET, 0)), 0x121, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
            return 0;
        }
    }
    if (g_0x006ec740 == 4) {
        actor = (int)(T)->SpawnInfo;
        if (actor != 0 && ((EQPlayer*)actor)->Type == 0 && g_pTarget != 0 &&
            g_pTarget->Type == 0 && (char)spellData->SpellType == 1 &&
            (char)((EQPlayer*)actor)->IsGameMaster == 0 && (char)spellData->TargetType == 5 &&
            spellData->SpellAffectIndex(0x1b) == 0 && // 0x004d79c8
            g_pTarget->NotOnSameDeity(T->SpawnInfo, spellData) != 0) { // 0x005097d2
            token_string_to_client(this, (int)(STR_CANNOT_AFFECT_PC), (int)(0x121), (short)(0));
            goto L48b1;
        }
    }

    if (BardCastBard(spellData, T->Class) != 0) {
        if (T->StandingState == 0x73 || T->StandingState == 0x78) {
            token_string_to_client(this, (int)(STR_YOU_NEED_TO_AT_LEAST_BE), (int)(0x121), (short)(0));
            goto L48b1;
        }
    } else if (T->StandingState != 0x64) {
        token_string_to_client(this, (int)(STR_YOU_MUST_STAND_UPRIGHT_AND_STILL), (int)(0x121), (short)(0));
        goto L48b1;
    }

L4f4d:
    if (spellData->RecourseSpellId != 0 && (int)g_pTarget == (int)(T)->SpawnInfo) {
        token_string_to_client(this, (int)(STR_CANNOT_AFFECT_PC), (int)(0x121), (short)(0));
        goto L48b1;
    }
    casterSaved = T->SpawnInfo;
    if (casterSaved == 0) {
        EQTRACE((int)"my_player is NULL ( in CastSpell() )\n");   // 0x00402314; 0x00607060
        return 0;
    }
    if (T->Unknown0D14 != 1) {
        if ((*(int*)(cp + 8)) != 0) goto L4fc7;
    } else {
        if (((EQ_PC*)T)->Deity != DEITY_MNPC) goto L4fc7;
    }
    if ((short)Cur_Mana() < spellData->Mana) {
        token_string_to_client(this, (int)(STR_INSUFFICIENT_MANA), (int)(0x121), (short)(0));
        goto L48b1;
    }
L4fc7: ;

    tt2 = spellData->TargetType;
    if (tt2 <= 0xe) goto De;
    goto HIGH;
De:
    if (tt2 != 0xe) goto D5;
    goto L50ae;
D5:
    if (tt2 != 5) goto D6;
    goto L50ba;
D6:
    if (tt2 != 6) goto D7;
    goto L5032;
D7:
    if (tt2 != 7) goto D8;
    goto L500d;
D8:
    if (tt2 != 8) goto D9;
    goto L5141;
D9:
    if (tt2 > 8) goto Dd;
    goto L5537;
Dd:
    if (tt2 <= 0xd) goto L50ba;
    goto L5537;

L500d:
    if ((*(int*)(cp + 8)) != 0) return 0;
    if (T->Inventory[0] != 0) goto L5537;
    token_string_to_client(this, (int)(STR_YOU_MUST_HOLD_AN_ITEM_TO), (int)(0x121), (short)(0));
    goto L48b1;

L5032:
    if (spellData->SpellAffectIndex(0x5b) == 0) goto L5537; // 0x004d79c8
    actor = (int)(T)->SpawnInfo;
    if (actor == 0) return 0;
    if (((EQPlayer*)actor)->Type == 1) return 0;
    if (g_pTarget != 0 && g_pTarget->Type == 0) {
        EQ_Character* grp = g_pTarget->CharInfo;
        if ((char)((EQPlayer*)actor)->IsGameMaster != 0) goto L5537;
        if (grp == 0) goto L5537;
        if (((EQ_PC*)grp)->IsAGroupMember(T->Name) != 0) goto L5537; // 0x004ce9d6
    }
    token_string_to_client(this, (int)(STR_CORPSE_SUMMON_TAR), (int)(0x121), (short)(0));
    goto L48b1;

L50ae:
    g_pTarget = GetMyPetPlayer();   // 0x004c4601

L50ba:
    actor = (*(int*)(cp + 8));
    if (actor != 0 && ((EQ_Item*)actor)->Type == 0 && ((EQ_Equipment*)actor)->Skill == 0x15 &&
        ((EQ_Equipment*)actor)->EffectBuffType >= 2) {
        g_pTarget = (EQPlayer*)(int)g_pSelf;
        if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;
    }
    if (g_pTarget == 0) goto L5105;
    goto L5216;
L5105:
    token_string_to_client(this, (int)(STR_SPELL_NEED_TAR), (int)(0x121), (short)(0));
    goto L48b1;

HIGH:
    if (tt2 >= 0xf) goto H12;
    goto L5537;
H12:
    if (tt2 > 0x12) goto H14;
    goto L50ba;
H14:
    if (tt2 != 0x14) goto H14b;
    goto L50ba;
H14b:
    if (tt2 > 0x14) goto H17;
    goto L5537;
H17:
    if (tt2 > 0x17) goto H1b;
    goto L5141;
H1b:
    if (tt2 != 0x1b) goto H1c;
    goto L50ba;
H1c:
    if (tt2 != 0x1c) goto L5537;

L5141:
    if (g_pTarget == 0) { token_string_to_client(this, (int)(STR_SPELL_NEED_TAR), (int)(0x121), (short)(0)); goto L48b1; }
    actor = (int)(T)->SpawnInfo;
    if (actor != 0 && ((EQPlayer*)actor)->Type == 1) {
        frange = 1.2f * spellData->Range;
        if (spellPacked == 0x3d6) frange = 10000.0f;
    } else {
        idx = GetFocusRangeModifier(spellData, &focusRangeResult);   // 0x004c4105
        frange = (float)idx + spellData->Range;
        heightDiff = spellData->Range;
        heightDiff *= 5.0f;   // 0x005e84d8
        if (frange > heightDiff) frange = heightDiff;
    }
    actor = (int)(T)->SpawnInfo;
    heightDiff = (g_pTarget->Z - g_pTarget->ModelHeightOffset) -
                 (((EQPlayer*)actor)->Z - ((EQPlayer*)actor)->ModelHeightOffset);
    idx = (((heightDiff < 0.0f) ? -heightDiff : heightDiff) > g_0x005e8700);   // 0x005e6f4c
    if ((float)g_pDisplay->PlayerDistance(g_pTarget, casterSaved, 0.0f) > frange) goto L520f; // 0x004b1f80
    if (idx == 0) goto L5535;
L520f:
    token_string_to_client(this, (int)(STR_TARGET_OUT_OF_RANGE), (int)(0x121), (short)(0));
    goto L48b1;

L5216:
    actor = (int)(T)->SpawnInfo;
    if (actor != 0 && ((EQPlayer*)actor)->Type == 1) {
        frange = spellData->Range;
        frange *= 1.2f;   // 0x005e84e8
        if (frange < 500.0f) frange = 500.0f;   // 0x005e7370
        if (spellPacked == 0x3d6) frange = 10000.0f;
    } else {
        idx = GetFocusRangeModifier(spellData, &focusRangeResult);   // 0x004c4105
        frange = (float)idx + spellData->Range;
        heightDiff = spellData->Range;
        heightDiff *= 5.0f;   // 0x005e84d8
        if (frange > heightDiff) frange = heightDiff;
    }
    if ((float)g_pDisplay->PlayerDistance(g_pTarget, casterSaved, 0.0f) > frange) { // 0x004b1f80
        idx = 0;
        goto L52ad;
    }

    switch (spellData->TargetType) {
    case 0xb:
    case 0x16:
        if ((char)(T)->SpawnInfo->Type == 0) {
            idx = g_pTarget->BodyType;
            if (idx != BODYTYPE_ELEMENTAL && idx != 0x1b && idx != 8 && idx != BODYTYPE_SUMMONED_CREATURE) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_SUMMONED), (int)(0x121), (short)(0));
                goto L48b1;
            }
        }
        break;
    case 0xe:
        g_pTarget = GetMyPetPlayer();   // 0x004c4601
        if (g_pTarget == 0) {
            token_string_to_client(this, (int)(STR_THIS_SPELL_WILL_ONLY_WORK_ON), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 0xc:
        if (g_pTarget->IsFlyer() == 0) { // 0x0051f6cb
            token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_THINGS), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 0xa:
    case 0x15:
        if ((char)(T)->SpawnInfo->Type == 0) {
            idx = g_pTarget->BodyType;
            if (idx != BODYTYPE_UNDEAD && idx != 8 && idx != BODYTYPE_VAMPYRE) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_THE_UNDEAD), (int)(0x121), (short)(0));
                goto L48b1;
            }
        }
        break;
    case 0x10:
        if ((char)(T)->SpawnInfo->Type == 0 && g_pTarget->BodyType != BODYTYPE_PLANT) {
            token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_THE_PLANTS), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 0x11:
        if (g_pTarget->BodyType != 9) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            if ((char)(T)->SpawnInfo->Type != 0) return 0;
            token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_SPECIFIC_GIANTS), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 0x12:
        if (g_pTarget->BodyType != 0x1e) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            if ((char)(T)->SpawnInfo->Type != 0) return 0;
            token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_SPECIFIC_DRAGONS), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 0x13:
        if (g_pTarget->BodyType != 0xa) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            if ((char)(T)->SpawnInfo->Type != 0) return 0;
            token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_SPECIFIC_COLDAIN), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 0xf:
        if ((char)(T)->SpawnInfo->Type == 0 && (unsigned char)(char)g_pTarget->Type < 2) {
            token_string_to_client(this, (int)(STR_ONLY_ON_CORPSES), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 9:
    case 0x17:
        if ((char)(T)->SpawnInfo->Type == 0 && g_pTarget->BodyType != BODYTYPE_ANIMAL) {
            token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_ANIMALS), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 0x1b:
    case 0x1c:
        if ((char)(T)->SpawnInfo->Type == 0 && g_pTarget->BodyType != BODYTYPE_INSECT) {
            token_string_to_client(this, (int)(STR_THIS_SPELL_ONLY_WORKS_ON_INSECTS), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    case 0xd:
    case 0x14:
        if ((int)g_pTarget == (int)(T)->SpawnInfo) {
            token_string_to_client(this, (int)(STR_CANT_DRAIN_SELF), (int)(0x121), (short)(0));
            goto L48b1;
        }
        break;
    }

L5535:
    idx = 0;
    goto L5537;

L5537:
    if (T->Unknown0D14 != 1 && (*(int*)(cp + 8)) == 0 && passed_solo != 0 &&
        SpellFizzled(spellGemNumber, spellData) != 0)
        return 0;

    // L5561 - main cast
    s84 = (casterSaved)->ActorInfo;
    s84->CastingSpellCastTime = 0;
    s84 = (casterSaved)->ActorInfo;
    s84->CastingItemSlot = -1;
    if ((*(int*)(cp + 8)) == 0) goto L5561B;
    goto L5680;

L5561B:

    {
    EQ_Equipment* focusItem = 0;
    totalCast = spellData->CastTime;
    spellId = totalCast;
    aaMod = GetAACastingTimeModifier(spellData);
    focusTime = GetFocusCastingTimeModifier(spellData, &focusItem);   // 0x004c4071
    totalCast += focusTime + aaMod;
    if ((unsigned int)totalCast < ((unsigned int)spellId >> 1))
        totalCast = (int)((unsigned int)spellId >> 1);
    if (focusTime != 0 && focusItem != 0) {
        build_token_string_PARAM((char*)(msgbuf), (int)(STR_SHIMMERS_BRIEFLY), ((EQ_Item*)focusItem)->Name, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat((char*)((int)msgbuf), 0x108, 1); // 0x00537f99
    }
    }
    s84 = (casterSaved)->ActorInfo;
    s84->CastingTimeout = g_pDisplay->GameTimeMs + totalCast;
    s84 = (casterSaved)->ActorInfo;
    s84->CastingSpellId = spellPacked;
    s84 = (casterSaved)->ActorInfo;
    s84->CastingSpellGemNumber = (char)spellGemNumber;
    ((BeginCast_Struct*)(cp + 4))->spell_id = spellPacked;   // cp + 4: message 0x40A9's BeginCast_Struct for StartCasting (cp's +8 held the item pointer until here)
    (*(short*)((unsigned char*)&g_0x007ce458 + 0x2)) = spellData->SpellType;   // was g_0x007ce45a, left by address on purpose: written only (CastSpell stores the casting spell's SpellType, StopSpellCast and StartWorldDisplay reset it); nothing in our code reads it, so it has no name
    ((BeginCast_Struct*)(cp + 4))->caster_id = (short)(casterSaved)->SpawnId;
    ((BeginCast_Struct*)(cp + 4))->cast_time = totalCast;
    if (passed_solo != 0) goto Lsc;
    if (spellPacked != 0) { if (passed_tutorial == 0) goto L56a1; goto Lsc; }
    if (passed_tutorial == 0) goto L56a1;
Lsc:
    g_pEverQuest->StartCasting((BeginCast_Struct*)(cp + 4)); // 0x0052cbe7
    goto L56a1;

L5680:
    if (passed_solo == 0 && passed_tutorial == 0) goto L56a1;
    union { char (__stdcall* f)(int, int, int); void (EQ_Character::*m)(int, int, int); } u;   // 0x004c62b8: the definer's stdcall free function, called with this in ECX as before
    u.f = &::EQ_Character_LaunchSpell;   // 0x004c62b8
    (this->*u.m)(spellGemNumber, spellId, (int)itemPtr);

L56a1:
    actor = (int)(T)->SpawnInfo;
    if (actor != 0) {
        s84 = ((EQPlayer*)actor)->ActorInfo;
        s84->CastStartY = ((EQPlayer*)actor)->Y;
        actor = (int)(T)->SpawnInfo;
        s84 = ((EQPlayer*)actor)->ActorInfo;
        s84->CastStartX = ((EQPlayer*)actor)->X;
    }
    if (passed_solo != 0 || passed_tutorial != 0) goto L57f7;

    {
    castspellmsg& cast = *(castspellmsg*)cp;   // message 0x417E, built in cp (before this, cp holds the item pointer at +8 and StartCasting's record from +4)
    cast.which_slot = (unsigned char)(char)spellGemNumber; // packetGem
    cast.spell_nbr = spellPacked;
    cast.item_slot = itemSlot;   // the parameter only fills item_slot
    idx = spellPacked;
    if (idx < 0 || idx >= 0xfa0)
        cast.crc32 = g_pSpellManager->DefaultCrc;
    else
        cast.crc32 = g_pSpellManager->Crcs[idx];
    if (g_pTarget == 0)
        cast.target_id = 0;
    else
        cast.target_id = (short)g_pTarget->SpawnId;

    if ((unsigned char)spellGemNumber < 8) {
        s84 = T->SpawnInfo->ActorInfo;
        s84->RecastTimeout[(unsigned char)spellGemNumber] = g_pDisplay->GameTimeMs + 0x2710;
        s84 = T->SpawnInfo->ActorInfo;
        s84->FizzleTimeout = g_pDisplay->GameTimeMs + 0x2710;
    }
    if ((char)spellGemNumber == 9) {
        s84 = T->SpawnInfo->ActorInfo;
        s84->RecastTimeout[9] = g_pDisplay->GameTimeMs + 0x2710;
    }
    send_message((int)&g_world, OP_CastSpell, &cast, sizeof(cast), 1);   // 0x0054e51a
    }
    if (BardCastBard(spellData, T->Class) == 0) {
        g_WaitingForNPC++;
        g_WaitingForServerAck++;
    }

L57f7:
    return 1;

L52ad:
    token_string_to_client(this, (int)(STR_TARGET_OUT_OF_RANGE), (int)(0x121), (short)(idx));
    goto L48b1;

L48b1:
    return 0;
}
