#include "CDisplay.h"
#include "CButtonWnd.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "CSpellGemWnd.h"
#include "CPetInfoWnd.h"
#include "CActionsWnd.h"
// 0x00418abb CCursorAttachment_Activate

#include "CXWndManager.h"

#include "EQMisc.h"   // EQSOCIAL, g_Socials

extern "C" bool IsValidSpellIndex(int);   // 0x004d79ea; IsValidSpellIndex (cdecl)

#include "CXStr.h"
#include "CXWnd.h"
#include "CSidlManager.h"
#include "CCursorAttachment.h"
#include "CQuantityWnd.h"
#include "CTextureAnimation.h"
#include "CStaticAnimationTemplate.h"   // Anim / Anim2 and their Animation



#include "StringTable.h"
  // getString



// 0x00418abb
void CCursorAttachment::Activate(CTextureAnimation* p1, int type, int index, int p4)   // 0x00418abb (CTextureAnimation*: Mac, PPC, MMOBUGS's list; ours was TexAnim*, an empty stand-in)
{
    CStaticAnimationTemplate* p14c;
    CTextureAnimation* m64;
    CQuantityWnd* q = g_pQuantityWnd;   // 0x0063d658
    if (q && q->Activated)
        q->Deactivate();   // slot 34

    CXStr* s144 = &ButtonText;
    if (s144->rep)
        (s144)->FreeRep(s144->rep); // 0x00575dc0
    s144->rep = 0;

    if (SpellGem)
        ((CXWnd*)(SpellGem))->Show(0, 1); // 0x00572310

    p14c = Anim;
    if (!p14c) goto L4190a8;
    m64 = p14c->Animation;
    if (!m64) goto L4190a8;

    if (p1 != 0 && type != 8) {
        m64->operator=(*p1); // 0x00404079
        goto L419082;
    }

    if (type == 3) {
        CDisplay* disp = g_pDisplay;
        unsigned int flag = disp->CursorMoneyType;
        switch (flag) {
            case 1: p4 = g_pCharInfo->CursorPlatinum; break;
            case 2: p4 = g_pCharInfo->CursorGold; break;
            case 3: p4 = g_pCharInfo->CursorSilver; break;
            case 4: p4 = g_pCharInfo->CursorCopper; break;
        }
        if (p4 < 1) {
            disp->CursorMoneyType = 0;
            goto L4190f4;
        }
        CTextureAnimation* animId = (g_pSidlManager->FindAnimation((const char*)"A_DragItem")); // 0x00809dbc; 0x0059b290; 0x005fcb00
        (&Anim->Animation->operator=(*animId)); // 0x00404079
        Anim->Animation->SetCurCell(g_pDisplay->CursorMoneyType + 0x8f); // 0x00596430
        goto L419087;
    } else if (type == 2) {
        if (g_pCharInfo->Inventory[0] == 0) goto L4190f4;
        CTextureAnimation* animId = (g_pSidlManager->FindAnimation((const char*)"A_DragItem")); // 0x00809dbc; 0x0059b290; 0x005fcb00
        (&Anim->Animation->operator=(*animId)); // 0x00404079
        int cell = g_pCharInfo->Inventory[0]->IconID - 0x1f4;
        if (cell < 0) goto L4190f4;
        Anim->Animation->SetCurCell(cell); // 0x00596430
        EQ_Equipment* item = (EQ_Equipment*)(g_pCharInfo->Inventory[0]);
        if (item->Type == 0 && IsStackable(item) != 0) {   // 0x004f0bd4
            p4 = ((int)item->StackCount - 1) / (int)item->MaxCharges + 1;
        }
        goto L419087;
    } else if (type == 4) {
        CTextureAnimation* animId = (g_pSidlManager->FindAnimation("A_SquareBtnNormal")); // 0x00809dbc; 0x0059b290; 0x005fcc08
        (&Anim->Animation->operator=(*animId)); // 0x00404079
        if (index < 0x78) {
            s144->operator=(g_Socials[index % 0xc + index / 0xc * 0xc].Name); // 0x00576190
            goto L419087;
        }
        if (index <= 0) goto L419087;
        if (index >= 0xe3) goto L419087;
        if (g_pAltAdvManager->Abilities[(short)(index - 0x78)]->ShortLabel1Id > 0) {
            char* s = g_pStringTable->getString(g_pAltAdvManager->Abilities[(short)(index - 0x78)]->ShortLabel1Id, 0); // 0x007f9490; 0x00550efe
            s144->operator=(s); // 0x00576190
        }
        if (g_pAltAdvManager->Abilities[(short)(index - 0x78)]->ShortLabel2Id > 0) {
            s144->operator+=(" "); // 0x00577310; 0x005fbefc
            int aav = g_pAltAdvManager->Abilities[(short)(index - 0x78)]->ShortLabel2Id;
            char* s2 = g_pStringTable->getString(aav, 0); // 0x007f9490; 0x00550efe
            s144->operator+=(s2); // 0x00577310
        }
        goto L419087;
    } else if (type >= 5 && type <= 7) {
        CTextureAnimation* animId = (g_pSidlManager->FindAnimation("A_SquareBtnNormal")); // 0x00809dbc; 0x0059b290; 0x005fcc08
        (&Anim->Animation->operator=(*animId)); // 0x00404079
        if (type == 5 && index == 0xa) {
            s144->operator=("Spells"); // 0x00576190; 0x005fcc00
            goto L419087;
        }
        int btn;
        switch (type) {
            case 5: btn = (int)g_pActionsWnd->GetMenuBtn(index); break; // 0x00403044
            case 6: btn = (int)g_pActionsWnd->GetAbilityBtn(index); break;
            case 7: btn = (int)g_pActionsWnd->GetCombatBtn(index); break; // 0x00403036
            default: goto L418e61;
        }
        if (btn != 0) {
            s144->operator=(*(CXStr*)&(((CXWnd*)btn)->GetWindowTextA())); // 0x00576140
            goto L419082;
        }
L418e61:
        s144->operator=("Unknown"); // 0x00576190; 0x005fcbf8
        goto L419082;
    } else if (type == 8) {
        if (p1 != 0) (&m64->operator=(*p1)); // 0x00404079
        if (Anim2 == 0) goto L4190a8;
        CTextureAnimation* m8 = Anim2->Animation;
        if (m8 == 0) goto L4190a8;
        if (g_pCharInfo->Inventory[index] == 0) {
            m8->operator=(*Anim->Animation); // 0x00404079
            goto L4190a8;
        }
        CTextureAnimation* animId = (g_pSidlManager->FindAnimation((const char*)"A_DragItem")); // 0x00809dbc; 0x0059b290; 0x005fcb00
        (&Anim2->Animation->operator=(*animId)); // 0x00404079
        int cell = g_pCharInfo->Inventory[index]->IconID - 0x1f4;
        if (cell < 0) goto L4190f4;
        Anim2->Animation->SetCurCell(cell); // 0x00596430
        goto L4190a8;
    } else if (type == 9) {
        unsigned int color = 0xff000000;
        int gaugeDefault = -1 + (int)((char*)&gaugeDefault - (char*)&gaugeDefault);
        int gaugeVal;
        if (IsValidSpellIndex(g_pCharInfo->MemorizedSpell[index])) {   // 0x004d79ea
            int sid2 = g_pCharInfo->MemorizedSpell[index];
            EQ_Spell* spell;
            if (sid2 < 0 || sid2 >= 0xfa0) spell = g_pSpellManager->DefaultSpell;
            else spell = g_pSpellManager->Spells[sid2];
            gaugeVal = spell->Icon;
            switch (spell->TargetType) {
                case 0: case 1: case 5: case 7: case 9: case 0xa: case 0xb: case 0xc:
                case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x13:
                case 0x14: case 0x1b:
                    color = 0xffde2121; break;
                case 6:
                    color = 0xffcede29; break;
                case 8: case 0x15: case 0x16: case 0x17: case 0x1c: case 0x1e:
                    color = ((unsigned int)spell->AoeDuration < 0xbb8) ? 0xff42de63 : 0xffde7b21;
                    break;
                case 2: case 4: case 0x18: case 0x19: case 0x1a: case 0x1d: case 0x1f:
                    color = 0xff5242de; break;
                case 3: case 0x28: case 0x29:
                    color = 0xff9c31de; break;
            }
        } else {
            gaugeVal = gaugeDefault;
        }
        if (SpellGem) {
            SpellGem->SetSpellIconIndex(gaugeVal); // 0x005a5f60
            SpellGem->SetSpellGemTint(color); // 0x005a5fa0
            ((CXWnd*)(SpellGem))->Show(1, 1); // 0x00572310
        }
        Anim->Animation->Reset();   // 0x004194dd
        goto L419087;
    } else if (type == 10) {
        CTextureAnimation* animId = (g_pSidlManager->FindAnimation("A_SquareBtnNormal")); // 0x00809dbc; 0x0059b290; 0x005fcc08
        (&Anim->Animation->operator=(*animId)); // 0x00404079
        int btn = (int)g_pPetInfoWnd->GetButton(index); // 0x0042d134
        ((CXStr*)((int)s144))->PrintString("Pet %s", ((CXStr*)(&((CXWnd*)btn)->GetWindowTextA()))->operator char*()); // 0x00577e80 ; 0x00578110; 0x005fcbf0
        goto L419082;
    } else {
        goto L4190f4;
    }

L419082:
    if (type == 8) goto L4190a8;
L419087:
    if (Anim2 && Anim2->Animation) {
L419098:
        (&Anim2->Animation->operator=(*Anim->Animation)); // 0x00404079
    }
L4190a8:
    AttachType = type;
    Index = index;
    Quantity = p4;
    ((CXWnd*)this)->Show(1, 1); // 0x00572310
    ((CXWnd*)this)->BringToFront(1); // 0x00573a80
    Activated = 1;
    {
        CXPoint pt = g_pCXWndManager->AbsMouse;   // 0x00809db4
        pt.x++;
        pt.y++;
        ((CXWnd*)this)->Move(pt); // 0x00573560
    }
L4190f4:
    return;
}
