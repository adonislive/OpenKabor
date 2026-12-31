extern int g_0x007985dc; // global cleared to 0
// 0x004ce53e  EQ_PC::EQ_PC(profile)  __thiscall, this=EBP, RET 4
// EH frame via __EH_prolog (base class EQ_Character has dtor), /O1 default

extern "C" int   g_0x0062ffe0;     // EmptyStringValue (strcpy src)
extern "C" void* __cdecl memset(void*, int, unsigned int);  // 0x005c6810 _memset (the library_names.h prototype)
extern "C" char* __cdecl strcpy(char*, const char*);   // real library name; 0x005c63c0
extern "C" long __cdecl time(long*);   // real library name; 0x005c664d
char* __cdecl UTF8_truncate(char* str, int maxLen);   // definer's C++ declaration; 0x0055601a
extern "C" int __cdecl islower(int);  // 0x005c857c _islower (library match)
extern "C" int __cdecl toupper(int);   // real library name; 0x005c950e
extern "C" void* memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

#include "EQ_PC.h"


// 0x004ce53e  EQ_PC::EQ_PC
EQ_PC::EQ_PC(EQ_PC* profile)
{
    memset(this, 0, 0x2104);  // 0x005c6810
    Fatigue = 0x64;
    Deity = DEITY_AGNOSTIC;
    Unknown2100 = 0;
    Name[0] = 0;
    Inventory13IDFileNumber = 0;
    Inventory14IDFileNumber = 0;
    InitializeNewPCVariables(1);   // 0x004d0c85

    if (profile) {
        // ---- copy from profile ----
        memcpy(this, profile, 0x2104);
        CannotBreathe = 0;
        Unknown0D00 = 0;
        if ((unsigned short)profile->Deity == DEITY_MNPC)
            UTF8_truncate(Name, 0x3b);   // 0x0055601a
 // eq_utf8trunc
        else
            UTF8_truncate(Name, 0x3f);   // 0x0055601a
 // eq_utf8trunc
        if (islower((int)(signed char)Name[0])) {  // 0x005c857c
            Name[0] = (unsigned char)toupper((int)(signed char)Name[0]); // eq_toupper
        }
        {
            EQ_Item** p = Inventory;
            for (int i = 0x1e; i != 0; i--) { *p = 0; p++; }
        }
        {
            EQ_Item** p = InventoryBankItem;
            for (int i = 8; i != 0; i--) { *p = 0; p++; }
        }
        Unknown20D4 = 0;
        Unknown20DC = 0;
        Unknown20D8 = 0;
        SpawnInfo = 0;
    } else {
        // ---- big default init ----
        EmptyPossessionSlots();   // 0x004cfef0
        {
            int* p = SpellGemCanUseOffset;
            for (int i = 0xa; i != 0; i--) { *p = 0; p++; }
        }
        {
            _GAMEBUFFINFO* c = BankItemState;
            short* b = BankItemId;
            EQ_Item** a = InventoryBankItem;
            for (int i = 8; i != 0; i--) {
                *a = 0;
                *b = (short)0xffff;
                a++;
                c->BuffType = 0;
                b++;
                c++;
            }
        }
        {
            short* a = BankBagItemId;
            _GAMEBUFFINFO* c = BankBagItemState;
            for (int i = 8; i != 0; i--) {
                for (int j = 10; j != 0; j--) {
                    *a = (short)0xffff;
                    c->BuffType = 0;
                    a++;
                    c++;
                }
            }
        }
        IsPlayerKill = 0;
        GuildId = (short)0xffff;
        GuildStatus = (unsigned char)0xff;
        Drunkness = 0;
        BaseCHA = 0x32;
        BaseWIS = 0x32;
        BaseINT = 0x32;
        BaseSTA = 0x32;
        BaseAGI = 0x32;
        BaseDEX = 0x32;
        BaseSTR = 0x32;
        Level = 1;
        Unknown0DF0[0] = 0;
        HighestLevel = 1;
        Face = 0;
        {
            int i = 0;
            int* p = EquipmentMaterialColor;
            for (; i < 9; i++, p++) {
                Unknown00AF[i] = 0;
                *p = 0;
            }
        }
        Experience = 0;
        PracticePoints = 0;
        strcpy(LastName, (const char*)&g_0x0062ffe0); // eq_strcpy
        Unknown0084 = 0;
        StunnedState = 0;
        ZoneEnterY = 0.0f;
        ZoneEnterX = 0.0f;
        ZoneEnterZ = 9.0f;
        ZoneEnterHeading = 0.0f;
        {
            for (int i = 0; i < 5; i++) {
                BindX[i] = 0.0f;
                BindY[i] = 0.0f;
                BindZ[i] = 9.0f;
            }
        }
        BankPlatinum = 0;
        CursorPlatinum = 0;
        Platinum = 0;
        BankGold = 0;
        CursorGold = 0;
        Gold = 0;
        BankSilver = 0;
        CursorSilver = 0;
        Silver = 0;
        BankCopper = 0;
        CursorCopper = 0;
        Copper = 0;
        MinutesPlayed = 0;
        g_0x007985dc = 0;
        int t1 = time(0); // eq_time
        CreationTime = t1;
        Platinum = 0;
        Gold = 0;
        StandingState = 0x64;
        AnonymousState = 0;
        IsGameMaster = 0;
        Gender = GENDER_MALE;
        Class = CLASS_CLERIC;
        Race = RACE_HUMAN;
        InitSkills(2, 1);   // 0x004bce1d
        InitInnates((unsigned short)Race,
                    (unsigned short)Class);
        StunnedState = 0;
        {
            short* p = SpellBook;
            for (int i = 0x100; i != 0; i--) { *p = -1; p++; }
        }
        {
            short* q = MemorizedSpell;
            for (int k = 8; k != 0; k--) { *q = -1; q++; }
        }
        Mana = (unsigned short)Max_Mana();
        for (int i = 0; i < (int)(unsigned char)GetMaxBuffs(); i++) {   // 0x004c4637
            _GAMEBUFFINFO* slot = GetBuff((short)i);   // 0x004c465a
            slot->SpellId = (short)0xffff;
            slot->BuffType = 0;
            slot->Ticks = 0;
            slot->Modifier = 0;
            slot->CasterLevel = 0;
            slot->Counters = 0;
        }
        {
            int i = 120;
            volatile unsigned short* p = AlternateAdvancementAbility;   // a qualified pointer on purpose (measured): a plain unsigned short* walk, or AlternateAdvancementAbility[i] = 0 by index, changes the code
            do { *p = 0; p++; i--; } while (i);
        }
        ResetCur_HP(0);   // 0x004b910b
    }

    // ---- shared tail ----
    Unknown20D4 = 0;
    int t2 = time(0); // eq_time
    Unknown1298 = t2 - 0x1e0;
    Unknown20E8 = 1;
    InitMyLanguages();
    Unknown20DC = 0;
    Unknown20D8 = 0;
    Unknown20FA = 0;
    Unknown20F8 = 0;
    Unknown20F6 = 0;
    Unknown20F4 = 0;
    Unknown20F0 = 0;
    Unknown20EC = 0;
    InitializeNewPCVariables(0);   // 0x004d0c85
}
