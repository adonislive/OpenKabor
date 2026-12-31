struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT*, int, int, int, int);
extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype; including <string.h> here moved registers, byte diff at +0x075c)


#include "CDisplay.h"   // here, not first: where this file's g_pDisplay declaration sits (an earlier one changes the code, measured)


#include "EQ_CharCreateS.h"


#include "StringTable.h"
// 0x0043fdd4
EQ_CharCreateS::EQ_CharCreateS()
{
    WaitingForApproval = 0;
    Active = 1;
    NeedsFullRedraw = 0;
    Unknown1BE4 = 1;
    MouseDown = 0;
    FeatureType = 0;
    StartCity = 1;
    Unknown1BAE |= (short)0xffff;
    StatDirection = 1;
    Unknown1BB0 = (short)0xffff;
    PressedButton = (short)0xffff;
    Face = 0;
    ClassIndex = 0;
    Gender = 0;   // GENDER_MALE. Left on purpose (measured): including EQ_Character.h for the name changes this function's code, at any position
    SelectedStat = 0;
    EyeColor1 = 0;
    EyeColor2 = 0;
    HairStyle = 0;
    BeardStyle = 0;
    HairColor = 0;
    BeardColor = 0;
    FaceVariant = 0;
    BeardType = 0;
    Page = 0;
    Deity = 0;
    Unknown1BAC = 0;
    AlignmentDragging = 0;
    Unknown1BBC = 0;
    RaceIndex = 0;
    Unknown19A4 = 0x38;
    PointsLeft = 0x32;
    StartingPoints = 0x32;
    ApprovalRequested = 0;
    ExitRequested = 0;
    CreationState = 0;

    SetRect((RECT*)DestRect, 0, 0, 0x280, 0x1e0);
    SetRect((RECT*)SourceRect, 0, 0, 0x280, 0x1e0);
    Buttons = 0;
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70

    if (g_pDisplay->BmpWad[5] != 0)
        strcpy(BitmapFile, "ccreate1l.bmp");  // 0x005c63c0; 0x005feb60
    else if (g_pDisplay->BmpWad[2] != 0)
        strcpy(BitmapFile, "ccreate1b.bmp");  // 0x005c63c0; 0x005feb50
    else
        strcpy(BitmapFile, "ccreate.bmp");  // 0x005c63c0; 0x005feb44

    load(0, 0);   // 0x0046a1b6
    EQ_CharCreateS::DefineImages();   // qualified: a direct call, as eqgame's (the method is virtual now)   // 0x00440de0

    SetRect((RECT*)ButtonRects[0], 0x181, 0xd, 0x1dc, 0x28);
    SetRect((RECT*)ButtonRects[1], 0x181, 0x2e, 0x1dc, 0x49);
    SetRect((RECT*)ButtonRects[2], 0x181, 0x4f, 0x1dc, 0x6a);
    SetRect((RECT*)ButtonRects[3], 0x181, 0x6f, 0x1dc, 0x8a);
    SetRect((RECT*)ButtonRects[4], 0x181, 0x8f, 0x1dc, 0xaa);
    SetRect((RECT*)ButtonRects[5], 0x181, 0xb0, 0x1dc, 0xcb);
    SetRect((RECT*)ButtonRects[6], 0x181, 0xd1, 0x1dc, 0xec);
    SetRect((RECT*)ButtonRects[7], 0x181, 0xf2, 0x1dc, 0x10d);
    SetRect((RECT*)ButtonRects[8], 0x181, 0x113, 0x1dc, 0x12e);
    SetRect((RECT*)ButtonRects[9], 0x181, 0x133, 0x1dc, 0x14e);
    SetRect((RECT*)ButtonRects[10], 0x181, 0x153, 0x1dc, 0x16e);
    SetRect((RECT*)ButtonRects[11], 0x181, 0x174, 0x1dc, 0x18f);
    SetRect((RECT*)ButtonRects[12], 0x181, 0x195, 0x1dc, 0x1b0);
    SetRect((RECT*)ButtonRects[13], 0x181, 0x1b6, 0x1dc, 0x1d1);
    SetRect((RECT*)ButtonRects[14], 0x228, 0x58, 0x234, 0x65);
    SetRect((RECT*)ButtonRects[15], 0x261, 0x58, 0x26d, 0x65);
    SetRect((RECT*)ButtonRects[16], 0x228, 0x81, 0x234, 0x8e);
    SetRect((RECT*)ButtonRects[17], 0x261, 0x81, 0x26d, 0x8e);
    SetRect((RECT*)ButtonRects[18], 0x228, 0xaa, 0x234, 0xb7);
    SetRect((RECT*)ButtonRects[19], 0x261, 0xaa, 0x26d, 0xb7);
    SetRect((RECT*)ButtonRects[20], 0x228, 0xd3, 0x234, 0xe0);
    SetRect((RECT*)ButtonRects[21], 0x261, 0xd3, 0x26d, 0xe0);
    SetRect((RECT*)ButtonRects[22], 0x228, 0xfc, 0x234, 0x109);
    SetRect((RECT*)ButtonRects[23], 0x261, 0xfc, 0x26d, 0x109);
    SetRect((RECT*)ButtonRects[24], 0x228, 0x125, 0x234, 0x132);
    SetRect((RECT*)ButtonRects[25], 0x261, 0x125, 0x26d, 0x132);
    SetRect((RECT*)ButtonRects[26], 0x228, 0x14e, 0x234, 0x15b);
    SetRect((RECT*)ButtonRects[27], 0x261, 0x14e, 0x26d, 0x15b);
    SetRect((RECT*)ButtonRects[28], 0x231, 0x1b6, 0x26c, 0x1d1);
    SetRect((RECT*)ButtonRects[29], 0x1e8, 0x1b6, 0x223, 0x1d1);
    SetRect((RECT*)ButtonRects[30], 0x1f7, 0x196, 0x25b, 0x1a7);
    SetRect((RECT*)ButtonRects[31], 0xe, 0xe, 0x69, 0x29);
    SetRect((RECT*)ButtonRects[32], 0xe, 0x2f, 0x69, 0x4a);
    SetRect((RECT*)ButtonRects[33], 0xe, 0x50, 0x69, 0x6b);
    SetRect((RECT*)ButtonRects[34], 0xe, 0x70, 0x69, 0x8b);
    SetRect((RECT*)ButtonRects[35], 0xe, 0x90, 0x69, 0xab);
    SetRect((RECT*)ButtonRects[36], 0xe, 0xb1, 0x69, 0xcc);
    SetRect((RECT*)ButtonRects[37], 0xe, 0xd2, 0x69, 0xed);
    SetRect((RECT*)ButtonRects[38], 0xe, 0xf3, 0x69, 0x10e);
    SetRect((RECT*)ButtonRects[39], 0xe, 0x114, 0x69, 0x12f);

    if (g_pDisplay->BmpWad[5] != 0) {
        SetRect((RECT*)ButtonRects[0], 0x181, 0xd, 0x1dc, 0x28);
        SetRect((RECT*)ButtonRects[49], 0x181, 0x2a, 0x1dc, 0x45);
        {
            int y = 0x47;
            int i = 1;
            int c = 0xd;
            do {
                SetRect((RECT*)ButtonRects[i], 0x181, y, 0x1dc, y + 0x1b);
                i++;
                y += 0x1d;
                c--;
            } while (c != 0);
        }
        SetRect((RECT*)ButtonRects[30], 0x1f7, 0x19e, 0x25b, 0x1af);
        {
            int x = 0xd;
            int i = 31;
            int c = 0x9;
            do {
                SetRect((RECT*)ButtonRects[i], 0xe, x, 0x69, x + 0x1b);
                i++;
                x += 0x1d;
                c--;
            } while (c != 0);
        }
        SetRect((RECT*)ButtonRects[46], 0xe, 0x112, 0x69, 0x12d);
        SetRect((RECT*)ButtonRects[40], 0xe, 0x12f, 0x69, 0x14a);
        SetRect((RECT*)ButtonRects[41], 0xe, 0x14c, 0x69, 0x167);
        SetRect((RECT*)ButtonRects[48], 0xe, 0x169, 0x69, 0x184);
        SetRect((RECT*)ButtonRects[42], 0xe, 0x186, 0x69, 0x1a1);
        SetRect((RECT*)ButtonRects[43], 0x54, 0x1b5, 0x60, 0x1c2);
        SetRect((RECT*)ButtonRects[44], 0x54, 0x1c5, 0x60, 0x1d2);
        SetRect((RECT*)ButtonRects[47], 0x1d6, 0xf6, 0x223, 0x114);
        SetRect((RECT*)ButtonRects[88], 0x13a, 0x14, 0x176, 0x30);
        {
            int t = ButtonRects[88][3];
            SetRect((RECT*)ButtonRects[89], 0x13a, t + 1, 0x176, t + 0x1d);
        }
        {
            int t = ButtonRects[89][3];
            SetRect((RECT*)ButtonRects[90], 0x13a, t + 1, 0x176, t + 0x1d);
        }
        {
            int t = ButtonRects[90][3];
            SetRect((RECT*)ButtonRects[91], 0x13a, t + 1, 0x176, t + 0x1d);
        }
        SetRect((RECT*)ButtonRects[92], 0xb4, 0x37, 0xd4, 0x57);
        SetRect((RECT*)ButtonRects[93], 0x118, 0x37, 0x138, 0x57);
    } else {
        if (g_pDisplay->BmpWad[2] != 0) {
            SetRect((RECT*)ButtonRects[46], 0xe, 0x134, 0x69, 0x14f);
            SetRect((RECT*)ButtonRects[40], 0xe, 0x154, 0x69, 0x16f);
            SetRect((RECT*)ButtonRects[41], 0xe, 0x175, 0x69, 0x190);
            SetRect((RECT*)ButtonRects[42], 0xe, 0x196, 0x69, 0x1b1);
            SetRect((RECT*)ButtonRects[43], 0x53, 0x1b6, 0x5f, 0x1c3);
            SetRect((RECT*)ButtonRects[44], 0x53, 0x1c6, 0x5f, 0x1d3);
            SetRect((RECT*)ButtonRects[47], 0x1d6, 0xf6, 0x223, 0x114);
        } else {
            SetRect((RECT*)ButtonRects[40], 0xe, 0x134, 0x69, 0x14f);
            SetRect((RECT*)ButtonRects[41], 0xe, 0x154, 0x69, 0x16f);
            SetRect((RECT*)ButtonRects[42], 0xe, 0x175, 0x69, 0x190);
            SetRect((RECT*)ButtonRects[43], 0x59, 0x1a0, 0x65, 0x1ad);
            SetRect((RECT*)ButtonRects[44], 0x59, 0x1b9, 0x65, 0x1c6);
        }
    }

    SetRect((RECT*)ButtonRects[45], 0xd8, 0x14, 0x113, 0x2f);
    {
        int y = 0x1d;
        int i = 50;
        int c = 0x11;
        do {
            SetRect((RECT*)ButtonRects[i], 0x20, y, 0xe6, y + 0x15);
            i++;
            y += 0x19;
            c--;
        } while (c != 0);
    }
    SetRect((RECT*)ButtonRects[67], 0x1b3, 0x185, 0x1bd, 0x18f);
    SetRect((RECT*)ButtonRects[68], 0x162, 0x186, 0x173, 0x190);
    SetRect((RECT*)ButtonRects[69], 0x1f5, 0x186, 0x206, 0x190);
    SetRect((RECT*)ButtonRects[70], 0xb4, 0x14, 0xd4, 0x34);
    SetRect((RECT*)ButtonRects[71], 0x118, 0x14, 0x138, 0x34);
    SetRect((RECT*)ButtonRects[72], 0x1c8, 0x173, 0x1d2, 0x184);
    SetRect((RECT*)ButtonRects[73], 0x1c8, 0x1b9, 0x1d2, 0x1ca);
    SetRect((RECT*)ButtonRects[74], 0x32, 0x9e, 0x76, 0xbc);
    SetRect((RECT*)ButtonRects[75], 0x94, 0x91, 0xda, 0xb0);
    SetRect((RECT*)ButtonRects[76], 0xbc, 0x2d, 0xf8, 0x4b);
    SetRect((RECT*)ButtonRects[77], 0xe6, 0x72, 0x14a, 0x90);
    SetRect((RECT*)ButtonRects[78], 0x111, 0x91, 0x16a, 0xb0);
    SetRect((RECT*)ButtonRects[79], 0x128, 0x52, 0x16b, 0x70);
    SetRect((RECT*)ButtonRects[80], 0x118, 0x11c, 0x154, 0x13b);
    SetRect((RECT*)ButtonRects[81], 0xc8, 0xe1, 0x109, 0xff);
    SetRect((RECT*)ButtonRects[82], 0x16c, 0x96, 0x1bd, 0xb4);
    SetRect((RECT*)ButtonRects[83], 0x1c2, 0x84, 0x21a, 0xa2);
    SetRect((RECT*)ButtonRects[84], 0x209, 0x74, 0x261, 0x92);
    SetRect((RECT*)ButtonRects[85], 0x203, 0xc0, 0x250, 0xde);
    SetRect((RECT*)ButtonRects[86], 0x1e8, 0x1b6, 0x224, 0x1d2);
    SetRect((RECT*)ButtonRects[87], 0x231, 0x1b6, 0x26d, 0x1d2);

    char* p = g_pStringTable->getString(STR_AGNOSTIC_CHARCREATE, 0); // 0x007f9490; 0x00550efe
    strcpy(DeityNames[0], p);  // 0x005c63c0
    strcpy(DeityNames[1], g_pStringTable->getString(STR_THE_PLAGUEBRINGER, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[2], g_pStringTable->getString(STR_THE_KING_OF_THIEVES, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[3], g_pStringTable->getString(STR_THE_FACELESS, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[4], g_pStringTable->getString(STR_THE_PRINCE_OF_HATE, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[5], g_pStringTable->getString(STR_THE_RAINKEEPER, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[6], g_pStringTable->getString(STR_THE_QUEEN_OF_LOVE, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[7], g_pStringTable->getString(STR_THE_LIGHTBEARER, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[8], g_pStringTable->getString(STR_THE_PRIME_HEALER, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[9], g_pStringTable->getString(STR_THE_OCEANLORD, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[10], g_pStringTable->getString(STR_THE_TRANQUIL, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[11], g_pStringTable->getString(STR_THE_BURNING_PRINCE, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[12], g_pStringTable->getString(STR_THE_DUKE_OF_BELOW, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[13], g_pStringTable->getString(STR_THE_SIX_HAMMERS, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[14], g_pStringTable->getString(STR_THE_MOTHER_OF_ALL, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[15], g_pStringTable->getString(STR_THE_WURMQUEEN, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe
    strcpy(DeityNames[16], g_pStringTable->getString(STR_THE_WARLORD, 0)); // 0x007f9490; 0x005c63c0; 0x00550efe

    this->EQ_CharCreateS::Activate();   // 0x00440b3d (the slot-1 Activate, called directly)
}
