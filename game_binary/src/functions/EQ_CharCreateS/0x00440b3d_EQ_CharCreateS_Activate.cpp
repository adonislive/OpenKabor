#include "CDisplay.h"

// 0x00440b3d EQ_CharCreateS_Activate
// Mac (__ZN14EQ_CharCreateS8ActivateEv) and PPC (Activate__14EQ_CharCreateSFv) name it as our code does (EQ_Overlay
// slot 1); the file was ours, EQ_Overlay/..._EQ_Overlay_InitializeCharacterCreationButtons, in EQ_Overlay's folder.

#include "EQ_Overlay.h"
#include "EQ_CharCreateS.h"

// 0x00440b3d
void EQ_CharCreateS::Activate()   // was void stub_iccb::g_0x00440b3d() (EQ_Overlay slot 1)
{
    DelButtons(); // 0x0046a4a6
    short page = Page;
    Active = 1;
    Buttons = 0;
    switch (page) {
    case 0:
    {
        short i = 0;
        do {
            AddButton(i, ButtonRects[i], -1, -1, 0, 0); // 0x0046a401
            i++;
        } while (i < 0x2E);
        CDisplay* cdisplay = g_pDisplay;
        if (cdisplay->BmpWad[2] || cdisplay->BmpWad[5]) {
            AddButton(0x2E, ButtonRects[0x2E], -1, -1, 0, 0); // 0x0046a401
            if (g_pDisplay->BmpWad[5]) {
                AddButton(0x30, ButtonRects[0x30], -1, -1, 0, 0); // 0x0046a401
                AddButton(0x31, ButtonRects[0x31], -1, -1, 0, 0); // 0x0046a401
            }
        }
        AddButton(0x46, ButtonRects[0x46], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x47, ButtonRects[0x47], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x58, ButtonRects[0x58], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x59, ButtonRects[0x59], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x5a, ButtonRects[0x5a], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x5b, ButtonRects[0x5b], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x5c, ButtonRects[0x5c], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x5d, ButtonRects[0x5d], -1, -1, 0, 0); // 0x0046a401
        break;
    }
    case 1:
    {
        short i = 0x32;
        do {
            AddButton(i, ButtonRects[i], -1, -1, 0, 0); // 0x0046a401
            i++;
        } while (i < 0x43);
        AddButton(0x1C, ButtonRects[0x1C], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x1D, ButtonRects[0x1D], -1, -1, 0, 0); // 0x0046a401
        AlignmentThumbRect = 0;
        break;
    }
    case 2:
    {
        AddButton(0x1C, ButtonRects[0x1C], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x1D, ButtonRects[0x1D], -1, -1, 0, 0); // 0x0046a401
        short i = 0x48;
        do {
            AddButton(i, ButtonRects[i], -1, -1, 0, 0); // 0x0046a401
            i++;
        } while (i <= 0x55);
        if (!g_pDisplay->BmpWad[2])
            break;
        AddButton(0x2F, ButtonRects[0x2F], -1, -1, 0, 0); // 0x0046a401
        break;
    }
    case 3:
        AddButton(0x56, ButtonRects[0x56], -1, -1, 0, 0); // 0x0046a401
        AddButton(0x57, ButtonRects[0x57], -1, -1, 0, 0); // 0x0046a401
        break;
    }
}
