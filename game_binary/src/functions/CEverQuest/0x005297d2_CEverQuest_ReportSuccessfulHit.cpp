#include "EQ_Main.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
#include "CSpellBookWnd.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen, memset (the real C runtime header)
#include <ctype.h>  // toupper (the real C runtime header)
#include <stdlib.h>  // _itoa (the real C runtime header)
extern int g_0x007f9488; // best guess: thegrey_ptr
// 0x005297d2 CEverQuest::ReportSuccessfulHit
// this in ECX; params [ebp+8]=hitData, [ebp+0xc]=showMessage, +1 unused (RET 0xc)
// Frame: __chkstk 0x13bc. callee-saved EBX/ESI/EDI. EBX zero-cache. EBP frame.
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

extern "C" {
    // globals
    // each "extern" below is defined in a data file:
    // CEverQuest_data.cpp (0x0078c47c 0x007f94cc 0x007f94e8 0x007f9510 0x007f9574 0x008092d8 0x0063d64c 0x007952fc), EQMisc_data.cpp (0x007f9490 0x007f94ec 0x00809478), EQ_Character_data.cpp (0x00805cb0)
#pragma bss_seg(".datz$007f9488")
int g_0x007f9488;   // 0x007f9488 zero-fill: placed by its section name
#pragma bss_seg()
// 0x007d01e8 / 0x007d020c / 0x007d0230 (the three /hitsmode sets' Mode ints) are defined in EQMisc_data.cpp with the other
// /hitsmode settings (were defined here until); declared below as their HitsMode sets.
    extern unsigned char g_0x008092d8;
    extern int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
    // string / data constants (named so the harness resolves the reloc)
    char g_0x005fc66c[];   // "%s"
    char g_0x0060449c[];   // "%s%s"
    char g_0x0062ffe0[];
    char g_0x00806154[];   // numbuffer1
    // callees

    void  HandleMyHitsMode(char*, char*, char*, char*, int);    // 0x00500f86; HandleMyHitsMode
    void  HandleOtherHitsMeMode(char*, char*, char*, char*, int);    // 0x00501077; HandleOtherHitsMeMode
    void  HandleOtherHitsOtherMode(char*, char*, char*, char*, int);    // 0x00501168; HandleOtherHitsOtherMode
    void  HandleMyMissesMode(char*, char*, char*, char*);         // 0x0050125b; HandleMyMissesMode
    void  HandleOtherMissesMeMode(char*, char*, char*, char*);         // 0x005012f8; HandleOtherMissesMeMode
    void  HandleOtherMissesOtherMode(char*, char*, char*, char*);         // 0x00501395; HandleOtherMissesOtherMode
    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

    bool  IsValidSpellIndex(int idx);                            // 0x004d79ea; IsValidSpellIndex
    void  orderedStringExpansion(char*, const char*, char**, int, int);   // 0x004f7ea2 (cdecl)
    void __cdecl send_message(int, int, void*, int, int);                                   // 0x0054e51a
}
#include "EQMisc.h"
void __cdecl do_say(EQPlayer* speaker, char* messageText);   // definer's C++ declaration; 0x004f8172
extern "C" char g_0x00806154[];

void __stdcall CEverQuest_SetDefaultDamageDescByRace(char* outputBuffer, short raceId, unsigned char unused);   // the definer's C++ declaration (?CEverQuest_SetDefaultDamageDescByRace@@YGXPADFE@Z, 0x0052948c; was extern C, the calls went through the stand-in member CEQ_RSH_v::CEverQuest_SetDefaultDamageDescByRace)
#define STRCPY_F strcpy  // 0x005c63c0
#define SPRINTF_F sprintf  // 0x005c5f6c

// thiscall helper structs
#include "StringTable.h"
#include "CEverQuest.h"
#define PRINT3(buf) (dsp_chat((buf), combatMessageTypeId, 1)) // 0x00537f99

// (the in-file wrapper STbl::g_0x00550efe -> ::g_0x00550efe((int)this, id, flag) was removed:
//  every call now goes to StringTable::getString 0x00550efe from StringTable.h)

#define STRINGTABLE g_pStringTable   // 0x007f9490
#define SELF ((int)g_pSelf)
#define EQTRACE1(s)    EQTRACE(s)   // 0x00402314
#define EQTRACE2(s, a) EQTRACE((s), (a))   // 0x00402314

// orig re-reads hitData->dmg from memory at every arm (cmp dword ptr [edi+8], 1)
#define dmg (hitData->damage)

// Each verb arm emits its OWN getString+strcpy; c2 tail-merges them into the two
// shared sites the original has (singular 0x529c13, plural 0x52a138).
#define VERB_S(id) { char* r_ = STRINGTABLE->getString((id), 0); STRCPY_F(attackTypeString, r_); /* 0x00550efe */ \
                     if (isSourcePlayerFlag != 0 && dmg > 0) numericResultPtr = (char*)1; goto do_message; }
#define VERB_P(id) { char* r_ = STRINGTABLE->getString((id), 0); STRCPY_F(attackTypeString, r_); /* 0x00550efe */ \
                     goto do_message; }

// Damage/miss arms: each emits its own full call; c2 tail-merges into the original's
// two shared sites (sprintf 0x52a3f3, build_token 0x52a466) plus the blank 0x52a417.
#define MSG_SPRINTF(id) { SPRINTF_F(combatMessageBuffer, STRINGTABLE->getString((id), 0)); goto do_cleanup; } // 0x00550efe
#define MSG_TOKEN(id)   { build_token_string_PARAM(combatMessageBuffer, (id), targetName, 0,0,0,0,0,0,0,0); goto do_message; }

// 36-byte hit-copy struct passed to EQPlayer::IWasHit; shares the [ebp-0x50] slot
#include "Packets.h"   // _EQSuccessfulHit, message 0x4058



// Exact original frame layout, low address -> high:
//  -0x13bc chatMessageBuffer[2112]   -0xb7c combatEventData[514]+2pad
//  -0x978  messageFormatBuffer[512]  -0x778 temporaryStringBuffer[256]
//  -0x678  sourceNameBuffer[512]     -0x478 argList[10]
//  -0x450  attackTypeString[256]     -0x350 targetName[256]
//  -0x250  combatMessageBuffer[512]  -0x50  scalars
struct FrameBuf {
    char chatMessageBuffer[2112];
    char combatEventData[514];
    char pad_[2];
    char messageFormatBuffer[512];
    char temporaryStringBuffer[256];
    char sourceNameBuffer[512];
    char* argList[10];
    char attackTypeString[256];
    char targetName[256];
    char combatMessageBuffer[512];
};

#define chatMessageBuffer     fb.chatMessageBuffer
#define combatEventData       fb.combatEventData
#define messageFormatBuffer   fb.messageFormatBuffer
#define temporaryStringBuffer fb.temporaryStringBuffer
#define sourceNameBuffer      fb.sourceNameBuffer
#define argList               fb.argList
#define attackTypeString      fb.attackTypeString
#define targetName            fb.targetName
#define combatMessageBuffer   fb.combatMessageBuffer

#include "EQPMInfo.h"
// Left on purpose (measured): 5 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
void CEverQuest::ReportSuccessfulHit(_EQSuccessfulHit* hitData, unsigned char showMessage, short unused)   // 0x005297d2
{
    FrameBuf fb;

    // The eight memory-resident scalars, wrapped so their frame order is FORCED
    // (separate locals are frequency-ordered by c2 and uncontrollable; struct members are not).
    // Base lands at [ebp-0x2c]; member N sits at -0x2c+N.
    struct FSlot { char v; char pad[3]; };
    struct SBLowX { int found; int damageAmount; } sbl;
    struct ScalarBuf {
        char* numericResultPtr;  // [ebp-0x20]
        EQ_Spell* hitSpell;         // [ebp-0x1c]
        int stringPtr;           // [ebp-0x18] inits to -1
        int combatMessageTypeId; // [ebp-0x14] (names/0xe7 only; pushed by PRINT3)
        int spellPtr;            // [ebp-0x10]
    } sb;
#define found               sbl.found
#define damageAmount        sbl.damageAmount
#define numericResultPtr    sb.numericResultPtr
#define hitSpell            sb.hitSpell
#define stringPtr           sb.stringPtr
#define combatMessageTypeId sb.combatMessageTypeId
#define spellPtr            sb.spellPtr

    int sourceEntity;
    char isSourcePlayerFlag;// [ebp-0x1]
    char isDamageDealtFlag; // [ebp-0x2]
    short msgMode;           // ESI in the damage sections; orig compares `cmp si, ax` (twin 0x00499ec2)


    unsigned short spellId;
    int Actor;

    combatMessageBuffer[0] = 0;
    memset(combatMessageBuffer + 1, 0, 511);
    messageFormatBuffer[0] = 0;
    memset(messageFormatBuffer + 1, 0, 511);
    memset(sourceNameBuffer + 1, 0, 255);
    attackTypeString[0] = 0;
    memset(targetName + 1, 0, 255);
    sourceNameBuffer[0x100] = 0;
    memset(attackTypeString + 1, 0, 255);
    stringPtr = -1;
    memset(sourceNameBuffer + 0x101, 0, 255);

    hitSpell = 0;
    spellPtr = 0;
    damageAmount = 0;
    isSourcePlayerFlag = 0;
    isDamageDealtFlag = 0;
    numericResultPtr = 0;
    found = 0;
    sourceNameBuffer[0] = 0;
    targetName[0] = 0;

    spellId = hitData->target;
    if (spellId > 0 && spellId < 5000) sourceEntity = (int)g_EntityArray[spellId];
    else sourceEntity = 0;
    if (sourceEntity == 0) { EQTRACE2("Can't find the EQPlayer for victim id %u (in ReportSuccessfulHit())!\n", spellId); return; }   // 0x00612490

    char* namePtr = ((EQPlayer*)sourceEntity)->Name;
    if ((unsigned)strlen(namePtr) > 0x3f) { EQTRACE1("Illegal len in victim name"); return; }  // 0x005c69d0; 0x00612474

    spellId = hitData->source;
    if (spellId != 0) {
        if (spellId > 0 && spellId < 5000) spellPtr = (int)g_EntityArray[spellId];
        else spellPtr = 0;
        if (spellPtr == 0) { EQTRACE2("Can't find the EQPlayer for attacker id %u (in ReportSuccessfulHit())!\n", spellId); return; }   // 0x0061242c
        if ((unsigned)strlen(((EQPlayer*)spellPtr)->Name) > 0x3f) { EQTRACE1("Illegal len in attacker name"); return; }  // 0x005c69d0; 0x0061240c

        unsigned char typ = hitData->type;
        if (typ <= 0xe7) {
            if (typ == 0xe7) {
                int hitSpellId = (short)hitData->spellid;
                if (!IsValidSpellIndex(hitSpellId)) { EQTRACE1("Illegal spellnum in ReportSuccHit"); return; }   // 0x004d79ea; 0x006123e8
                short s2 = (short)hitData->spellid;
                if (s2 > 3999) s2 = 3999;
                int idx = s2;
                if (idx < 0 || idx >= 4000) hitSpell = g_pSpellManager->DefaultSpell;
                else hitSpell = g_pSpellManager->Spells[idx];
                if (hitSpell != 0 && (char)hitSpell->SpellType == 0) {
                    STRCPY_F(((EQPlayer*)spellPtr)->ActorInfo->LastAttackerName, ((EQPlayer*)sourceEntity)->Name);
                }
            } else {
                STRCPY_F(((EQPlayer*)spellPtr)->ActorInfo->LastAttackerName, ((EQPlayer*)sourceEntity)->Name);
            }
        }
    }

    {
    unsigned char typ = hitData->type;
    if (typ <= 0xe7 && (short)((EQPlayer*)SELF)->SpawnId == (short)hitData->source) {
        combatMessageTypeId = 0x109;
        char* s = STRINGTABLE->getString(STR_YOU_HIT_SOURCE, 0); // 0x00550efe
        STRCPY_F(sourceNameBuffer, s);
        if (hitData->source == hitData->target) {
            char* s2 = STRINGTABLE->getString(STR_YOURSELF, 0); // 0x00550efe
            STRCPY_F(targetName, s2);
            isDamageDealtFlag = 1;
            combatMessageTypeId = 0x10a;
        } else {
            char* nm = stripName(((EQPlayer*)sourceEntity)->Name); // 0x00537e4b
            STRCPY_F(targetName, nm);
        }
        isSourcePlayerFlag = 1;
        goto after_names;
    } else if ((short)((EQPlayer*)SELF)->SpawnId == (short)hitData->target) {
        if (spellPtr != 0) {
            char* src = stripName(((EQPlayer*)spellPtr)->Name); // 0x00537e4b
            STRCPY_F(sourceNameBuffer, src);
            if (g_pTarget == 0 && ((EQPlayer*)spellPtr)->BodyType < 0x41) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                if (hitData->type != 0xe7 || hitSpell == 0 || (char)hitSpell->SpellType == 0)
                    g_pTarget = (EQPlayer*)spellPtr;
            }
        }
        char* s = STRINGTABLE->getString(STR_YOU_HIT_TARGET, 0); // 0x00550efe
        STRCPY_F(targetName, s);
        isDamageDealtFlag = 1;
        combatMessageTypeId = 0x10a;
    } else {
        combatMessageTypeId = 0x117;
        if (typ < 0xe7 && hitData->source == hitData->target) {
            if (spellPtr == 0) goto after_names;
            char* src = stripName(((EQPlayer*)spellPtr)->Name); // 0x00537e4b
            STRCPY_F(sourceNameBuffer, src);
            unsigned char k = ((EQPlayer*)spellPtr)->Gender;
            char* r;
            switch (k) {
            case GENDER_MALE:  r = STRINGTABLE->getString(STR_HIMSELF, 0); break; // 0x00550efe
            case GENDER_FEMALE:  r = STRINGTABLE->getString(STR_HERSELF, 0); break; // 0x00550efe
            default: r = STRINGTABLE->getString(STR_ITSELF, 0); break; // 0x00550efe
            }
            STRCPY_F(targetName, r);
        } else {
            if (spellPtr != 0) {
                char* src = stripName(((EQPlayer*)spellPtr)->Name); // 0x00537e4b
                STRCPY_F(sourceNameBuffer, src);
            }
            char* r = stripName(((EQPlayer*)sourceEntity)->Name); // 0x00537e4b
            STRCPY_F(targetName, r);
        }
    }
    }
after_names:;

    {
    unsigned char stype = hitData->type;
    int rs;
    // ONE switch over the whole stype range (orig 0x529b9d descending sub/dec tree).
    // Case bodies laid out in the binary's block order.
    switch (stype) {
    if (0) {
    L_def: {
        FSlot fq;
        short race = 0;
        fq.v = 0;
        if (spellPtr != 0) race = (short)((EQPlayer*)spellPtr)->Race;
        if (isSourcePlayerFlag == 0 && dmg > 0) fq.v = 1;
        union { void (__stdcall* f)(char*, short, unsigned char); void (CEverQuest::*m)(char*, short, unsigned char); } u1;   // 0x0052948c: the definer's stdcall free function, called with this in ECX as before
        u1.f = &::CEverQuest_SetDefaultDamageDescByRace;   // 0x0052948c
        (this->*u1.m)(attackTypeString, race, fq.v);
        goto do_message;
    }
    L_clear9: { combatMessageBuffer[0] = 0; goto do_message; }
    L_fa: {
        stringPtr = 0xf;
        if (isDamageDealtFlag == 1) MSG_SPRINTF(0x2f63)
        if (g_filter_dmgshields != 0) { combatMessageBuffer[0] = 0; goto do_message; }
        MSG_TOKEN(0x2f64)
    } }
    case 0x0a:                                             // bash / bashes
        if (isSourcePlayerFlag != 1 && dmg >= 1) VERB_P(0x2faa) else VERB_S(0x2fa9)
    case 0x08:                                             // backstab / backstabs
        if (isSourcePlayerFlag == 1 || dmg < 1) VERB_S(0x2fa7) else VERB_P(0x2fa8)
    case 0x01: case 0x03:                                  // slash / slashes
        if (isSourcePlayerFlag == 1 || dmg < 1) VERB_S(0x2f93) else VERB_P(0x2f94)
    case 0x00: case 0x02:                                  // crush / crushes
        if (isSourcePlayerFlag == 1 || dmg < 1) VERB_S(0x2f9f) else VERB_P(0x2fa0)
    case 0x24:                                             // pierce / pierces
        if (isSourcePlayerFlag == 1 || dmg < 1) VERB_S(0x2fa1) else VERB_P(0x2fa2)
    case 0x1c: {                                           // 0x529cfd race_apply (flag first)
        FSlot fa;
        fa.v = 0;
        short race = 0;
        if (isSourcePlayerFlag == 0 && dmg > 0) fa.v = 1;
        if (spellPtr != 0) race = (short)((EQPlayer*)spellPtr)->Race;
        union { void (__stdcall* f)(char*, short, unsigned char); void (CEverQuest::*m)(char*, short, unsigned char); } u2;   // 0x0052948c: the definer's stdcall free function, called with this in ECX as before
        u2.f = &::CEverQuest_SetDefaultDamageDescByRace;   // 0x0052948c
        (this->*u2.m)(attackTypeString, race, fa.v);
        goto do_message; }
    case 0x07: case 0x33:                                  // hit / hits (0x529d26: BOTH -> 0x52a138)
        if (isSourcePlayerFlag == 1 || dmg < 1) VERB_P(0x2f97) else VERB_P(0x2f98)
    case 0xf6: {                                           // 0x529d8b
        stringPtr = 0xc;
        if (isDamageDealtFlag == 1) MSG_SPRINTF(0x2f6d)
        if (g_filter_dmgshields != 0) { combatMessageBuffer[0] = 0; goto do_message; }
        MSG_TOKEN(0x2f6e) }
    case 0xf5: {                                           // 0x529dc8
        stringPtr = 0xc;
        if (isDamageDealtFlag == 1) MSG_SPRINTF(0x2f6b)
        if (g_filter_dmgshields != 0) { combatMessageBuffer[0] = 0; goto do_message; }
        MSG_TOKEN(0x2f6c) }
    case 0xf4: {                                           // 0x529e05
        stringPtr = 0xc;
        if (isDamageDealtFlag == 1) MSG_SPRINTF(0x165a)
        if (g_filter_dmgshields != 0) { combatMessageBuffer[0] = 0; goto do_message; }
        MSG_TOKEN(0x165b) }
    case 0xe7: {                                           // 0x529e42
        combatMessageTypeId = 0x108;
        short s2 = (short)hitData->spellid;
        if (s2 > 0xf9f) s2 = 0xf9f;
        int idx = s2;
        if (idx < 0 || idx >= 0xfa0) hitSpell = g_pSpellManager->DefaultSpell;
        else hitSpell = g_pSpellManager->Spells[idx];
        if (hitSpell == 0) { EQTRACE1("the_spell is NULL in ReportSuccessfulHit()!\n"); return; }   // 0x006123b8
        if (isDamageDealtFlag == 1) {
            int dv = hitData->damage;
            if (dv > 0) {
                if (dv > 1) {
                    build_token_string_PARAM(combatMessageBuffer, STR_YOU_HAVE_TAKEN_POINTS_OF_DAMAGE, hitSpell->CastOnYou, _itoa(dv, g_0x00806154, 10), 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                } else {
                    build_token_string_PARAM(combatMessageBuffer, STR_YOU_HAVE_TAKEN_POINT_OF_DAMAGE, hitSpell->CastOnYou, _itoa(dv, g_0x00806154, 10), 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                }
            } else {
                SPRINTF_F(combatMessageBuffer, g_0x005fc66c, hitSpell->CastOnYou);
            }
        } else {
            if ((unsigned)strlen(hitSpell->CastOnAnother) > 0) {  // 0x005c69d0
                SPRINTF_F(messageFormatBuffer, g_0x0060449c, "%1", hitSpell->CastOnAnother);   // 0x006123b4
                char* stk[9];
                ((void(__cdecl*)(void*, int, int))memset)(stk, 0, 0x24);  // 0x005c6810; cast kept on purpose (measured): without it the code differs
                stk[0] = targetName;
                orderedStringExpansion(combatMessageBuffer, messageFormatBuffer, stk, -1, 0);   // 0x004f7ea2
            } else {
                EQTRACE   // 0x00402314
                    ("there is no casted_other text for spell #%d %s\n", idx, hitSpell->Name);   // 0x00612384
                combatMessageBuffer[0] = 0;
            }
        }
        // 0x529f96
        if ((char)hitSpell->TargetType == 0xd && isSourcePlayerFlag != 0 && isDamageDealtFlag != 0) {
            attackTypeString[0] = 0;
            combatMessageBuffer[0] = 0;
            if (hitData->damage > 0) {
                build_token_string_PARAM(temporaryStringBuffer, STR_GROANS_AND_LOOKS_A_LITTLE_WEAKER, sourceNameBuffer, 0, 0, 0, 0, 0, 0, 0, 0);
                STRCPY_F(((spellTextMsg*)combatEventData)->text, temporaryStringBuffer);   // message 0x41D3 (spellTextMsg) in the frame's combatEventData
                ((spellTextMsg*)combatEventData)->spawn_id = (short)((EQPlayer*)SELF)->SpawnId;
                send_message   // 0x0054e51a
                    ((int)&g_world, OP_SpellTextMessage, combatEventData, sizeof(combatEventData), 1);
                char* mb = STRINGTABLE->getString(STR_YOU_GROAN_AND_FEEL_A_BIT, 0); // 0x00550efe
                SPRINTF_F(temporaryStringBuffer, mb);
                g_pEverQuest->dsp_chat(temporaryStringBuffer, combatMessageTypeId, 1); // 0x00537f99
            } else {
                if (spellPtr != 0 && (unsigned char)(char)((EQPlayer*)spellPtr)->Level < 0x23) {
                    STRCPY_F(chatMessageBuffer, g_pEverQuest->InputBuffer);
                    g_pEverQuest->send_social(0, (char*)((void*)g_0x0062ffe0), g_0x0062ffe0); // 0x00532ddd
                    char* say = STRINGTABLE->getString(STR_AHHH_I_FEEL_MUCH_BETTER_NOW, 0); // 0x00550efe
                    do_say((EQPlayer*)spellPtr, say);   // 0x004f8172
                    STRCPY_F(g_pEverQuest->InputBuffer, chatMessageBuffer);
                }
            }
        } else {
            attackTypeString[0] = 0;
        }
        // 0x52a0e7
        { unsigned char targetAnim = hitSpell->TargetAnim;
          if (targetAnim > 0 && targetAnim < 0x4f) {
              unsigned char st = ((EQPlayer*)sourceEntity)->StandingState;
              if (st == 0x64 || st == 0x66) stringPtr = targetAnim;
          } }
        goto do_message; }
    case 0x15: case 0x17: case 0x34:                       // strike / strikes
        if (isSourcePlayerFlag == 1 || dmg < 1) VERB_P(0x2fa5) else VERB_P(0x2fa6)
    case 0x1a: case 0x1e: case 0x26: case 0x47:            // kick / kicks
        if (isSourcePlayerFlag == 1 || dmg < 1) VERB_P(0x2fa3) else { char* r_ = STRINGTABLE->getString(STR_KICKS, 0); STRCPY_F(attackTypeString, r_); goto do_cleanup; } // 0x00550efe
    case 0xf7: {                                           // 0x52a171
        stringPtr = 0xc;
        if (isDamageDealtFlag == 1) {
            SPRINTF_F(combatMessageBuffer, STRINGTABLE->getString(STR_YOU_ARE_TORMENTED, 0), targetName); // 0x00550efe
            goto do_message;
        }
        if (g_filter_dmgshields != 0) { combatMessageBuffer[0] = 0; goto do_message; }
        MSG_TOKEN(0x2f6a) }
    default:
        goto L_def;
    case 0xfd: {                                           // 0x52a233
        if (isDamageDealtFlag == 1) {
            int hitSpellId = (short)hitData->spellid;
            switch (hitSpellId) {
            case 0x87: { char* m = STRINGTABLE->getString(STR_YOU_WERE_SLASHED_BY_A_BLADE, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x82: { char* m = STRINGTABLE->getString(STR_YOU_WERE_SLICED_BY_A_PENDULUM, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x78: case 0x7d: { char* m = STRINGTABLE->getString(STR_YOU_WERE_SKEWERED_BY_A_SPEAR, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x73: case 0x74: { char* m = STRINGTABLE->getString(STR_YOU_WERE_SLICED_BY_A_SAW, 0); SPRINTF_F(combatMessageBuffer, m); break; } // 0x00550efe
            default: { char* m = STRINGTABLE->getString(STR_YOU_WERE_INJURED_BY_A_TRAP, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x8c: {
                ((EQPlayer*)sourceEntity)->PlaySoundA(0x73); // 0x0050c23e
                char* m = STRINGTABLE->getString(STR_YOU_WERE_CRUSHED, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x91: {
                ((EQPlayer*)sourceEntity)->PlaySoundA(0x73); // 0x0050c23e
                char* m = STRINGTABLE->getString(STR_YOU_WERE_CRUSHED, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x92: {
                ((EQPlayer*)sourceEntity)->PlaySoundA(0x73); // 0x0050c23e
                char* m = STRINGTABLE->getString(STR_YOU_WERE_CRUSHED, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x96: {
                ((EQPlayer*)sourceEntity)->PlaySoundA(0x73); // 0x0050c23e
                char* m = STRINGTABLE->getString(STR_YOU_WERE_CRUSHED, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x97: {
                ((EQPlayer*)sourceEntity)->PlaySoundA(0x73); // 0x0050c23e
                char* m = STRINGTABLE->getString(STR_YOU_WERE_CRUSHED, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            case 0x98: {
                ((EQPlayer*)sourceEntity)->PlaySoundA(0x73); // 0x0050c23e
                char* m = STRINGTABLE->getString(STR_YOU_WERE_CRUSHED, 0); SPRINTF_F(combatMessageBuffer, m); goto L_e2; } // 0x00550efe
            }
        } else {
            build_token_string_PARAM(combatMessageBuffer, STR_WAS_INJURED_BY_A_TRAP, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
        L_e2:
            stringPtr = 0xe; goto do_message;
        }
        stringPtr = 0xe;
        goto do_message; }
    case 0xfc: {                                           // 0x52a302
        if (isDamageDealtFlag == 1) { build_token_string_PARAM(combatMessageBuffer, STR_WERE_INJURED_BY_FALLING, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
        ((EQPlayer*)sourceEntity)->PlaySoundA(0x73); // 0x0050c23e
        stringPtr = 0xe;
        goto do_message; }
        else           { build_token_string_PARAM(combatMessageBuffer, STR_WAS_INJURED_BY_FALLING, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
        ((EQPlayer*)sourceEntity)->PlaySoundA(0x73); // 0x0050c23e
        stringPtr = 0xe;
        goto do_message; } }
    case 0xfb: {                                           // 0x52a33e
        stringPtr = 0xf;
        if (isDamageDealtFlag == 1) {
            int a = (int)((EQPlayer*)sourceEntity)->ActorInfo;
            if ((char)((EQPMInfo*)a)->HeadEnvironment != 0) g_pCharInfo->AirSupply = 0;
            if (g_0x007f9488 != 0) MSG_SPRINTF(0x2f5f) else MSG_SPRINTF(0x2f60)
        }
        if (g_0x007f9488 != 0) MSG_TOKEN(0x2f61) else MSG_TOKEN(0x2f62) }
    case 0xfa:                                             // 0x52a3aa
        goto L_fa;
    case 0xf9: {                                           // 0x52a3e0
        stringPtr = 0xc;
        if (isDamageDealtFlag == 1) MSG_SPRINTF(0x2f65)
        if (g_filter_dmgshields != 0) goto L_clear9;
        MSG_TOKEN(0x2f66) }
    case 0xf8: {                                           // 0x52a435
        stringPtr = 0xc;
        if (isDamageDealtFlag == 1) MSG_SPRINTF(0x2f67)
        if (g_filter_dmgshields != 0) { combatMessageBuffer[0] = 0; goto do_message; }
        MSG_TOKEN(0x2f68) }
    }
    }
do_cleanup:;
do_message:;

    if ((unsigned)strlen(sourceNameBuffer) < 1) STRCPY_F(sourceNameBuffer, "Pain and suffering");  // 0x005c69d0; 0x00612370
    Actor = sourceEntity;
    {
    unsigned char stype = hitData->type;
    if (stype < 0xe7) {
        Action_Struct hc;   // message 0x4046's record, built for IWasHit
        damageAmount = hitData->damage;
        char isDD = isDamageDealtFlag;
        if (damageAmount < 1) {
            msgMode = ((isSourcePlayerFlag != 1) ? 0xd : 0) + 0x10b;
            if (isDamageDealtFlag == 1) msgMode = 0x10c;
            // orig 0x52a4d6: six cmp/je tests emitted contiguously, then the bodies
            switch (damageAmount) {
            default:
            if (isSourcePlayerFlag != 0) { char* m = STRINGTABLE->getString(STR_MISS, 0); SPRINTF_F(sourceNameBuffer + 0x100, m); } // 0x00550efe
            else { char* m = STRINGTABLE->getString(STR_MISSES, 0); STRCPY_F(sourceNameBuffer + 0x100, m); } // 0x00550efe
            break;
            case -1:                                                        // 0x52a54d
            if (isDamageDealtFlag != 0)
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_BLOCK_COMBAT, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            else
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_BLOCKS, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            if (spellPtr != 0) ((EQPlayer*)sourceEntity)->PlaySoundA(GetCombatSound((EQPlayer*)(spellPtr), (EQPlayer*)(sourceEntity))); // 0x0052af58; 0x0050c23e
            break;
            case -2:                                                        // 0x52a56e
            if (isDamageDealtFlag != 0)
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_PARRY_COMBAT, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            else
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_PARRIES, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            if (spellPtr != 0) ((EQPlayer*)sourceEntity)->PlaySoundA(GetCombatSound((EQPlayer*)(spellPtr), (EQPlayer*)(sourceEntity))); // 0x0052af58; 0x0050c23e
            break;
            case -3:                                                        // 0x52a58f
            if (isDamageDealtFlag != 0)
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_RIPOSTE_COMBAT, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            else
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_RIPOSTES, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            if (spellPtr != 0) ((EQPlayer*)sourceEntity)->PlaySoundA(GetCombatSound((EQPlayer*)(spellPtr), (EQPlayer*)(sourceEntity))); // 0x0052af58; 0x0050c23e
            break;
            case -4:                                                        // 0x52a5da
            if (isDamageDealtFlag != 0)
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_DODGE_COMBAT, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            else
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_DODGES, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            break;
            case -5:                                                        // 0x52a60d
            if (isDamageDealtFlag != 0) SPRINTF_F(sourceNameBuffer + 0x100, STRINGTABLE->getString(STR_ARE_INVULNERABLE, 0), targetName); // 0x00550efe
            else build_token_string_PARAM(sourceNameBuffer + 0x100, STR_IS_INVULNERABLE, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            break;
            case -6:                                                        // 0x52a651
            if (isDamageDealtFlag != 0) { char* m = STRINGTABLE->getString(STR_YOUR_MAGICAL_SKIN_ABSORBS_THE_BLOW, 0); SPRINTF_F(sourceNameBuffer + 0x100, m); } // 0x00550efe
            else build_token_string_PARAM(sourceNameBuffer + 0x100, STR_S_MAGICAL_SKIN_ABSORBS_THE_BLOW, targetName, 0, 0, 0, 0, 0, 0, 0, 0);
            ((EQPlayer*)sourceEntity)->PlaySoundA(0x84); // 0x0050c23e
            break;
            }
            if (isDamageDealtFlag != 0 && g_filter_atk_miss_me == 0) showMessage = 0;
            if (isSourcePlayerFlag != 0) {
                if (g_filter_my_misses == 0) showMessage = 0;
            } else {
                if (isDamageDealtFlag != 0) goto build_2f7f;
                if (g_filter_other_miss != 0) goto build_2f7f;
                showMessage = 0;
            }
            if (isSourcePlayerFlag == 1)
                build_token_string_PARAM(combatMessageBuffer, STR_ATTACKFAILED, sourceNameBuffer, attackTypeString, targetName, sourceNameBuffer + 0x100, 0, 0, 0, 0, 0);
            else {
build_2f7f:
                build_token_string_PARAM(combatMessageBuffer, STR_TRIES_TO_BUT, sourceNameBuffer, attackTypeString, targetName, sourceNameBuffer + 0x100, 0, 0, 0, 0, 0);
            }

            Actor = sourceEntity;
        } else {
            int t2 = ((isSourcePlayerFlag != 1) ? 0xe : 0) + 0x109;
            if (isDamageDealtFlag == 1) t2 = 0x10a;
            int es = ((EQPlayer*)sourceEntity)->ActorInfo->Sounds[4];
            if (es >= 0x20 && es <= 0x59) {
                int amount;
                if (isDamageDealtFlag != 0) amount = ((EQPlayer*)sourceEntity)->HpCurrent;
                else amount = (unsigned char)(char)((EQPlayer*)sourceEntity)->Level * 0x1e;
                if (amount / damageAmount < 10) ((EQPlayer*)sourceEntity)->PlaySoundA(0x94); // 0x0050c23e
                else ((EQPlayer*)sourceEntity)->PlaySoundA(0x93); // 0x0050c23e
            }
            ((void(__cdecl*)(void*, int, int))memset)(&hc, 0, sizeof(hc));  // 0x005c6810; cast kept on purpose (measured): without it the code differs
            hc.target = hitData->target;
            hc.source = hitData->source;
            hc.type = (char)hitData->type;
            hc.spell = hitData->spellid;
            hc.force = hitData->force;
            hc.hit_heading = hitData->hit_heading;
            hc.pushup_angle = hitData->pushup_angle;

            ((EQPlayer*)sourceEntity)->IWasHit(&hc); // 0x0050b408
            if (isDamageDealtFlag == 0 && isSourcePlayerFlag == 0 && g_filter_other_hit == 0) goto lab_ad13;
skipPoint:;
            int dv = hitData->damage;
            if (dv > 1) {
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_FOR_POINTS_OF_DAMAGE, _itoa(dv, g_0x00806154, 10), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            } else {
                build_token_string_PARAM(sourceNameBuffer + 0x100, STR_FOR_POINT_OF_DAMAGE, _itoa(dv, g_0x00806154, 10), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            }
            argList[0] = sourceNameBuffer; argList[1] = attackTypeString; argList[2] = targetName; argList[3] = sourceNameBuffer + 0x100;
            orderedStringExpansion(combatMessageBuffer, STRINGTABLE->getString(STR_HIT_MESSAGE_FORMAT, 0), argList, -1, 0); // 0x004f7ea2; 0x00550efe
            msgMode = (short)t2;
            if (sourceEntity > 0) { if (spellPtr != 0 && sourceEntity == spellPtr && (char)((EQPlayer*)sourceEntity)->Type == 1) showMessage = 0; } else { if (spellPtr != 0 && sourceEntity == spellPtr && (char)((EQPlayer*)sourceEntity)->Type == 1) showMessage = 0; }
        }
        if (showMessage != 0 && combatMessageBuffer[0] != 0) {

            combatMessageBuffer[0] = (char)toupper((int)combatMessageBuffer[0]);  // 0x005c950e
            if (msgMode == (short)0x109) {
                if (g_bNewUI == 0 && MyHits.Mode == 1) dsp_chat(combatMessageBuffer, 0x109, 1); // 0x00537f99
                HandleMyHitsMode(combatMessageBuffer, attackTypeString, targetName, sourceNameBuffer, hitData->damage);   // 0x00500f86
            } else if (msgMode == (short)0x10a) {
                if (g_bNewUI == 0 && OtherHitsMe.Mode == 1) dsp_chat(combatMessageBuffer, 0x10a, 1); // 0x00537f99
                HandleOtherHitsMeMode(combatMessageBuffer, attackTypeString, targetName, sourceNameBuffer, hitData->damage);   // 0x00501077
            } else if (msgMode == (short)0x117) {
                if (g_bNewUI == 0 && OtherHitsOther.Mode == 1) dsp_chat(combatMessageBuffer, 0x117, 1); // 0x00537f99
                HandleOtherHitsOtherMode(combatMessageBuffer, attackTypeString, targetName, sourceNameBuffer, hitData->damage);   // 0x00501168
            } else if (msgMode == (short)0x10b) {
                if (g_bNewUI == 0) dsp_chat(combatMessageBuffer, 0x10b, 1); // 0x00537f99
                HandleMyMissesMode(combatMessageBuffer, attackTypeString, targetName, sourceNameBuffer);   // 0x0050125b
            } else if (msgMode == (short)0x10c) {
                if (g_bNewUI == 0) dsp_chat(combatMessageBuffer, 0x10c, 1); // 0x00537f99
                HandleOtherMissesMeMode(combatMessageBuffer, attackTypeString, targetName, sourceNameBuffer);   // 0x005012f8
            } else if (msgMode == (short)0x118) {
                if (g_bNewUI == 0) dsp_chat(combatMessageBuffer, 0x118, 1); // 0x00537f99
                HandleOtherMissesOtherMode(combatMessageBuffer, attackTypeString, targetName, sourceNameBuffer);   // 0x00501395
            } else {
                goto do_mode_print;
            }
        }
    } else if (stype == 0xe7) {
        int rsp = spellPtr; if (rsp == 0) rsp = sourceEntity;   // ESI
        // 0x7913f8 .. 0x79140c below are g_GroupMembers (EQPlayer.h) and its end, which is g_GroupLeader's address (EQMisc.h): literals kept
        // on purpose, symbol forms moved bytes (measured; for gend: (int)(g_GroupMembers + 5) or (int)g_GroupLeader is 33 bytes
        // longer, the frame one slot larger)
    int gend = 0x79140c;                                    // the end of g_GroupMembers, by address on purpose (the label above); EDI, hoisted at 0x52aae7
                                                                // found zero-inited in prologue
        if (hitSpell != 0) {
            if (hitData->source != 0 && (char)hitSpell->TargetType != 0
                && (unsigned)strlen(attackTypeString) > 0  // 0x005c69d0
                && showMessage != 0 && rsp != 0) {
                if ((char)((EQPlayer*)rsp)->Type != 0) {
                    if (g_filter_npcspells != 0) goto e7_no_print1;
                    goto e7_print1;
                }
                if (((EQPlayer*)rsp)->Class == CLASS_BARD) {
                    if (rsp == SELF) {
                        if (g_filter_bardsongs == 3) goto e7_no_print1;
                        goto e7_print1;
                    }
                    for (int p = 0x7913f8; p < gend; p += 4) {
                        if (rsp == *(int*)p) goto e7_found1; }
                    if (g_filter_bardsongs != 0) goto e7_no_print1;
                    goto e7_print1;
e7_found1:
                    { found = 1;
                      int v = g_filter_bardsongs;
                      if (v == 0) goto e7_print1;
                      if (v != 2) goto e7_no_print1;
                      goto e7_print1; }
                } else {
                    if (rsp == SELF) goto e7_print1;
                    if (sourceEntity == SELF) goto e7_print1;
                    for (int p = 0x7913f8; p < gend; p += 4) {
                        int c = *(int*)p;
                        if (rsp == c) goto e7_found2;
                        if (sourceEntity == c) goto e7_found2; }
                    if (g_filter_pcspells != 0) goto e7_no_print1;
                    goto e7_print1;
                }
e7_print1:
                PRINT3(attackTypeString);
e7_no_print1:;
            }
            int dv = hitData->damage;
            if (dv > 0 && (char)hitSpell->SpellType == 0) damageAmount = dv;
        }
        goto e7_s2;
e7_found2:
        { int v = g_filter_pcspells;
          found = 1;
          if (v == 0) goto e7_print1;
          if (v != 2) goto e7_no_print1;
          goto e7_print1; }
e7_s2:
        if (showMessage == 0) goto lab_ad13;
        if (rsp == 0) goto lab_ad13;
        do {
        if (((EQPlayer*)rsp)->Class == CLASS_BARD) {
            if (rsp == SELF) {
                if (g_filter_bardsongs == 3) goto lab_ad13;
            } else {
                int p = 0x7913f8;          // preheader stays in place
                if (p < gend) {            // const-true after globopt -> unconditional jmp to the sunk unit
                    do { if (rsp == *(int*)p) break; p += 4; } while (p < gend);
                    int v = g_filter_bardsongs;
                    if (v != 0 && v != 2) goto lab_ad13;
                    break;
                }
            }
        } else {
            if (rsp != SELF && sourceEntity != SELF) {
                for (int p = 0x7913f8; p < gend; p += 4) {
                    int c = *(int*)p;
                    if (rsp == c || sourceEntity == c) { found = 1; break; } }
                if (found != 0) {
                    int v = g_filter_pcspells;
                    if (v != 0 && v != 2) goto lab_ad13;
                } else {
                    if ((char)((EQPlayer*)rsp)->Type != 0) { if (g_filter_npcspells != 0) goto lab_ad13; }
                    else { if (g_filter_pcspells != 0) goto lab_ad13; }
                    break;
                }
            }
        }
        } while (0);
        if (combatMessageBuffer[0] == 0) goto lab_ad13;
        combatMessageBuffer[0] = (char)toupper((int)combatMessageBuffer[0]);  // 0x005c950e
        PRINT3(combatMessageBuffer);
        goto lab_ad13;
    } else {
        damageAmount = hitData->damage;
        if (damageAmount != 0) {
            msgMode = ((isDamageDealtFlag != 1) ? 0xd : 0) + 0x10a;
            if (showMessage == 0) goto lab_ad13;
            if (combatMessageBuffer[0] == 0) goto lab_ad13;
            combatMessageBuffer[0] = (char)toupper((int)combatMessageBuffer[0]);  // 0x005c950e
do_mode_print:
            dsp_chat(combatMessageBuffer, msgMode, 1); // 0x00537f99
            goto lab_ad13;
        }
        else { stringPtr = -1; }
    }
lab_ad13:
    if ((unsigned char)(char)((EQPlayer*)sourceEntity)->Type >= 2) goto epilogue;
    if (damageAmount > 0) {
        if (sourceEntity == SELF) {
            if (g_bNewUI != 0) {
                if (g_pSpellBookWnd->Activated != 0) {           // 0x0063d64c
                    CSpellBookWnd* wnd = g_pSpellBookWnd;   // 0x0063d64c
                    wnd->Deactivate();
                }
            } else {
                g_pEQMain->Unknown63F90 = 1;
                g_pEQMain->NeedsRedraw = 1;
                g_pEQMain->Meditating = 0;
                if (g_pEQMain->LearningSpellId != -1) {
                    g_pEQMain->LearningSpellId = -1;
                    g_pEQMain->Unknown6327C = 0;
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        STRINGTABLE->getString(STR_ABORTED_SCRIBING_SPELL, 0), 0x108, 1);   // Aborting scribing ; 0x00550efe
                }
                if (g_pEQMain->MemorizingSpellId != -1) {
                    g_pEQMain->MemorizingSpellId = -1;
                    g_pEQMain->Unknown6327E = 0;
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        STRINGTABLE->getString(STR_ABORTING_MEMORIZATION_OF_SPELL, 0), 0x108, 1);   // Aborting memorization ; 0x00550efe
                    g_pEQMain->CursorObject = 0;
                    g_pDisplay->CursorHasItem = 0;               // CDisplay->IsCursorItem
                }
            }
            unsigned char st = ((EQPlayer*)SELF)->StandingState;       // Self->StandingState
            if (st == 0x6e || st == 0x69) ((EQPlayer*)SELF)->ChangeStance(0x64); // 0x0050be3c
            EQPMInfo* sa = ((EQPlayer*)SELF)->ActorInfo;                           // Self->Actor
            if (sa != 0 && (int)(sa)->Mount != 0) ((EQPlayer*)SELF)->ChangeStance(0x64);  // Mount ; 0x0050be3c
        }
        if (stringPtr == -1) stringPtr = 0xd;
        switch (RandNbr() % 4 + 1) {
        case 4: ((EQPlayer*)sourceEntity)->PlaySoundA(((EQPlayer*)sourceEntity)->ActorInfo->Sounds[7]); break; // 0x0050c23e
        case 3: ((EQPlayer*)sourceEntity)->PlaySoundA(((EQPlayer*)sourceEntity)->ActorInfo->Sounds[6]); break; // 0x0050c23e
        case 2: ((EQPlayer*)sourceEntity)->PlaySoundA(((EQPlayer*)sourceEntity)->ActorInfo->Sounds[5]); break; // 0x0050c23e
        case 1: ((EQPlayer*)sourceEntity)->PlaySoundA(((EQPlayer*)sourceEntity)->ActorInfo->Sounds[4]); break; // 0x0050c23e
        }
    }
    if (numericResultPtr == (char*)1) {
        int dag = (int)((EQPlayer*)sourceEntity)->ActorInfo->DagBlood;
        if (dag != 0) g_pDisplay->SpurtBloodOnDag((void*)dag); // 0x004b166d
    }
    if (stringPtr != -1) {
        int anim = (unsigned char)stringPtr;
        ((g_pDisplay)->*(void (CDisplay::*)(void*, int, char, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)((EQPlayer*)sourceEntity, anim, 1, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's types kept)
    }
epilogue:
    (void)unused; (void)Actor;
    }
}
