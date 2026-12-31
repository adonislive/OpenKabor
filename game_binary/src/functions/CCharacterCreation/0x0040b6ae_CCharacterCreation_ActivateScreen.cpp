#include <stdio.h>  // sprintf (the real C runtime header)
#include "CXWnd.h"
#include "CCharacterCreation.h"
#include "CButtonWnd.h"
#include "EQ_PC.h"
// 0x0040b6ae CCharacterCreation_ActivateScreen
// __thiscall this=EBX, RET 4, large frame 0x1114 -> __chkstk
#pragma optimize("y", off)


#include "CXStr.h"

#include "CStmlWnd.h"
#include "EQMisc.h"   // the viewport / container aliases

struct LabelObj_cc {
    short value;   // 0x0
};

struct CXRect_cc { int left, top, right, bottom; };


struct RB_cc { int r, b; };




void CCharacterCreation::ActivateScreen(int screenIndex)   // 0x0040b6ae
{
    char charCreateTextBuffer[4096];
    char textBuffer[256];

    if (screenIndex < 0 || screenIndex >= 4)
        screenIndex = 0;

    if (screenIndex != CurrentScreen) {
        if ((CXWnd*)CharacterCreationScreen[CurrentScreen] != 0)
            ((CXWnd*)((CXWnd*)CharacterCreationScreen[CurrentScreen]))->Show(0, 1); // 0x00572310
        CurrentScreen = screenIndex;
    }

    switch (CurrentScreen) {
    case 0:
        {
            int i = 0;
            int n = 7;
            do {
                if (StatDisplayButton[i] != 0) {
                    short v = ((LabelObj_cc*)StatPtrs[i])->value;
                    sprintf(textBuffer, "%d", v);  // 0x005c5f6c; 0x005fb348
                    StatDisplayButton[i]->SetWindowTextA(CXStr(textBuffer));
                }
                i++;
                n--;
            } while (n != 0);
        }
        break;
    case 2:
        InitStartingCities(); // 0x0040bd23
        break;
    case 3:
        if (WelcomeText != 0) {
            char* text = (char*)GetCharCreateText(charCreateTextBuffer,   // 0x0040ccf2 (definer returns int*)
                                      (unsigned short)NewPC->Race - 1,
                                      (unsigned char)NewPC->Class - 1,
                                      Deity, PreviousCityId);
            WelcomeText->SetSTMLTextWithoutHistory(CXStr(text)); // 0x00589010
        }
        break;
    }

    if ((CXWnd*)CharacterCreationScreen[CurrentScreen] != 0) {
        CXRect_cc rect;
        int vpx = g_viewport_right;
        int vpy = (short)g_viewport_bottom;   // 0x0079854e
        rect.top = 0;
        rect.left = 0;
        rect.right = vpx;
        rect.bottom = vpy;
        ((CXWnd*)(this))->MoveAndInvalidate(*(CXRect*)&(rect)); // 0x00573600

        int cs = CurrentScreen;
        int rRight, rBottom;
        if (cs != 0) { rRight = 0x280; rBottom = 0x1e0; }
        else { rBottom = vpy; rRight = vpx; }
        RB_cc rbv;
        rbv.r = rRight;
        rbv.b = rBottom - 0x28;
        *(RB_cc*)&rect.right = rbv;
        ((CXWnd*)((CXWnd*)CharacterCreationScreen[cs]))->MoveAndInvalidate(*(CXRect*)&(rect)); // 0x00573600

        if (CurrentScreen != 0 && (short)g_viewport_bottom != 0x1e0)   // 0x0079854e
            ((CXWnd*)((CXWnd*)CharacterCreationScreen[CurrentScreen]))->Center(); // 0x00574a80

        if (CurrentScreen == 0) {
            screenIndex = (short)g_viewport_bottom - 0x28;   // 0x0079854e
            if ((CXWnd*)CharacterCreationScreen0c != 0) {
                int p30 = ((CXWnd*)CharacterCreationScreen0c)->Location.left;
                rect.top = 0;
                int d = p30 - ((CXWnd*)CharacterCreationScreen0c)->Location.right;
                int lf = (d + g_viewport_right) / 2;
                CXWnd* w1 = (CXWnd*)((char*)(CXWnd*)CharacterCreationScreen0c
                             + (int)((char*)&rect - (char*)&rect));
                int wr = w1->Location.right - w1->Location.left;
                rect.left = lf;
                rect.right = wr + lf;
                rect.bottom = ((CXWnd*)CharacterCreationScreen0c)->Location.bottom - ((CXWnd*)CharacterCreationScreen0c)->Location.top;
                ((CXWnd*)CharacterCreationScreen0c)->MoveAndInvalidate(*(CXRect*)&(rect)); // 0x00573600
            }
            if ((CXWnd*)CharacterCreationScreen0a != 0) {
                int r38 = ((CXWnd*)CharacterCreationScreen0a)->Location.right;
                rect.left = 0;
                rect.right = r38 - ((CXWnd*)CharacterCreationScreen0a)->Location.left;
                int deltaHeight = ((CXWnd*)CharacterCreationScreen0a)->Location.top - ((CXWnd*)CharacterCreationScreen0a)->Location.bottom;
                int nt = (deltaHeight + screenIndex) / 2;
                CXWnd* w2 = (CXWnd*)((char*)(CXWnd*)CharacterCreationScreen0a
                             + (int)((char*)&rect - (char*)&rect));
                int hb = w2->Location.bottom - w2->Location.top;
                rect.top = nt;
                rect.bottom = hb + nt;
                ((CXWnd*)CharacterCreationScreen0a)->MoveAndInvalidate(*(CXRect*)&(rect)); // 0x00573600
            }
            if ((CXWnd*)CharacterCreationScreen0b != 0) {
                rect.right = g_viewport_right;
                rect.left = (((CXWnd*)CharacterCreationScreen0b)->Location.left - ((CXWnd*)CharacterCreationScreen0b)->Location.right) + g_viewport_right;
                int heightDelta2 = ((CXWnd*)CharacterCreationScreen0b)->Location.top - ((CXWnd*)CharacterCreationScreen0b)->Location.bottom;
                int nt2 = (heightDelta2 + screenIndex) / 2;
                CXWnd* w3 = (CXWnd*)((char*)(CXWnd*)CharacterCreationScreen0b
                             + (int)((char*)&rect - (char*)&rect));
                int hb2 = w3->Location.bottom - w3->Location.top;
                rect.top = nt2;
                rect.bottom = hb2 + nt2;
                ((CXWnd*)CharacterCreationScreen0b)->MoveAndInvalidate(*(CXRect*)&(rect)); // 0x00573600
            }
        }

        ((CXWnd*)((CXWnd*)CharacterCreationScreen[CurrentScreen]))->Show(1, 1); // 0x00572310
        WindowStyleFlags |= 0x400;
    }
}
#pragma optimize("y", on)
