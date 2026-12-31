#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004829db EQ_Main_drawPolys
// thiscall, this=ESI, void return. 13 HUD-bg blocks. Scalars declared first.
// -229B = store-base coalescing (lea eax + 2B stores) in 11 of 13 blocks; blocks 1/4 escape
// (block1 ordinal, block4 FPU pressure). LEVER: an extra live value (color dword held across the
// 5 clearField stores) drops the base temp -> direct stores + x=EAX. NOTE: the early col-load is
// still under refinement toward byte-free; this file rolls the pressure lever to all 11 blocks.

#include "EQ_Main.h"
struct RECT_dp { int left; int top; int right; int bottom; };

extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);  // 0x005e32b0 SetRect -> EDI
extern int g_0x00798748;              // transparentPolygonsEnabled


#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // _imp__t3dDeferLine, ARGB
void EQ_Main::drawPolys()   // 0x004829db
{
    int top;
    unsigned char green, red, blue, blend;
    int x, right, tv, bottom;

    RECT_dp partyWinRect;
    RECT_dp inventoryWinRect;
    RECT_dp playerWinRect;
    RECT_dp trackWinRect;
    RECT_dp targetWinRect;
    RECT_dp altAdvWinRect;
    RECT_dp itemDataWinRect;
    RECT_dp facePickerWinRect;
    RECT_dp hotButtonWinRect;
    RECT_dp affectWinRect;
    RECT_dp spellsWinRect;
    RECT_dp mainMenuWinRect;
    RECT_dp chatWinRect;
    RECT_dp partyWinLines[4];

    // Kept on purpose (EQ_Main check 2, measured): each block below repeats <Win>.Changed = 0 through pinned
    // stores (and reads Width pinned in six of them), as the original's five stores per window do. Written as plain
    // stores / reads, each of the 12 blocks measured other bytes (one of the repeated stores is dropped), and so did each block
    // with one new int* for its stores and with one new int* per store (the form drawFacePicker 0x0045342f / displayUserText 0x00484eee take); for
    // block 1 the stores through the int* clear pointer, an InitializeOverlayProperties_t*, an int** and an inline clear helper too.
    // --- block 1: HotButtonWin ---
    int* wclr = &HotButtonWin.Changed;
    if (HotButtonWin.Visible != 0) {
        *wclr = 0;
        x = HotButtonWin.X;
        *(volatile int*)&HotButtonWin.Changed = 0;
        tv = HotButtonWin.Y;
        HotButtonWin.Changed = 0;
        top = tv;
        right = HotButtonWin.Width;
        *(volatile int*)&HotButtonWin.Changed = 0;
        *(volatile int*)&HotButtonWin.Changed = 0;
        blend = (unsigned char)((HotButtonWinColor >> 0x18) & 7);
        red   = (unsigned char)(HotButtonWinColor >> 0x10);
        green = (unsigned char)(HotButtonWinColor >> 8);
        blue  = (unsigned char)HotButtonWinColor;
        SetRect(&hotButtonWinRect, x, top, right + x, HotButtonWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&hotButtonWinRect); // 0x004a2f89
        drawRectangle((int*)&hotButtonWinRect); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][364]); // 0x00485a97
    } else *wclr = 0;

    // --- block 2: SpellsWin (class-guarded) ---
    {
        unsigned char cls = g_pCharInfo->Class;
        int* mclr = &SpellsWin.Changed;
        if (cls != CLASS_WARRIOR && cls != CLASS_MONK && cls != CLASS_ROGUE) {
            if (SpellsWin.Visible != 0) {
                *mclr = 0;
                x = SpellsWin.X;
                *(volatile int*)&SpellsWin.Changed = 0;
                tv = SpellsWin.Y;
                SpellsWin.Changed = 0;
                top = tv;
                right = *(volatile int*)&SpellsWin.Width;
                *(volatile int*)&SpellsWin.Changed = 0;
                *(volatile int*)&SpellsWin.Changed = 0;
                blend = (unsigned char)((SpellsWinColor >> 0x18) & 7);
                red   = (unsigned char)(SpellsWinColor >> 0x10);
                green = (unsigned char)(SpellsWinColor >> 8);
                blue  = (unsigned char)SpellsWinColor;
                SetRect(&spellsWinRect, x, top, right + x, SpellsWin.Height + top); // 0x005e32b0
                if (g_0x00798748 == 0)
                    g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&spellsWinRect); // 0x004a2f89
                drawRectangle((int*)&spellsWinRect); // 0x00485a97
                drawRectangle(ScreenRects[CurrentScreen][363]); // 0x00485a97
            } else { *mclr = 0; }
        }
    }

    // --- block 3: PlayerWin ---
    int* cclr = &PlayerWin.Changed;
    if (PlayerWin.Visible != 0) {
        *cclr = 0;
        x = PlayerWin.X;
        *(volatile int*)&PlayerWin.Changed = 0;
        tv = PlayerWin.Y;
        PlayerWin.Changed = 0;
        top = tv;
        right = PlayerWin.Width;
        *(volatile int*)&PlayerWin.Changed = 0;
        *(volatile int*)&PlayerWin.Changed = 0;
        blend = (unsigned char)((PlayerWinColor >> 0x18) & 7);
        red   = (unsigned char)(PlayerWinColor >> 0x10);
        green = (unsigned char)(PlayerWinColor >> 8);
        blue  = (unsigned char)PlayerWinColor;
        SetRect(&playerWinRect, x, top, right + x, PlayerWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&playerWinRect); // 0x004a2f89
        drawRectangle((int*)&playerWinRect); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][360]); // 0x00485a97
    } else { *cclr = 0; }

    // --- block 4: PartyWin + 4 FPU lines ---
    int* sclr = &PartyWin.Changed;
    if (PartyWin.Visible != 0) {
        *sclr = 0;
        x = PartyWin.X;
        PartyWin.Changed = 0;
        tv = PartyWin.Y;
        PartyWin.Changed = 0;
        top = tv;
        right = PartyWin.Width;
        *sclr = 0;
        PartyWin.Changed = 0;
        blend = (unsigned char)((PartyWinColor >> 0x18) & 7);
        red   = (unsigned char)(PartyWinColor >> 0x10);
        green = (unsigned char)(PartyWinColor >> 8);
        blue  = (unsigned char)PartyWinColor;
        SetRect(&partyWinRect, x, top, right + x, PartyWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&partyWinRect); // 0x004a2f89
        SetRect(&partyWinLines[0], x, top + 0x16, right + x, top + 0x18); // 0x005e32b0
        SetRect(&partyWinLines[1], x, top + 0x2c, right + x, top + 0x2e); // 0x005e32b0
        SetRect(&partyWinLines[2], x, top + 0x42, right + x, top + 0x44); // 0x005e32b0
        SetRect(&partyWinLines[3], x, top + 0x58, right + x, top + 0x5a); // 0x005e32b0
        drawRectangle((int*)&partyWinRect); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][361]); // 0x00485a97
        float coords[6];
        ARGB lineColor;
        lineColor.a = 0xff;
        lineColor.r = 0;
        lineColor.g = 0;
        lineColor.b = 0;
        int* p = &partyWinLines[0].top;
        coords[5] = 0.0f;
        coords[2] = 0.0f;
        int n = 4;
        do {
            coords[0] = (float)p[-1];
            coords[1] = (float)p[0];
            coords[3] = (float)p[1];
            coords[4] = (float)p[0];
            _imp__t3dDeferLine(coords, lineColor);  // 0x007f98ec
            p += 4;
            n--;
        } while (n != 0);
    } else { *sclr = 0; }

    // --- block 5: TargetWin ---
    int* eclr = &TargetWin.Changed;
    if (TargetWin.Visible != 0) {
        *eclr = 0;
        x = TargetWin.X;
        *(volatile int*)&TargetWin.Changed = 0;
        tv = TargetWin.Y;
        TargetWin.Changed = 0;
        top = tv;
        right = TargetWin.Width;
        *(volatile int*)&TargetWin.Changed = 0;
        *(volatile int*)&TargetWin.Changed = 0;
        blend = (unsigned char)((TargetWinColor >> 0x18) & 7);
        red   = (unsigned char)(TargetWinColor >> 0x10);
        green = (unsigned char)(TargetWinColor >> 8);
        blue  = (unsigned char)TargetWinColor;
        SetRect(&targetWinRect, x, top, right + x, TargetWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&targetWinRect); // 0x004a2f89
        drawRectangle((int*)&targetWinRect); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][362]); // 0x00485a97
    } else { *eclr = 0; }

    // --- block 6: AffectWin (2 slots) ---
    int* hclr = &AffectWin.Changed;
    if (AffectWin.Visible != 0) {
        *hclr = 0;
        x = AffectWin.X;
        *(volatile int*)&AffectWin.Changed = 0;
        tv = AffectWin.Y;
        AffectWin.Changed = 0;
        top = tv;
        right = AffectWin.Width;
        *(volatile int*)&AffectWin.Changed = 0;
        *(volatile int*)&AffectWin.Changed = 0;
        blend = (unsigned char)((AffectWinColor >> 0x18) & 7);
        red   = (unsigned char)(AffectWinColor >> 0x10);
        green = (unsigned char)(AffectWinColor >> 8);
        blue  = (unsigned char)AffectWinColor;
        SetRect(&affectWinRect, x, top, right + x, AffectWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&affectWinRect); // 0x004a2f89
        drawRectangle((int*)&affectWinRect); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][365]); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][366]); // 0x00485a97
    } else { *hclr = 0; }

    // --- block 7: ChatWin (no drawRectangle) ---
    int* nclr = &ChatWin.Changed;
    if (ChatWin.Visible != 0) {
        *nclr = 0;
        x = ChatWin.X;
        *(volatile int*)&ChatWin.Changed = 0;
        tv = ChatWin.Y;
        ChatWin.Changed = 0;
        top = tv;
        right = ChatWin.Width;
        *(volatile int*)&ChatWin.Changed = 0;
        *(volatile int*)&ChatWin.Changed = 0;
        blend = (unsigned char)((ChatWinColor >> 0x18) & 7);
        red   = (unsigned char)(ChatWinColor >> 0x10);
        green = (unsigned char)(ChatWinColor >> 8);
        blue  = (unsigned char)ChatWinColor;
        SetRect(&chatWinRect, x, top, right + x, ChatWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&chatWinRect); // 0x004a2f89
    } else { *nclr = 0; }

    // --- block 8: ItemDataWin (its own rect only) ---
    int* pclr = &ItemDataWin.Changed;
    if (ItemDataWin.Visible != 0) {
        *pclr = 0;
        x = ItemDataWin.X;
        *(volatile int*)&ItemDataWin.Changed = 0;
        tv = ItemDataWin.Y;
        ItemDataWin.Changed = 0;
        top = tv;
        right = ItemDataWin.Width;
        *(volatile int*)&ItemDataWin.Changed = 0;
        *(volatile int*)&ItemDataWin.Changed = 0;
        blend = (unsigned char)((ItemDataWinColor >> 0x18) & 7);
        red   = (unsigned char)(ItemDataWinColor >> 0x10);
        green = (unsigned char)(ItemDataWinColor >> 8);
        blue  = (unsigned char)ItemDataWinColor;
        SetRect(&itemDataWinRect, x, top, right + x, ItemDataWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&itemDataWinRect); // 0x004a2f89
        drawRectangle((int*)&itemDataWinRect); // 0x00485a97
        MainMenuWin.Changed = 0;
    } else { *pclr = 0; MainMenuWin.Changed = 0; }

    // --- block 9: MainMenuWin ---
    int* rclr = &MainMenuWin.Changed;
    if (MainMenuWin.Visible != 0) {
        x = MainMenuWin.X;
        *(volatile int*)&MainMenuWin.Changed = 0;
        tv = MainMenuWin.Y;
        *rclr = 0;
        top = tv;
        right = *(volatile int*)&MainMenuWin.Width;
        *(volatile int*)&MainMenuWin.Changed = 0;
        *(volatile int*)&MainMenuWin.Changed = 0;
        blend = (unsigned char)((MainMenuWinColor >> 0x18) & 7);
        red   = (unsigned char)(MainMenuWinColor >> 0x10);
        green = (unsigned char)(MainMenuWinColor >> 8);
        blue  = (unsigned char)MainMenuWinColor;
        SetRect(&mainMenuWinRect, x, top, right + x, MainMenuWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&mainMenuWinRect); // 0x004a2f89
        drawRectangle((int*)&mainMenuWinRect); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][367]); // 0x00485a97
        InventoryWin.Changed = 0;
    } else InventoryWin.Changed = 0;

    // --- block 10: InventoryWin (6 slots) ---
    int* tgclr = &InventoryWin.Changed;
    if (InventoryWin.Visible != 0) {
        x = InventoryWin.X;
        *(volatile int*)&InventoryWin.Changed = 0;
        tv = InventoryWin.Y;
        *tgclr = 0;
        top = tv;
        right = *(volatile int*)&InventoryWin.Width;
        *(volatile int*)&InventoryWin.Changed = 0;
        *(volatile int*)&InventoryWin.Changed = 0;
        blend = (unsigned char)((InventoryWinColor >> 0x18) & 7);
        red   = (unsigned char)(InventoryWinColor >> 0x10);
        green = (unsigned char)(InventoryWinColor >> 8);
        blue  = (unsigned char)InventoryWinColor;
        SetRect(&inventoryWinRect, x, top, right + x, InventoryWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&inventoryWinRect); // 0x004a2f89
        drawRectangle((int*)&inventoryWinRect); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][368]); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][32]); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][35]); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][36]); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][37]); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][38]); // 0x00485a97
        TrackWin.Changed = 0;
    } else TrackWin.Changed = 0;

    // --- block 11: TrackWin ---
    int* grclr = &TrackWin.Changed;
    if (TrackWin.Visible != 0) {
        x = TrackWin.X;
        *(volatile int*)&TrackWin.Changed = 0;
        tv = TrackWin.Y;
        *grclr = 0;
        top = tv;
        right = *(volatile int*)&TrackWin.Width;
        *(volatile int*)&TrackWin.Changed = 0;
        *(volatile int*)&TrackWin.Changed = 0;
        blend = (unsigned char)((TrackWinColor >> 0x18) & 7);
        red   = (unsigned char)(TrackWinColor >> 0x10);
        green = (unsigned char)(TrackWinColor >> 8);
        blue  = (unsigned char)TrackWinColor;
        SetRect(&trackWinRect, x, top, right + x, TrackWin.Height + top); // 0x005e32b0
        if (g_0x00798748 == 0)
            g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&trackWinRect); // 0x004a2f89
        drawRectangle((int*)&trackWinRect); // 0x00485a97
        drawRectangle(ScreenRects[CurrentScreen][369]); // 0x00485a97
    }

    // --- block 12: AltAdvWin (GM-guarded) ---
    int* g1clr = &AltAdvWin.Changed;
    if ((g_pCharInfo->Expansions & 4) != 0) {
        AltAdvWin.Changed = 0;
        goto gm1_guard;
    }
    if (g_pSelf->IsGameMaster != 0) {
        AltAdvWin.Changed = 0;
gm1_guard:
        if (AltAdvWin.Visible != 0) {
            x = AltAdvWin.X;
            *(volatile int*)&AltAdvWin.Changed = 0;
            tv = AltAdvWin.Y;
            *g1clr = 0;
            top = tv;
            right = *(volatile int*)&AltAdvWin.Width;
            *(volatile int*)&AltAdvWin.Changed = 0;
            *(volatile int*)&AltAdvWin.Changed = 0;
            blend = (unsigned char)((AltAdvWinColor >> 0x18) & 7);
            red   = (unsigned char)(AltAdvWinColor >> 0x10);
            green = (unsigned char)(AltAdvWinColor >> 8);
            blue  = (unsigned char)AltAdvWinColor;
            SetRect(&altAdvWinRect, x, top, right + x, AltAdvWin.Height + top); // 0x005e32b0
            if (g_0x00798748 == 0)
                g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&altAdvWinRect); // 0x004a2f89
            drawRectangle((int*)&altAdvWinRect); // 0x00485a97
            drawRectangle(ScreenRects[CurrentScreen][370]); // 0x00485a97
        }
    }

    // --- block 13: FacePickerWin (GM-guarded) ---
    int* g2clr = &FacePickerWin.Changed;
    if ((g_pCharInfo->Expansions & 4) != 0 || g_pSelf->IsGameMaster != 0) {
        if (FacePickerWin.Visible != 0) {
            *g2clr = 0;
            x = FacePickerWin.X;
            *(volatile int*)&FacePickerWin.Changed = 0;
            tv = FacePickerWin.Y;
            FacePickerWin.Changed = 0;
            top = tv;
            right = *(volatile int*)&FacePickerWin.Width;
            *(volatile int*)&FacePickerWin.Changed = 0;
            *(volatile int*)&FacePickerWin.Changed = 0;
            blend = (unsigned char)((FacePickerWinColor >> 0x18) & 7);
            red   = (unsigned char)(FacePickerWinColor >> 0x10);
            green = (unsigned char)(FacePickerWinColor >> 8);
            blue  = (unsigned char)FacePickerWinColor;
            SetRect(&facePickerWinRect, x, top, right + x, FacePickerWin.Height + top); // 0x005e32b0
            if (g_0x00798748 == 0)
                g_pDisplay->DoPoly(red, green, blue, blend, 0, (int*)&facePickerWinRect); // 0x004a2f89
            drawRectangle((int*)&facePickerWinRect); // 0x00485a97
            drawRectangle(ScreenRects[CurrentScreen][372]); // 0x00485a97
        } else *g2clr = 0;
    }
}
