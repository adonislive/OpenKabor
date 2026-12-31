#include "EqSoundManager.h"
// 0x0046a224 EQ_Overlay_MouseUp
#include "CDisplay.h"
#include "EQ_Button.h"
extern "C" __declspec(dllimport) int __stdcall PtInRect(int*, int, int); // 0x005e32a8 PtInRect
extern int g_0x0063b364;

#include "EQ_Overlay.h"

int EQ_Overlay::MouseUp(short mouseButton, short mouseX, short mouseY)   // 0x0046a224
{
    if (!IsActive())
        return 0;

    int pt[2];
    pt[0] = (int)mouseX;
    pt[1] = (int)mouseY;

    if (!PtInRect(DestRect, pt[0], pt[1]) && !IgnoreBounds) // 0x005e32a8
        return 0;

    EQ_Button* btn = Buttons;
    while (btn) {
        if (btn->handleMouseClickInButtonRect(pt)) { // 0x0043fd75
            if (btn->Priority == -1 || HighestButton(btn, pt)) {   // 0x0046a1ef
                short id = btn->Id;
                ProcessButton(mouseButton, id);

                unsigned int timer = g_pDisplay->GameTimeMs;
                if ((timer - (unsigned int)g_0x0063b364) > 500) {
                    g_pEqSoundManager->WavePlay(0x8e, 0); // 0x004d518b
                    g_0x0063b364 = g_pDisplay->GameTimeMs;
                }
                return 1;
            }
        }
        btn = btn->Next;
    }
    return 0;
}

// the second functions at 0x0046a224 -- CEverQuest::LMouseDown 0x005465aa (Ov3) and CEverQuest::LMouseUp 0x00531614 (Ov) call
// a distinct function here at the identical tails they keep apart (one name lets c2 merge them; identical code folded at one address);
// the callers' stand-in names, the definer's parameters, the same code; fold lines
struct Ov3 : EQ_Overlay {
    int MouseUp(short mouseButton, short mouseX, short mouseY);   // 0x0046a224
};
int Ov3::MouseUp(short mouseButton, short mouseX, short mouseY)   // 0x0046a224
{
    if (!IsActive())
        return 0;

    int pt[2];
    pt[0] = (int)mouseX;
    pt[1] = (int)mouseY;

    if (!PtInRect(DestRect, pt[0], pt[1]) && !IgnoreBounds) // 0x005e32a8
        return 0;

    EQ_Button* btn = Buttons;
    while (btn) {
        if (btn->handleMouseClickInButtonRect(pt)) { // 0x0043fd75
            if (btn->Priority == -1 || HighestButton(btn, pt)) {   // 0x0046a1ef
                short id = btn->Id;
                ProcessButton(mouseButton, id);

                unsigned int timer = g_pDisplay->GameTimeMs;
                if ((timer - (unsigned int)g_0x0063b364) > 500) {
                    g_pEqSoundManager->WavePlay(0x8e, 0); // 0x004d518b
                    g_0x0063b364 = g_pDisplay->GameTimeMs;
                }
                return 1;
            }
        }
        btn = btn->Next;
    }
    return 0;
}

struct Ov : EQ_Overlay {
    int MouseUp(short mouseButton, short mouseX, short mouseY);   // 0x0046a224
};
int Ov::MouseUp(short mouseButton, short mouseX, short mouseY)   // 0x0046a224
{
    if (!IsActive())
        return 0;

    int pt[2];
    pt[0] = (int)mouseX;
    pt[1] = (int)mouseY;

    if (!PtInRect(DestRect, pt[0], pt[1]) && !IgnoreBounds) // 0x005e32a8
        return 0;

    EQ_Button* btn = Buttons;
    while (btn) {
        if (btn->handleMouseClickInButtonRect(pt)) { // 0x0043fd75
            if (btn->Priority == -1 || HighestButton(btn, pt)) {   // 0x0046a1ef
                short id = btn->Id;
                ProcessButton(mouseButton, id);

                unsigned int timer = g_pDisplay->GameTimeMs;
                if ((timer - (unsigned int)g_0x0063b364) > 500) {
                    g_pEqSoundManager->WavePlay(0x8e, 0); // 0x004d518b
                    g_0x0063b364 = g_pDisplay->GameTimeMs;
                }
                return 1;
            }
        }
        btn = btn->Next;
    }
    return 0;
}
