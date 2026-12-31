#include "CSpellBookWnd.h"
#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address
// 0x00434da1 CSpellBookWnd_StartSpellScribe
// Ghidra decompile facts applied:
//  - can_use_item(::CharInfo, itemPtr) is a MEMBER of CharInfo (ECX=this, RET 4) -> the
//    global loads into ECX (8B 0D), not EAX (a1), and the global web wins ESI
//  - itemPtr = ::CharInfo->Inventory[0]   (the cursor item, +0xd78)
//  - ::CharInfo->SpellBook[param_1]       (+0x732)
//  - the 0x2f11 build_token call is hoisted to its own block BETWEEN the guard region
//    and class_fail, so c2 keeps the merged tail there (original: tail at 0x434f31,
//    class_fail at 0x434f5e AFTER it)

extern "C" int g_0x00806154;

#include <stdlib.h>  // _itoa (the real C runtime header)

#include "CEverQuest.h"
#include "EQ_Character.h"


#include "StringTable.h"


class EQ_PC;


#pragma optimize("y", off)
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CSpellBookWnd::StartSpellScribe(int gemIndex)   // 0x00434da1
{
    char buf[512];
    int spellIdEx;
    EQ_Spell* spell;
    EQ_Spell* spellA;
    unsigned int classByte;

    if (g_WaitingForServerAck != 0) return;
    if (MemorizingSpellIndex != -1) return;
    if (ScribeIndex != -1) return;

    EQ_Equipment* item = (EQ_Equipment*)(g_pCharInfo->Inventory[0]);
    if (item == 0) return;
    if (item->Type != 0) return;

    if (item->Skill == 0x14 && g_pCharInfo->can_use_item(item)) { // 0x004bb8e8

        if (g_pCharInfo->SpellBook[gemIndex] != -1) {
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_YOU_ALREADY_HAVE_A_SPELL_IN, 0)); // 0x007f9490; 0x00550efe
            return;
        }

        if (g_pCharInfo->HasSpell(item->SpellIdEx)) { // 0x004b90e4
            build_token_string_PARAM((char*)(buf), (int)(STR_YOU_ALREADY_HAVE_SCRIBED_THE_IN), g_pCharInfo->Inventory[0]->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(buf, 0x108, 1); // 0x00537f99
            return;
        }

        spellIdEx = (int)item->SpellIdEx;
        if (spellIdEx >= 0 && spellIdEx < 0xfa0)
            spell = g_pSpellManager->Spells[spellIdEx];
        else
            spell = g_pSpellManager->DefaultSpell;

        classByte = g_pCharInfo->Class;
        if (spell->ClassLevel[classByte] <= g_pCharInfo->Level) {

            if (spellIdEx >= 0 && spellIdEx < 0xfa0)
                spell = g_pSpellManager->Spells[spellIdEx];
            else
                spell = g_pSpellManager->DefaultSpell;

            classByte = g_pCharInfo->Class;
            if (spell->ClassLevel[classByte] != 0xff) goto success;
        }

        if (spellIdEx >= 0 && spellIdEx < 0xfa0)
            spell = g_pSpellManager->Spells[spellIdEx];
        else
            spell = g_pSpellManager->DefaultSpell;

        classByte = g_pCharInfo->Class;
        if (spell->ClassLevel[classByte] == 0xff) {
            build_token_string_PARAM((char*)(buf), (int)(STR_YOUR_CLASS_CAN_NEVER_USE_THE), g_pCharInfo->Inventory[0]->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(buf, 0x108, 1); // 0x00537f99
            return;
        }

        {
            if (spellIdEx >= 0 && spellIdEx < 0xfa0)
                spell = g_pSpellManager->Spells[spellIdEx];
            else
                spell = g_pSpellManager->DefaultSpell;

            // spellIdEx holds the spell from here on: a separate EQ_Spell* local swaps the address registers of the ClassLevel read (tried)
            if (spellIdEx >= 0 && spellIdEx < 0xfa0)
                spellIdEx = (int)g_pSpellManager->Spells[spellIdEx];
            else
                spellIdEx = (int)g_pSpellManager->DefaultSpell;

            build_token_string_PARAM((char*)(buf), (int)(STR_SPELL_LEVEL_TO_LOW), (char*)((int)_itoa((int)((EQ_Spell*)spellIdEx)->ClassLevel[classByte],
                                  (char*)&g_0x00806154, 10)), spell->Name, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
            g_pEverQuest->dsp_chat(buf, 0x108, 1); // 0x00537f99
            return;
        }

success:
        ScribeIndex = gemIndex;
        {
            MemorizingSpellId = (int)item->SpellIdEx;
            ScribeTicksLeft = 0x5c;

            if (MemorizingSpellId >= 0 && MemorizingSpellId < 0xfa0)
                spellA = g_pSpellManager->Spells[MemorizingSpellId];
            else
                spellA = g_pSpellManager->DefaultSpell;
        }
        build_token_string_PARAM((char*)(buf), (int)(STR_BEGINNING_TO_SCRIBE), spellA->Name, 0, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(buf, 0x108, 1); // 0x00537f99
        return;
    }

    g_pEverQuest->dsp_chat( // 0x005380fd
        g_pStringTable->getString(STR_CANNOT_USE_ITEM, 0)); // 0x007f9490; 0x00550efe
}
#pragma optimize("y", on)
