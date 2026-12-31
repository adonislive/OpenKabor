#include "EQ_Spell.h"
#include "Packets.h"   // Action_Struct, message 0x4046
#include "SpellManager.h"
#include "EQPlayer.h"
// 0x00502dfa EQMissile::~EQMissile
// h1: decouple address-compute (pSpell early, hoisted) from value-load (spell late, at push)

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCriticalSection IAT
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCriticalSection IAT

#include "CDisplay.h"
#include "EQPMInfo.h"
#include "EQMissile.h"
extern "C" char g_0x0078bd00[];   // 0x0078bd00
int DoSpellEffect(int effectType, EQ_Spell* spell, EQPlayer* targetEntity, EQPlayer* casterEntity, int positionData, struct EQMissile* missile, unsigned long duration);   // definer's C++ declaration; 0x0052ca8d


EQMissile::~EQMissile()
{
    float adjusted[3];
    Action_Struct packet;   // message 0x4046's record, for IWasHit

    EnterCriticalSection((void*)g_0x0078bd00);   // EnterCriticalSection; 0x005e3138; 0x0078bd00

    EQMissile* p = this->Prev;
    if (p != 0) {
        if (this->Next != 0) {
            p->Next = this->Next;
            this->Next->Prev = this->Prev;
            goto L_e60;
        }
    }
    if (this->Prev == 0) {
        if (this->Next != 0) {
            this->Next->Prev = 0;
            g_pMissileList = this->Next;
            goto L_e60;
        }
    }
    if (this->Next == 0 && p != 0) {
        p->Next = 0;
    } else {
        this->Next = 0;
        this->Prev = 0;
        g_pMissileList = 0;
    }
L_e60: ;
    char noPm = 0;
    if (this->ActorInfo->ActorInstance == 0)
        noPm = 1;
    if (this == g_pControlledMissile)
        g_pControlledMissile = 0;

    if (this->ItemSkill == 9 && noPm == 0) {
        CleanUpMyEffects();   // 0x00502ff7
        if (this->DamageOrSpellId != 0x36) {
            if (this->DamageOrSpellId == 0x35b) {
                EQPlayer* s = g_pSelf;
                float dist = g_pDisplay->TrueDistance( // 0x004b1ed3
                    this->Y, this->X, this->Z,
                    s->Y, s->X, s->Z, 0.0f);
                if (dist <= 40.0f) {
                    EQPlayer* self2 = g_pSelf;
                    packet.target = self2->SpawnId;
                    packet.misc_info = 0;
                    packet.source = this->ShooterId;
                    packet.level = this->Offense;
                    packet.spell = (unsigned short)this->DamageOrSpellId;
                    packet.type = this->SkillUsed;
                    packet.base_damage = 10;
                    int spellId = this->DamageOrSpellId;
                    EQ_Spell* spellData;
                    if (spellId < 0 || spellId >= 0xfa0)
                        spellData = g_pSpellManager->DefaultSpell;
                    else
                        spellData = g_pSpellManager->Spells[spellId];
                    if (spellData == 0)
                        packet.force = 0.0f;
                    else
                        packet.force = spellData->PushBack;
                    packet.spell_id_unused = 0;
                    packet.hit_heading = this->Heading;
                    packet.pushup_angle = this->ViewActorPitch;
                    packet.tap_amount = 0;
                    self2->IWasHit(&packet); // 0x0050b408
                }
            }
        }
        else {
            this->Y -= this->MovementSpeedY;
            adjusted[0] = this->Y;
            this->X -= this->MovementSpeedX;
            adjusted[1] = this->X;
            this->Z -= this->MovementSpeedZ;
            SpellManager* smBase = g_pSpellManager;
            adjusted[2] = this->Z;
            EQ_Spell** pSpell = &smBase->Spells[54];
            DoSpellEffect(2, pSpell[0] ? pSpell[0] : pSpell[0],   // 0x0052ca8d
                         this->ActorInfo->MissileShooter, 0, (int)(adjusted), 0, 0);
        }
    }

    EQPMInfo* pm = this->ActorInfo;
    if (pm != 0) {
        pm->~EQPMInfo();   // 0x00520efb
        ::operator delete(pm);  // 0x005c63b3
        this->ActorInfo = 0;
    }

    LeaveCriticalSection((void*)g_0x0078bd00);   // LeaveCriticalSection; 0x005e313c; 0x0078bd00
}
