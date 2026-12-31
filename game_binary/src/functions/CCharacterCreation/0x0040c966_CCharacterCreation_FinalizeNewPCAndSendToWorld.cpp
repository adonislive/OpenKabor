#include "CDisplay.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CCharacterCreation.h"
#include "EQPlayer.h"
extern "C" unsigned char g_0x00798598[];   // container of the data around 0x00798598
#include <stdlib.h>  // atoi (the real C runtime header)
extern int g_0x0079975c; // zoneWeatherType
#include "EQ_Character.h"
#pragma optimize("y", off)

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" char g_0x005fb6b4;    // "Defaults"

const char* __cdecl RaceDefaultLang(short raceID);   // definer's C++ declaration; 0x004ef62b
extern "C" void  __cdecl send_message(int* world, int op, int data, int size, int reliable); // 0x0054e51a; send_message



#include "EQ_PC.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // the viewport / container aliases
void CCharacterCreation::FinalizeNewPCAndSendToWorld()   // 0x0040c966
{
    int availableLanguageIds[32];
    int memoryOffset, memoryIndex, loopCounter, itemIndex, slot, byteOff;

    // Four loops here keep byte offsets from NewPC on purpose (measured): SpellBook / MemorizedSpell (+ the 8 shorts after it)
    // just below, InventoryItemState / BagItemState further down. Their named forms (NewPC->SpellBook[i] = -1, ...InventoryItemState[i].BuffType
    // with an element index, either increment order, through NewPC or the alias) change the code. The offsets are the fields' EQ_OFFSET.
    memoryOffset = EQ_OFFSET(EQ_Character, SpellBook);
    memoryIndex = EQ_OFFSET(EQ_Character, MemorizedSpell);
    do {
        *(short*)(*(volatile int*)(int*)&NewPC + memoryOffset) = 0xffff;
        memoryOffset += 2;
    } while (memoryOffset < EQ_OFFSET(EQ_Character, SpellBook) + 512 * 2);
    do {
        *(short*)(*(volatile int*)(int*)&NewPC + memoryIndex) = 0xffff;
        memoryIndex += 2;
    } while (memoryIndex < EQ_OFFSET(EQ_Character, MemorizedSpell) + 16 * 2);

    if (g_pDisplay->BmpWad[5] != 0) {
        int actor = (int)g_pSelf->ActorInfo->Prototype;
        if (actor != 0 && *(char*)(actor + 0x3b0) == 1) {
            NewPC->HairStyle = (char)g_pSelf->HairStyle;
            NewPC->HairColor = (char)g_pSelf->HairColor;
            NewPC->BeardStyle = (char)g_pSelf->BeardStyle;
            NewPC->BeardColor = (char)g_pSelf->BeardColor;
            NewPC->EyeColor1 = (char)g_pSelf->EyeColor1;
            NewPC->EyeColor2 = (char)g_pSelf->EyeColor2;
        }
    }
    NewPC->Face = (char)g_pSelf->Face;

    (NewPC->*(void (EQ_Character::*)(char, short))&EQ_Character::InitSkills)((char)NewPC->Class, NewPC->Race);   // 0x004bce1d (EQ_Character.h: (unsigned char, int); the caller's char / short kept)
    EQ_PC* ci = NewPC;
    ci->InitInnates((unsigned short)ci->Race, (unsigned short)ci->Class); // 0x004bd4f5
    NewPC->PracticePoints = 5;
    NewPC->ResetCur_HP(0); // 0x004b910b

    loopCounter = 0;
    NewPC->Unknown135C = 0x7f;
    NewPC->Thirst = 0x1194;
    NewPC->Unknown135D = 0x7f;
    NewPC->Hunger = 0x1194;
    NewPC->Fatigue = 0;
    NewPC->Mana = 0;

    do {
        _GAMEBUFFINFO* buf = NewPC->GetBuff((short)loopCounter); // 0x004c465a
        buf->SpellId = (short)0xffff;
        loopCounter++;
        buf->BuffType = 0;
        buf->CasterLevel = 0;
        buf->Ticks = 0;
        buf->Modifier = 0;
    } while (loopCounter < 0xf);

    int* pp = (int*)&NewPC;
    itemIndex = 0;
    do {
        itemIndex += 10;
        *(char*)(*pp + (EQ_OFFSET(EQ_Character, InventoryItemState) - 10) + itemIndex) = 0;        // InventoryItemState[n].BuffType (itemIndex = (n + 1) * 10)
        *(short*)(*pp + (EQ_OFFSET(EQ_Character, InventoryItemState) - 6) + itemIndex) = 0xffff;   // .SpellId
        *(char*)(*pp + (EQ_OFFSET(EQ_Character, InventoryItemState) - 9) + itemIndex) = 0;         // .CasterLevel
        *(short*)(*pp + (EQ_OFFSET(EQ_Character, InventoryItemState) - 4) + itemIndex) = 0;        // .Ticks
        *(char*)(*pp + (EQ_OFFSET(EQ_Character, InventoryItemState) - 8) + itemIndex) = 0;         // .Modifier
    } while (itemIndex < 300);

    byteOff = 0;
    do {
        slot = 10;
        do {
            byteOff += 10;
            *(char*)(*pp + (EQ_OFFSET(EQ_Character, BagItemState) - 10) + byteOff) = 0;        // BagItemState[n].BuffType (byteOff = (n + 1) * 10)
            *(short*)(*pp + (EQ_OFFSET(EQ_Character, BagItemState) - 6) + byteOff) = 0xffff;   // .SpellId
            slot--;
            *(char*)(*pp + (EQ_OFFSET(EQ_Character, BagItemState) - 9) + byteOff) = 0;         // .CasterLevel
            *(short*)(*pp + (EQ_OFFSET(EQ_Character, BagItemState) - 4) + byteOff) = 0;        // .Ticks
            *(char*)(*pp + (EQ_OFFSET(EQ_Character, BagItemState) - 8) + byteOff) = 0;         // .Modifier
        } while (slot != 0);
    } while (byteOff < 900);

    {
        int gem = 0;
        do {
            NewPC->SpellGemCanUseOffset[gem] = 0;
            gem++;
        } while (gem < 10);
    }

    NewPC->InitMyLanguages(); // 0x004ba03a

    if (g_0x0079975c != 0) {
        WritePrivateProfileStringA(&g_0x005fb6b4, "DefaultLanguage", RaceDefaultLang(NewPC->Race), ".\\eqclient.ini");  // 0x005e3224; 0x004ef62b; 0x005fc4cc; 0x005fb6d8
        int defaultLang = atoi(RaceDefaultLang(NewPC->Race));  // 0x004ef62b; 0x005c67f6

        int* languageIdPtr = availableLanguageIds;
        int cnt;
        for (cnt = 0x20; cnt != 0; cnt += -1) {
            *languageIdPtr = -1;
            languageIdPtr++;
        }

        int idx = 0;
        int* arrPtr = availableLanguageIds;
        do {
            if (NewPC->Languages[idx] > 0) { *arrPtr = idx; arrPtr++; }
            idx++;
        } while (idx < 0x20);

        int j = 0;
        int* cur = availableLanguageIds;
        do {
            if (*cur == defaultLang) g_DefaultLanguage = (short)j;   // 0x0079859a
            j++;
            cur++;
        } while (j < 0x20);
    }

    EQ_PC* pc = NewPC;
    pc->InitPlayerStart(pc->Race, (char)pc->Class, PreviousCityId); // 0x004cea24
    send_message(&g_world, OP_CharacterCreate, (int)NewPC, 0x2104, 1);   // 0x0054e51a
    NewPC->Name[0] = 0;
}
#pragma optimize("y", on)
