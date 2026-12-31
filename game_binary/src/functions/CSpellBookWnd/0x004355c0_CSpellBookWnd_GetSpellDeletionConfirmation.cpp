#include "EQ_Spell.h"
#include "StringTable.h"   // the constants this file now names
#include "SpellManager.h"
#include "EQ_PC.h"

// 0x004355c0 CSpellBookWnd_GetSpellDeletionConfirmation
// Mac (__ZN13CSpellBookWnd28GetSpellDeletionConfirmationEi), PPC and MMOBUGS's list (EQClasses.h:4169,
// EQClasses.cpp:2738, right before RequestSpellDeletion 0x004356a1); ours: ConfirmSpellMemorization. It is about
// deletion: for a deletable spell it asks "Are you absolutely sure you want to delete ..." and stores the slot as the
// confirmation dialog's SpellToDelete; the dialog's Yes calls RequestSpellDeletion 0x004356a1.
// Caller: HandleKeys 0x004346af.
extern "C" bool __cdecl IsValidSpellIndex(int);  // 0x004d79ea; IsValidSpellIndex





#pragma optimize("y", off)
#include "CSpellBookWnd.h"
#include "CConfirmationDialog.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void CSpellBookWnd::GetSpellDeletionConfirmation(int spellSlotIndex)   // 0x004355c0
{
    char buffer[1024];

    if (spellSlotIndex < 0 || spellSlotIndex >= 0x100)
        return;

    if (!IsValidSpellIndex(   // 0x004d79ea
            (int)(short)g_pCharInfo->SpellBook[spellSlotIndex]))
        return;

    int spellId = (int)(short)g_pCharInfo->SpellBook[spellSlotIndex];
    short* savedAddr = &g_pCharInfo->SpellBook[spellSlotIndex];

    EQ_Spell* spell;
    if (spellId >= 0 && spellId < 0xFA0)
        spell = g_pSpellManager->Spells[spellId];
    else
        spell = g_pSpellManager->DefaultSpell;

    if (!spell || !(char)spell->Deleteable)
        return;

    spellId = (int)(short)*savedAddr;

    EQ_Spell* spell2;
    if (spellId >= 0 && spellId < 0xFA0)
        spell2 = g_pSpellManager->Spells[spellId];
    else
        spell2 = g_pSpellManager->DefaultSpell;

    build_token_string_PARAM((char*)(buffer), (int)(STR_ARE_YOU_ABSOLUTELY_SURE_YOU_WANT_TO_DELETE_CHARACTERSELECT), spell2->Name, 0, 0, 0, 0, 0, 0, 0, 0);

    g_pConfirmationDialog->Activate(0x22, 0x2710, buffer); // 0x0063d5d4; 0x00415a80
    g_pConfirmationDialog->SpellToDelete = spellSlotIndex;   // 0x0063d5d4
}
#pragma optimize("y", on)
