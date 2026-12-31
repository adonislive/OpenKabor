#include "EQ_Main2.h"
#include "Packets.h"   // Feedback_Struct (g_Feedback)
#include "EQ_Main3.h"
#include "EQ_Main10.h"
#include "EQ_Main5.h"
#include "EQ_Main7.h"
#include "EQ_Main9.h"
#include "EQ_Main13.h"
#include "EQ_Main14.h"
#include "EQ_Main15.h"
#include "EQ_Main16.h"
#include "EQ_Main17.h"
#include "EQ_TextIO.h"
#include "EQ_DragItem.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQ_PC.h"
#include "EQPlayer.h"
extern "C" char g_0x007f6b64;   // container of the data around 0x007f6b64
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" char g_0x007f66f8[];   // container of the data around 0x007f66f8
extern "C" char g_0x007f64f8[];   // container of the data around 0x007f64f8
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcat, strcmp, strcpy, strlen, strncpy (the real C runtime header)
extern int g_0x0063d3a8; // best guess: EQ_POINTER_FONT_ARIAL10
extern int g_0x0063d3ac; // best guess: EQ_POINTER_FONT_ARIAL12
extern int g_0x0063d3b0; // best guess: EQ_POINTER_FONT_ARIAL14
extern int g_0x0063d3b4; // best guess: EQ_POINTER_FONT_ARIAL15
extern int g_0x0063d3b8; // best guess: EQ_POINTER_FONT_ARIAL16
extern int g_0x0063d3bc; // best guess: EQ_POINTER_FONT_ARIAL20
extern int g_0x007989dc; // best guess: g_trackingFlags
extern int g_0x00798ad0; // best guess: AnonBoolean
extern int g_0x00798ad4; // best guess: g_shadowsEnabled
extern int g_0x00798ad8; // best guess: g_textureQuality
extern int g_0x00798adc; // best guess: g_useMipMapping
extern int g_0x00798ae0; // best guess: DrawTheSky_SkyLayers
extern int g_0x00798ae4; // best guess: g_particleDetailLevel
extern int g_0x00798ae8; // best guess: LevelofDetail
extern int g_0x00798af0; // best guess: g_targetWindowStyle
extern int g_0x00798af8; // best guess: ShowNPCNamesGUIButtonBoolean
extern int g_0x00798b0c; // best guess: cam_mod_current_sensitivity
extern int g_0x00798b10; // best guess: g_useTrilinearFiltering
extern int g_0x00798b14; // best guess: g_useAnisotropicFiltering
extern int g_0x00798b18; // best guess: g_useVertexShaders
extern int g_0x00798b1c; // best guess: g_usePixelShaders
extern int g_0x007cf264; // best guess: g_videoMode
extern char g_0x007f63f8[];
extern char g_0x007f65f8[];
// 0x00454aa1 EQ_Main_draw
// Mac (__ZN7EQ_Main4drawEv) and PPC (draw__7EQ_MainFv) name it, as the other overlays' draw; ours: draw_UI_Systems.
// The old UI's main screen draw: CDisplay::RealRender_World 0x004aaa1b calls it each frame, as does
// CEverQuest::DrawOverlays 0x0054556f. It hides EQ_Overlay::draw(int) 0x0046a0cc inside EQ_Main, so its one call to that
// is written EQ_Overlay::draw.
// CHUNK 1: entry dispatch + window rect + 2x5 slot grid + drawRectangle loop
// CHUNK 2: party-vitals loop (0x454e18) + hotbutton loop (0x455023) + altadv/facepicker
//          + status gate (0x455085) + 8-iteration drawPartial loop (0x455138)
// CHUNK 3: 8-slot image loop (0x4551a2) + name/target text block (0x4552d9)
//          + drawVials + target-name block (0x45549c), up to the e88 switch (0x455588)
// Recipe: plain /O1 (no pragma), explicit `int one/zero` const locals
// (proven by CEverQuest_ProcessGameLoop 0x00543cb9) to force EBP into general
// use -> FPO prologue `sub esp,N; push ebx; push ebp; push esi; push edi`.

#include "EQ_Overlay.h"
#include "EQ_TextO.h"
#include "EQ_Main.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);
extern "C" __declspec(dllimport) int __stdcall CopyRect(RECT* lprcDst, const RECT* lprcSrc);

extern "C" char g_0x0079140c[64];
extern "C" unsigned char g_0x008092d8;


extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4 (g_HotkeyPage, EQMisc.h)
extern "C" char g_0x007cd844;
extern "C" unsigned char g_0x007cd7e0[];
extern "C" short g_0x007d0264[4];
extern "C" short g_0x007d026c[6];

#include "CHotButtonWnd.h"   // HotButtonSlot (the hot-button slots)
// the table at 0x007f6862: g_0x007f67f8.w below (data placement)

void max_encumbrance();   // the definer's declaration (?max_encumbrance@@YAXXZ, 0x004bb8e3)
class EQ_PC;   // the character (g_0x007f94e8); its fields come from EQ_PC.h below

#include "SkillManager.h"

#include "CDisplay.h"
// Left on purpose (measured again): RecastTimeout[9] (EQPMInfo +0xfc) is read below as ((unsigned int*)g_pSelf->ActorInfo)[63]. With EQPMInfo.h included the raw reads still compile to eqgame's bytes, but the member form g_pSelf->ActorInfo->RecastTimeout[9] (8 reads) keeps this function's 0x155B5 bytes in another register order.

#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b, DrawImage 0x0044fc0c
struct Img_ui {   // the image fields as this function writes them (EQ_Image.h has Unknown000 only); draw is EQ_Image::draw
    int  field_0;
    RECT field_4;
};
extern "C" Img_ui* g_0x00795584;
extern "C" Img_ui* g_0x00795790;
extern "C" Img_ui* g_0x00797360;
extern "C" Img_ui* g_0x00797364;
extern "C" Img_ui* g_0x00797368;
extern "C" Img_ui* g_0x0079736c;
extern "C" Img_ui* g_0x00795794;
extern "C" Img_ui* g_0x007957ac;
extern "C" Img_ui* g_0x007957b0;
extern "C" Img_ui* g_0x007957d0;
extern "C" Img_ui* g_0x007957d4;
extern "C" Img_ui* g_0x007957d8;
extern "C" Img_ui* g_0x007957dc;
extern "C" Img_ui* g_0x007959b0;
extern "C" Img_ui* g_0x00795a10;
extern "C" Img_ui* g_0x00795a14;

extern "C" Img_ui* g_0x0079541c[];
extern "C" Img_ui* g_0x00795930[];
extern "C" Img_ui* g_0x007955e4;
extern "C" Img_ui* g_0x007955e8;
extern "C" Img_ui* g_0x0079564c;
extern "C" Img_ui* g_0x00795650;
extern "C" Img_ui* g_0x00795654;
extern "C" Img_ui* g_0x00795658;
extern "C" Img_ui* g_0x00795804;
extern "C" Img_ui* g_0x00795808;
extern "C" Img_ui* g_0x0079580c;
extern "C" Img_ui* g_0x00795810;
extern "C" Img_ui* g_0x00795814;
extern "C" Img_ui* g_0x00795818;
extern "C" Img_ui* g_0x0079581c;
extern "C" Img_ui* g_0x00795820;
extern "C" Img_ui* g_0x00795824;
extern "C" Img_ui* g_0x00795828;
extern "C" Img_ui* g_0x00795764;
extern "C" Img_ui* g_0x0079576c;
extern "C" Img_ui* g_0x0079577c;
extern "C" Img_ui* g_0x00795798;
extern "C" Img_ui* g_0x007957e0;
extern "C" Img_ui* g_0x007957e4;
extern "C" Img_ui* g_0x007957e8;
extern "C" Img_ui* g_0x007957f0;
extern "C" Img_ui* g_0x007957f4;
extern "C" Img_ui* g_0x007957f8;
extern "C" Img_ui* g_0x0079582c;
extern "C" Img_ui* g_0x007957c8;
extern "C" Img_ui* g_0x00795978;
extern "C" Img_ui* g_0x00795a18;
extern "C" Img_ui* g_0x00795a1c;
extern "C" Img_ui* g_0x00795a38;
extern "C" Img_ui* g_0x00795980;
extern "C" Img_ui* g_0x00795990;
extern "C" Img_ui* g_0x00795994;
extern "C" Img_ui* g_0x00795998;
extern "C" Img_ui* g_0x0079599c;
extern "C" Img_ui* g_0x007959a0;
extern "C" Img_ui* g_0x007959a4;
extern "C" Img_ui* g_0x007959a8;
extern "C" Img_ui* g_0x007959ac;
extern "C" Img_ui* g_0x00795918;
extern "C" Img_ui* g_0x0079591c;
extern "C" Img_ui* g_0x00795920;
extern "C" Img_ui* g_0x00795924;
extern "C" Img_ui* g_0x00795928;
extern "C" Img_ui* g_0x00795964;
extern "C" Img_ui* g_0x00795a0c;
extern "C" Img_ui* g_0x00795a50;
extern "C" Img_ui* g_0x00795a54;
extern "C" Img_ui* g_0x00795a58;
extern "C" Img_ui* g_0x00795760;
extern "C" Img_ui* g_0x0079596c;
extern "C" Img_ui* g_0x00795a3c;

extern "C" Img_ui* g_0x00795a44;
extern "C" Img_ui* g_0x00795a40;
extern "C" Img_ui* g_0x007959cc;
extern "C" Img_ui* g_0x007959d0;
extern "C" Img_ui* g_0x00795970;
extern "C" Img_ui* g_0x00795974;
extern "C" Img_ui* g_0x0079584c;
extern "C" Img_ui* g_0x00795844;
extern "C" Img_ui* g_0x00795840;
extern "C" Img_ui* g_0x007957a8;
extern "C" Img_ui* g_0x007957a0;
extern "C" Img_ui* g_0x007957a4;
extern "C" char g_0x005fc66c[];
extern "C" Img_ui* g_0x00795f98;
extern "C" char g_0x0079856c;
extern "C" char g_0x0062ffe0[];
extern "C" int g_0x00798afc;
extern "C" int g_0x00798b00;
extern "C" int g_0x00798b04;
extern "C" float g_0x00798acc;
extern "C" int  g_0x00798bf4;
extern "C" int g_0x00798b28;
extern "C" Img_ui* g_0x00795768;
extern "C" Img_ui* g_0x00795788;
extern "C" Img_ui* g_0x00795930[];
extern "C" short g_0x007d026c[6];
extern "C" Img_ui* g_0x00795784;
extern "C" Img_ui* g_0x00795830;
extern "C" Img_ui* g_0x00795834;
extern "C" Img_ui* g_0x00795838;
extern "C" char g_0x00798734;
extern "C" Img_ui* g_0x00795780;
extern "C" Img_ui* g_0x007957c0;
extern "C" Img_ui* g_0x007957bc;
extern "C" Img_ui* g_0x007957c4;
extern "C" Img_ui* g_0x007957c8;
extern "C" Img_ui* g_0x007957cc;

extern "C" unsigned char g_0x007f67f8[];   // g_HotButtonSlots, g_SocialEditLine (EQMisc.h)
// the datum at 0x007f67fc: g_SocialEditLine above (data placement)
#include "EQMisc.h"
extern "C" char g_0x007f62e8[];
extern "C" char g_0x007f62f8[];

struct WMet_ui { int field_0; };
extern "C" WMet_ui* g_0x00809448;
extern "C" WMet_ui* g_0x0080944c;

struct CharWidthEntry { unsigned short width; unsigned short widthHigh; };   // an entry of the Arial 20 width table (GetChrWidths 0x0055aed3's result, stored by EQ_TextIO::EQ_TextIO 0x00498fef), read by its low half
extern "C" CharWidthEntry* g_0x00809458;

#include "EQWorldData.h"


void __cdecl renderKeyBindingText(int slotIndex, int keyBindIndex, int isAlternateBinding);   // definer's C++ declaration; 0x0046a5df

#include "CEverQuest.h"





void EQ_Main::draw()   // 0x00454aa1
{
    int one = 1;




    char nameBuf[0x40];
    RECT rcA;
    RECT rcB;
    RECT rcWin;
    char wrapBuf[0x80];
    RECT slots[10];
    char tmpBuf[0x80];
    char wrapBuf2[0x400];
    int wlen;
    int widx;
    int wbrk;
    int wpos;
    int wp;
    int wline;
    int wacc;
    int gidx;
    int x;
    int y;
    int w;
    int h;
    int i;
    int iA;
    int iB;
    int iC;
    int j, j4;
    int tx;
    int jb;
    int jc;
    int coord;
    int cy;
    int slotVal;
    short len;
    short sum;
    short sum2;
    short sk; short sk9;

    short n;
    short c;
    short c2;
    int textLen = 0;
    unsigned int v;
    char* textp;
    SkillManager* ent;
    EQ_Spell* spell;
    EQ_Equipment** entp;   // the item-slot walkers (ItemList, HouseBankItems, TradeTargetItems, TradeMyItems): EQ_Main.h types the slots EQ_Item*, and the stack count drawn here is EQ_Equipment's
    EQ_Equipment** ed;
    EQ_Equipment** ef;
    int cnt;
    int cnt2;
    int lim;
    int ck; int cntb; int loopCount;
    int nx;
    int nb;
    short strThunk;
    short curHP;
    int mvx, cnt12, bnd;
    int k;
    char numBuf[0x80];
    struct {
        int t0;
        int cnt3;
        int t1;
        int t2;
        int sta;
        int str;
        int agi;
        int dex;
        int intel;
        int cha;
        int wis;
        int svPoison;
        int svMagic;
        int svDisease;
        int svFire;
        int svCold;
        int sum2;
    } stv;
    int px;
    int py;
    RECT* rcp;
    short* gp;
    int clx, cly, clw, clh, cli, clj;
    int colour;
    int qwlen, qwacc, qwidx, qwline, qwbrk, qwpos;
    int hw, hh;
    int dcx, dcy;
    EQ_Equipment** e;
    EQ_Equipment** e3;
    EQ_Equipment** e4;
    EQ_Equipment** e5;
    EQ_Equipment** e6;
    EQ_Equipment** e7;
    InitializeOverlayProperties_t* win;   // SpellsWin read for the gem rects: each read clears its Changed flag
    int sdisp; int ic; int ig; int i2; int (*rcp2)[4]; int (*rcp3)[4]; int tx2; int tx3; int tx5; int tx6; int tx4; int cxa; int rectIndex; short strThunk3; short strThunk2; int jb3; int cnt2w; int cnt2x; int jw; int jv; int jx; int i4; int jd5; int ci; int ci2; int ci3; int cntc; int cntd; short sq; int cnte; int* pz;
    union { void (__cdecl* f)(); int (EQ_Character::*m)(); } us;   // 0x004bb8e3: the definer's free function (the Str thunk), called with the char info in ECX as before (function level, as rows 85-89)
    us.f = &::max_encumbrance;   // 0x004bb8e3

    if (g_bNewUI == one)
        return;

    sk = 0;

    if (!IsActive())
        return;

    if (CurrentScreen >= 8)
        NeedsRedraw = one;

    if (TradeOpen != 0)
        NeedsRedraw = one;

    strcpy(nameBuf, "main draw 1");  // 0x005c63c0; 0x00600cd4

    if (g_ScreenMode != one) {
        NeedsFullRedraw = one;
        drawPolys(); // 0x004829db
        strcpy(nameBuf, "main draw 2");  // 0x005c63c0; 0x00600cc8
        HotButtonWin.Changed = 0;

        if (HotButtonWin.Visible != 0) {
            HotButtonWin.Changed = 0;
            tx = HotButtonWin.X;
            HotButtonWin.Changed = 0;
            py = HotButtonWin.Y;
            HotButtonWin.Changed = 0;
            hw = HotButtonWin.Width;
            HotButtonWin.Changed = 0;
            hh = HotButtonWin.Height;

            SetRect(&rcWin, tx, py, tx + hw, py + hh);

            SetRect(&slots[0], tx + 4,    py + 0x10, tx + 0x2c, py + 0x38);
            SetRect(&slots[1], tx + 0x30, py + 0x10, tx + 0x58, py + 0x38);
            SetRect(&slots[2], tx + 4,    py + 0x3c, tx + 0x2c, py + 0x64);
            SetRect(&slots[3], tx + 0x30, py + 0x3c, tx + 0x58, py + 0x64);
            SetRect(&slots[4], tx + 4,    py + 0x68, tx + 0x2c, py + 0x90);
            SetRect(&slots[5], tx + 0x30, py + 0x68, tx + 0x58, py + 0x90);
            SetRect(&slots[6], tx + 4,    py + 0x94, tx + 0x2c, py + 0xbc);
            SetRect(&slots[7], tx + 0x30, py + 0x94, tx + 0x58, py + 0xbc);
            SetRect(&slots[8], tx + 4,    py + 0xc0, tx + 0x2c, py + 0xe8);
            SetRect(&slots[9], tx + 0x30, py + 0xc0, tx + 0x58, py + 0xe8);

            SetRect(&rcA, 0x120, 0xf4, 0x130, 0x100);
            SetRect(&rcB, tx + 0x16, py + 1, tx + 0x17, py + 2);
            drawExplicit(g_pMain10->OverlayHandle, (int)(&rcA), (int*)(&rcB)); // 0x0046a109

            SetRect(&rcA, 0x131, 0xf4, 0x141, 0x100);
            SetRect(&rcB, tx + 0x36, py + 1, tx + 0x37, py + 2);
            drawExplicit(g_pMain10->OverlayHandle, (int)(&rcA), (int*)(&rcB)); // 0x0046a109

            rcp = slots;
            cnt2 = 10;
            do {
                    drawRectangle((int*)(rcp)); // 0x00485a97
                    rcp++;
            } while (--cnt2);

            sprintf(numBuf, "%d", g_HotkeyPage + 1);  // 0x007f69f6; 0x005c5f6c; 0x005fb348
            if (g_HotkeyPage < 9)   // 0x007f69f6
                SetRect(&rcA, tx + 0x2c, py, tx + 0x36, py + 9);
            else
                SetRect(&rcA, tx + 0x26, py, tx + 0x3a, py + 9);
            g_pTextO->WriteTextHD(numBuf, rcA.left, rcA.top, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

            i = 0;
            cnt = 10;
            do {
                if (((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Type == 7) {   // 0x007F6862; 0x007f69f6
                    if (NeedsFullRedraw != 0
                        || RectUnderCursor[CurrentScreen][0xc8 + i] != 0
                        || RectDirty[CurrentScreen][0xc8 + i] != 0
                        || DrawnMemorizedSpells[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id]   // 0x007F6862; 0x007f69f6
                             != g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id]   // 0x007F6862; 0x007f69f6
                        || SpellGemState[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id] != 0) {   // 0x007F6862; 0x007f69f6

                        SetRect(&rcA, 0x51, 0x2d, 0x78, 0x54);
                        UpdatePartyVitals((int)(&rcA), (int)(ScreenRects[CurrentScreen][0xc8 + i]), one); // 0x0046a14b

                        if (g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id] != -1) {   // 0x007F6862; 0x007f69f6
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0xc8 + i][0] + 7,
                                    ScreenRects[CurrentScreen][0xc8 + i][1] + 9,
                                    0x280, 0x1e0);

                            v = SpellGemState[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id];   // 0x007F6862; 0x007f69f6
                            if (v > 0 && v < 8) {
                                switch (v) {
                                case 1:
                                    ((EQ_Image*)(g_0x00797360))->draw((tagRECT*)(&rcA), one);
                                    break;
                                case 2:
                                case 6:
                                    ((EQ_Image*)(g_0x00797364))->draw((tagRECT*)(&rcA), one);
                                    break;
                                case 3:
                                    ((EQ_Image*)(g_0x00797368))->draw((tagRECT*)(&rcA), one);
                                    break;
                                case 4:
                                    ((EQ_Image*)(g_0x0079736c))->draw((tagRECT*)(&rcA), one);
                                    break;
                                case 5:
                                    ((EQ_Image*)(g_0x00797368))->draw((tagRECT*)(&rcA), one);
                                    break;
                                case 7:
                                    ((EQ_Image*)(g_0x00797360))->draw((tagRECT*)(&rcA), one);
                                    break;
                                }
                            } else {
                                gidx = g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id];   // 0x007F6862; 0x007f69f6
                                if (gidx >= 0 && gidx < 0xfa0)
                                    spell = g_pSpellManager->Spells[gidx];
                                else
                                    spell = g_pSpellManager->DefaultSpell;
                                DrawImage((tagRECT*)(&rcA), spell->GemIcon);
                            }
                        }
                    }
                    DrawnMemorizedSpells[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id]   // 0x007F6862; 0x007f69f6
                        = g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id];   // 0x007F6862; 0x007f69f6
                }
                i++;
            } while (--cnt);

            i = 0;
            cnt = 10;
            do {
                RectDirty[CurrentScreen][0xc8 + i] = 0;
                if (g_HotkeyPage > 9)   // 0x007f69f6
                    g_HotkeyPage = 0;   // 0x007f69f6
                drawHotButton(i); // 0x004932bf
                i++;
            } while (--cnt);
        }

        AltAdvWin.Changed = 0;
        if (AltAdvWin.Visible != 0)
            drawAltAdvance(); // 0x00453e94

        FacePickerWin.Changed = 0;
        if (FacePickerWin.Visible != 0)
            drawFacePicker(); // 0x0045342f

        strcpy(nameBuf, "main draw 3");  // 0x005c63c0; 0x00600cbc

        if (g_pCharInfo->Class != one
            && g_pCharInfo->Class != CLASS_MONK
            && g_pCharInfo->Class != CLASS_ROGUE) {

            if ((win = &SpellsWin, win->Changed = 0, win->Visible) != 0) {
                win = &SpellsWin; win->Changed = 0; x = win->X;
                win = &SpellsWin; win->Changed = 0; cnt2 = win->Y;
                win = &SpellsWin; win->Changed = 0; w = win->Width;
                win = &SpellsWin; win->Changed = 0; h = win->Height;

                SetRect(&rcWin, x, cnt2, x + w, cnt2 + h);
                SetRect(&rcB, 0x120, 0x101, 0x13e, 0x11a);
                ic = 0xd4;

                cnt = 8;
                do {
                    CopyRect(&rcA, (RECT*)ScreenRects[CurrentScreen][ic]);
                    rcA.top--;
                    rcA.left++;
                    drawPartial(g_pMain10->OverlayHandle, (int)(&rcB), (int)(&rcA), one); // 0x0046a173
                    ic++;
                } while (--cnt);

                i = 0;
                cnt = 8;
                do {
                    if (g_pCharInfo->MemorizedSpell[i] != -1) {
                        v = SpellGemState[i];
                        if (v > 0 && v < 8) {
                            switch (v) {
                            case 1:
                                ((EQ_Image*)(g_0x00797360))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                break;
                            case 2:
                            case 6:
                                ((EQ_Image*)(g_0x00797364))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                break;
                            case 3:
                                ((EQ_Image*)(g_0x00797368))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                break;
                            case 4:
                                ((EQ_Image*)(g_0x0079736c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                break;
                            case 5:
                                ((EQ_Image*)(g_0x00797368))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                break;
                            case 7:
                                ((EQ_Image*)(g_0x00797360))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                break;
                            }
                        } else {
                            gidx = g_pCharInfo->MemorizedSpell[i];
                            if (gidx >= 0 && gidx < 0xfa0)
                                spell = g_pSpellManager->Spells[gidx];
                            else
                                spell = g_pSpellManager->DefaultSpell;
                            DrawImage((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), spell->GemIcon);
                        }
                    }
                    i++;
                } while (--cnt);
            }
        }

        InitializeOverlayProperties_t* cbase = &PlayerWin;
        PlayerWin.Changed = 0;
        if (PlayerWin.Visible != 0) {
            cbase->Changed = 0;
            x = cbase->X;
            cbase->Changed = 0;
            cnt2 = cbase->Y;

            SetRect(&rcA, x + 9, cnt2 + 5, g_mouse_screen_res_x, g_mouse_screen_res_y);
            SetRect(&rcB, x + 9, cnt2 + 0x11, g_mouse_screen_res_x, g_mouse_screen_res_y);

            if (g_pCharInfo->Deity == DEITY_MNPC)
                strcpy(numBuf,  // 0x005c63c0
                    this->truncateTextToWidth(g_pEverQuest->trimName(g_pCharInfo->Name), 0x4b, 0)); // 0x00537d39; 0x00470e08
            else
                strcpy(numBuf,  // 0x005c63c0
                    this->truncateTextToWidth(g_pSelf->Name, 0x4b, 0));   // 0x00470e08

            if (g_pTarget != 0 && g_pTarget == g_pSelf) {
                g_pTextO->WriteTextHD(numBuf, rcA.left, rcA.top, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                strcpy(numBuf, this->truncateTextToWidth(g_pCharInfo->LastName, 0x4b, 0));  // 0x005c63c0; 0x00470e08
                g_pTextO->WriteTextHD(numBuf, rcB.left, rcB.top, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
            } else if (strcmp(g_pCharInfo->Name, g_GroupLeader) == 0) {  // 0x005c6940
                g_pTextO->WriteTextHD(numBuf, rcA.left, rcA.top, 0xf, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                strcpy(numBuf, this->truncateTextToWidth(g_pCharInfo->LastName, 0x4b, 0));  // 0x005c63c0; 0x00470e08
                g_pTextO->WriteTextHD(numBuf, rcB.left, rcB.top, 0xf, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
            } else {
                g_pTextO->WriteTextHD(numBuf, rcA.left, rcA.top, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                strcpy(numBuf, this->truncateTextToWidth(g_pCharInfo->LastName, 0x4b, 0));  // 0x005c63c0; 0x00470e08
                g_pTextO->WriteTextHD(numBuf, rcB.left, rcB.top, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
            }
            drawVials(); // 0x0048366d
        } else
            drawVials(); // 0x0048366d

        InitializeOverlayProperties_t* dbase = &TargetWin;
        TargetWin.Changed = 0;
        if (TargetWin.Visible != 0) {
            dbase->Changed = 0;
            x = dbase->X;
            dbase->Changed = 0;
            cntd = dbase->Y;

            SetRect(&rcA, x + 0x24, cntd + 1, g_mouse_screen_res_x, g_mouse_screen_res_y);
            g_pTextO->WriteTextHD("TARGET", rcA.left, rcA.top, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x00600cb4

            if (g_pTarget != 0) {
                strcpy(numBuf, g_pEverQuest->trimName(g_pTarget->Name));  // 0x005c63c0; 0x00537d39
                strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x60, 0));  // 0x005c63c0; 0x00470e08

                SetRect(&rcA, x + 0xa, cntd + 0x12, g_mouse_screen_res_x, g_mouse_screen_res_y);
                g_pTextO->WriteTextHD(numBuf, rcA.left, rcA.top, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
            }
        }

        switch (CurrentScreen) {
        case 3:
            MainMenuWin.Changed = 0;
            if (MainMenuWin.Visible != 0) {
                if (RectUnderCursor[CurrentScreen][0xc8 + 27] != 0
                    || RectDirty[CurrentScreen][0xc8 + 27] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe3) {
                    ((EQ_Image*)(g_0x007957ac))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    RectDirty[CurrentScreen][0xc8 + 27] = 0;
                }

                if (RectUnderCursor[CurrentScreen][0xc8 + 28] != 0
                    || RectDirty[CurrentScreen][0xc8 + 28] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe4) {
                    ((EQ_Image*)(g_0x007957b0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    RectDirty[CurrentScreen][0xc8 + 28] = 0;
                }

                if (RectUnderCursor[CurrentScreen][0xc8 + 29] != 0
                    || RectDirty[CurrentScreen][0xc8 + 29] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe5) {
                    ((EQ_Image*)(g_0x00795794))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    RectDirty[CurrentScreen][0xc8 + 29] = 0;
                }

                if (NeedsFullRedraw != 0
                    || RectDirty[CurrentScreen][0xc8 + 37] != 0
                    || RectUnderCursor[CurrentScreen][0xc8 + 37] != 0) {
                    i = 0;
                    cnt2 = 12;
                    do {
                            RectDirty[CurrentScreen][0x39 + i] = one;
                        i++;
                    } while (--cnt2);
                }

                if (PressedAction >= 0) {
                    sdisp = PressedAction;
                    if (sdisp >= 0x39) {
                        if (sdisp > 0x44) {
                            if (sdisp != 0x4e) {
                                if (sdisp != 0x4f) {
                                    if (sdisp != 0xe3) {
                                        if (sdisp != 0xe4) {
                                            if (sdisp == 0xe5)
                                                ((EQ_Image*)(g_0x007957d8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                                        } else
                                            ((EQ_Image*)(g_0x007957d4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                                    } else
                                        ((EQ_Image*)(g_0x007957d0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                                } else
                                    ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4f]), one);
                            } else
                                ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4e]), one);
                        } else
                            ((EQ_Image*)(g_0x007957dc))->draw((tagRECT*)(ScreenRects[CurrentScreen][sdisp]), one);
                    }
                }

                i = 0;
                cnt2 = 12;
                do {
                    if (NeedsFullRedraw != 0
                        || RectUnderCursor[CurrentScreen][0x39 + i] != 0
                        || ReleasedAction == i + 0x39
                        || RectDirty[CurrentScreen][0x39 + i] != 0) {

                        if (PressedAction != i + 0x39)
                            ((EQ_Image*)(g_0x007959b0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x39 + i]), one);

                        RectDirty[CurrentScreen][0x39 + i] = 0;

                        len = (short)strlen(g_Socials[g_SocialPage * 12 + i].Name);  // 0x007F67F9; 0x005c69d0
                        sum = 0;
                        sk = 0;
                        if (len > 0) {
                            textp = g_Socials[g_SocialPage * 12 + i].Name;   // 0x007f67f9
                            cxa = len;
                            sk = cxa;
                            do {
                                if (*textp > 0)
                                    sum = sum + g_0x00809448[*textp].field_0;
                                textp++;
                            } while (--cxa);
                        }
                        sum = sum >> 1;
                        if (sum > 0x14)
                            sum = 0x14;

                        g_pTextO->WriteTextHD(g_Socials[g_SocialPage * 12 + i].Name, ScreenRects[CurrentScreen][0x39 + i][0] - sum + 0x17, ScreenRects[CurrentScreen][0x39 + i][1] + 5, g_Socials[g_SocialPage * 12 + i].Color, g_FontArial12, one);   // 0x007F67F9; 0x0063d3ac; 0x0049bf8c
                    }
                    i++;
                } while (--cnt2);

                if (PressedAction != 0x4e)
                    ((EQ_Image*)(g_0x00795a54))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4e]), one);

                if (PressedAction != 0x4f)
                    ((EQ_Image*)(g_0x00795a58))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4f]), one);

                sprintf(numBuf, "%d", g_SocialPage + 1);  // 0x007F67F9; 0x005c5f6c; 0x005fb348

                if (g_SocialPage < 9)   // 0x007f67f9
                    tx2 = ScreenRects[CurrentScreen][0x4e][0] + 0x1b;
                else
                    tx2 = ScreenRects[CurrentScreen][0x4e][0] + 0x18;

                coord = ScreenRects[CurrentScreen][0x4e][1] - 2;
                cy = coord + 1;
                SetRect(&rcA, ScreenRects[CurrentScreen][0x4e][0] + 0x14,
                              coord,
                              ScreenRects[CurrentScreen][0x4e][0] + 0x15,
                              cy);
                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);
                g_pTextO->WriteTextHD(numBuf, tx2, // 0x0049bf8c
                                           cy,
                                           0xa, g_FontArial14, one);   // 0x0063d3b0
            }

            if (SocialEditOpen != 0) {
                coord = g_mouse_screen_res_x / 2 - 0xd0;
                cy = g_mouse_screen_res_y / 2 - 0x50;

                SetRect(&rcA, coord, cy, coord + 0xa, cy + 0xa);
                ((EQ_Image*)(g_0x00795a50))->draw((tagRECT*)(&rcA), one);

                switch (g_SocialEditLine) {   // 0x007F67FC
                case 0:
                    g_pTextO->WriteTextHD(">", coord + 0xb, cy + 0x23, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 1:
                    g_pTextO->WriteTextHD(">", coord + 0xb, cy + 0x37, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 2:
                    g_pTextO->WriteTextHD(">", coord + 0xb, cy + 0x4b, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 3:
                    g_pTextO->WriteTextHD(">", coord + 0xb, cy + 0x5f, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 4:
                    g_pTextO->WriteTextHD(">", coord + 0xb, cy + 0x73, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 5:
                    g_pTextO->WriteTextHD(">", coord + 0x63, cy + 0xb, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                }

                g_pTextO->WriteTextHD(g_EditSocial.Name, coord + 0x68, cy + 0xb, 0xa, g_FontArial14, one); // 0x007F62E8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD("A", coord + 0x130, cy + 0xb, g_EditSocial.Color, g_FontArial14, one); // 0x007F67F8; 0x0063d3b0; 0x0049bf8c; 0x00600cb0
                g_pTextO->WriteTextHD(g_EditSocial.Line[0], coord + 0x15, cy + 0x21, 0xa, g_FontArial14, one); // 0x007F62F8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD(g_EditSocial.Line[1], coord + 0x15, cy + 0x35, 0xa, g_FontArial14, one); // 0x007F63F8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD((g_EditSocial.Line[2]), coord + 0x15, cy + 0x49, 0xa, g_FontArial14, one); // 0x007F64F8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD(g_EditSocial.Line[3], coord + 0x15, cy + 0x5d, 0xa, g_FontArial14, one); // 0x007F65F8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD((g_EditSocial.Line[4]), coord + 0x15, cy + 0x71, 0xa, g_FontArial14, one); // 0x007F66F8; 0x0063d3b0; 0x0049bf8c
            }

            if (PressedAction == 0x4c)
                ((EQ_Image*)(g_0x00795a0c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4c]), one);

            if (PressedAction == 0x4d)
                ((EQ_Image*)(g_0x00795928))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4d]), one);
            break;

        case 2:
            MainMenuWin.Changed = 0;
            if (MainMenuWin.Visible != 0) {
                if (RectUnderCursor[CurrentScreen][0xc8 + 27] != 0
                    || RectDirty[CurrentScreen][0xc8 + 27] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe3) {
                    ((EQ_Image*)(g_0x007957ac))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    RectDirty[CurrentScreen][0xc8 + 27] = 0;
                }

                if (RectUnderCursor[CurrentScreen][0xc8 + 28] != 0
                    || RectDirty[CurrentScreen][0xc8 + 28] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe4) {
                    ((EQ_Image*)(g_0x00795794))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    RectDirty[CurrentScreen][0xc8 + 28] = 0;
                }

                if (RectUnderCursor[CurrentScreen][0xc8 + 29] != 0
                    || RectDirty[CurrentScreen][0xc8 + 29] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe5) {
                    ((EQ_Image*)(g_0x00795798))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    RectDirty[CurrentScreen][0xc8 + 29] = 0;
                }

                if (NeedsFullRedraw == 0 && RectDirty[CurrentScreen][0xc8 + 37] == 0) {
                    slotVal = RectUnderCursor[CurrentScreen][0xc8 + 37];
                    sk9 = (short)slotVal;
                }
            }

            if (PickingCombatSkill != 0) {
                for (n = 0; n < CombatSkillCount; n++) {
                    ((EQ_Image*)(g_0x0079582c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x145 + n]), one);

                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][0x145 + n][0] + 0xf,
                            ScreenRects[CurrentScreen][0x145 + n][1] + 0xc,
                            0x280, 0x1e0);

                    c2 = SkillList[n];
                    if (c2 > 0x64) {
                        switch (c2) {
                        case 0x69:
                            ((EQ_Image*)(g_0x00795654))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6b:
                            ((EQ_Image*)(g_0x0079564c))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6f:
                            ((EQ_Image*)(g_0x007955e4))->draw((tagRECT*)(&rcA), one);
                            break;
                        }
                    } else {
                        ((EQ_Image*)(g_0x0079541c[SkillDict[c2]->ImageIndex]))->draw((tagRECT*)(&rcA), one);
                    }
                }

                if (CombatSkillCount != 0) {
                    SetRect(&rcA, 0x72, 0xd0, 0x8a, 0x112);
                    SetRect(&rcB, ScreenRects[CurrentScreen][0x163][0],
                                  ScreenRects[CurrentScreen][0x163][3],
                                  0x280, 0x1e0);
                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173

                    if (PressedAction == 0x163)
                        SetRect(&rcA, 0x72, 0xa0, 0x8a, 0xb8);
                    else
                        SetRect(&rcA, 0x72, 0xb8, 0x8a, 0xd0);

                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0x163]), one);
                }
            }

            if (sk9 != 0)
                MainMenuWin.Changed = 0;
            else
                MainMenuWin.Changed = 0;
            if (MainMenuWin.Visible != 0) {
                for (n = 0; n < 4; n++) {
                    if (NeedsFullRedraw != 0
                        || RectUnderCursor[CurrentScreen][0xf8 + n] != 0
                        || RectDirty[CurrentScreen][0xf8 + n] != 0
                        || ReleasedAction == n + 0xf8
                        || PressedAction == n + 0xf8) {

                        RectDirty[CurrentScreen][0xf8 + n] = 0;

                        c = g_DoAbilityList[n];
                        if (c != -1) {
                            if (c > 0x64) {
                                if (c == 0x6f) {
                                    if (PressedAction != n + 0xf8 && g_AltTimerReady != 0)   // 0x007cd846
                                        ((EQ_Image*)(g_0x007955e4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                    else
                                        ((EQ_Image*)(g_0x007955e8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                } else if (c == 0x6b) {
                                    if (PressedAction != n + 0xf8
                                        && g_pDisplay->GameTimeMs >= ((unsigned int*)g_pSelf->ActorInfo)[63])
                                        ((EQ_Image*)(g_0x0079564c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                    else
                                        ((EQ_Image*)(g_0x00795650))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                } else if (c == 0x69) {
                                    if (PressedAction != n + 0xf8
                                        && g_pDisplay->GameTimeMs >= ((unsigned int*)g_pSelf->ActorInfo)[63])
                                        ((EQ_Image*)(g_0x00795654))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                    else
                                        ((EQ_Image*)(g_0x00795658))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                }
                            } else {
                                cntb = c; ent = SkillDict[cntb];
                                if (ent->AltTimer == 2) {
                                    if (PressedAction != n + 0xf8 && g_AltTimerReady != 0)   // 0x007cd846
                                        ((EQ_Image*)(g_0x0079541c[ent->ImageIndex]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                    else
                                        ((EQ_Image*)(g_0x0079541c[ent->ImageIndex2]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                } else {
                                    if (PressedAction != n + 0xf8 && g_DoAbilityAvailable[cntb] != 0)   // 0x007cd7e0
                                        ((EQ_Image*)(g_0x0079541c[ent->ImageIndex]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                    else
                                        ((EQ_Image*)(g_0x0079541c[ent->ImageIndex2]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                }
                            }
                        } else {
                            if (n == 0) {
                                if (PressedAction == 0xf8)
                                    ((EQ_Image*)(g_0x0079581c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x00795804))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            } else if (n == 1) {
                                if (PressedAction == 0xf9)
                                    ((EQ_Image*)(g_0x00795820))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x00795808))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            } else if (n == 2) {
                                if (PressedAction == 0xfa)
                                    ((EQ_Image*)(g_0x00795824))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x0079580c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            } else if (n == 3) {
                                if (PressedAction == 0xfb)
                                    ((EQ_Image*)(g_0x00795828))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x00795810))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            }
                        }
                    }
                }

                if (g_PrimaryAttackReady == 0) {   // 0x007cd844
                    ((EQ_Image*)(g_0x00795814))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf6]), one);
                    ((EQ_Image*)(g_0x00795818))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf7]), one);
                }

            if (PressedAction >= 0) {
                switch (PressedAction) {
                case 0xe3:
                    ((EQ_Image*)(g_0x007957d0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    break;
                case 0xe4:
                    ((EQ_Image*)(g_0x007957d8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    break;
                case 0xe5:
                    ((EQ_Image*)(g_0x00795790))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    break;
                case 0xf6:
                    ((EQ_Image*)(g_0x00795814))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf6]), one);
                    break;
                case 0xf7:
                    ((EQ_Image*)(g_0x00795818))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf7]), one);
                    break;
                }
            }
            }

            if (PickingCombatSkill != 0) {
                if (PressedAction >= 0x145 && PressedAction <= 0x162) {
                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][PressedAction][0] + 0xf,
                            ScreenRects[CurrentScreen][PressedAction][1] + 0xc,
                            0x280, 0x1e0);

                    c2 = SkillList[PressedAction - 0x145];
                    if (c2 > 0x64) {
                        switch (c2) {
                        case 0x69:
                            ((EQ_Image*)(g_0x00795658))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6b:
                            ((EQ_Image*)(g_0x00795650))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6f:
                            ((EQ_Image*)(g_0x007955e8))->draw((tagRECT*)(&rcA), one);
                            break;
                        }
                    } else {
                        ((EQ_Image*)(g_0x0079541c[SkillDict[c2]->ImageIndex2]))->draw((tagRECT*)(&rcA), one);
                    }
                }
            }

            MainMenuWin.Changed = 0;
            if (MainMenuWin.Visible != 0) {
                if (NeedsFullRedraw != 0
                    || RectUnderCursor[CurrentScreen][0xc8 + 46] != 0
                    || RectDirty[CurrentScreen][0xc8 + 46] != 0) {

                    if (g_PrimaryAttackReady != 0) {   // 0x007cd844
                        g_0x00795584->field_0 = g_pMain2->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 8, 0xa7, 0x2f, 0xce);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf6]), one);
                    }

                    if ((EQ_Equipment*)g_pCharInfo->Inventory[13] != 0)
                        ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[13])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf6]), one);
                }

                if (NeedsFullRedraw != 0
                    || RectUnderCursor[CurrentScreen][0xc8 + 47] != 0
                    || RectDirty[CurrentScreen][0xc8 + 47] != 0) {

                    if (g_PrimaryAttackReady != 0) {   // 0x007cd844
                        g_0x00795584->field_0 = g_pMain2->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x39, 0xa7, 0x60, 0xce);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf7]), one);
                    }

                    if ((EQ_Equipment*)g_pCharInfo->Inventory[11] != 0)
                        ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[11])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf7]), one);

                    if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[11]))) {   // 0x004f0bd4
                        SetRect(&rcA,
                                ScreenRects[CurrentScreen][0xf7][2] - 0x13,
                                ScreenRects[CurrentScreen][0xf7][3] - 0xf,
                                ScreenRects[CurrentScreen][0xf7][2],
                                ScreenRects[CurrentScreen][0xf7][3]);
                        ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                        sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                     (((EQ_Equipment*)g_pCharInfo->Inventory[11])->StackCount - 1)
                                         / ((EQ_Equipment*)g_pCharInfo->Inventory[11])->MaxCharges + 1);

                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                                   ScreenRects[CurrentScreen][0xf7][0] + 0x1a,
                                                   ScreenRects[CurrentScreen][0xf7][1] + 0x1d,
                                                   0xa, g_FontArial10, one);   // 0x0063d3a8
                    }
                }
            }
            break;

        case 1:
            MainMenuWin.Changed = 0;
            if (MainMenuWin.Visible != 0) {
                if (RectUnderCursor[CurrentScreen][0xc8 + 27] != 0
                    || RectDirty[CurrentScreen][0xc8 + 27] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe3) {
                    ((EQ_Image*)(g_0x007957b0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    RectDirty[CurrentScreen][0xc8 + 27] = 0;
                }

                if (RectUnderCursor[CurrentScreen][0xc8 + 28] != 0
                    || RectDirty[CurrentScreen][0xc8 + 28] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe4) {
                    ((EQ_Image*)(g_0x00795794))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    RectDirty[CurrentScreen][0xc8 + 28] = 0;
                }

                if (RectUnderCursor[CurrentScreen][0xc8 + 29] != 0
                    || RectDirty[CurrentScreen][0xc8 + 29] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe5) {
                    ((EQ_Image*)(g_0x00795798))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    RectDirty[CurrentScreen][0xc8 + 29] = 0;
                }

                if (NeedsFullRedraw != 0
                    || RectDirty[CurrentScreen][0xc8 + 37] != 0
                    || RectUnderCursor[CurrentScreen][0xc8 + 37] != 0) {
                    i = 0;
                    cnt2 = 6;
                    do {
                            RectDirty[CurrentScreen][0xc8 + i + 40] = one;
                        i++;
                    } while (--cnt2);
                }
            }

            if (PickingAbilitySkill != 0) {
                for (n = 0; n < SkillListCount; n++) {
                    ((EQ_Image*)(g_0x0079582c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x145 + n]), one);

                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][0x145 + n][0] + 0xf,
                            ScreenRects[CurrentScreen][0x145 + n][1] + 0xc,
                            0x280, 0x1e0);

                    c2 = SkillList[n];
                    if (c2 > 0x64) {
                        switch (c2) {
                        case 0x69:
                            ((EQ_Image*)(g_0x00795654))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6b:
                            ((EQ_Image*)(g_0x0079564c))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6f:
                            ((EQ_Image*)(g_0x007955e4))->draw((tagRECT*)(&rcA), one);
                            break;
                        }
                    } else {
                        ((EQ_Image*)(g_0x0079541c[SkillDict[c2]->ImageIndex]))->draw((tagRECT*)(&rcA), one);
                    }
                }

                if (SkillListCount != 0) {
                    SetRect(&rcA, 0x72, 0xd0, 0x8a, 0x112);
                    SetRect(&rcB, ScreenRects[CurrentScreen][0x163][0],
                                  ScreenRects[CurrentScreen][0x163][3],
                                  0x280, 0x1e0);
                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173

                    if (PressedAction == 0x163)
                        SetRect(&rcA, 0x72, 0xa0, 0x8a, 0xb8);
                    else
                        SetRect(&rcA, 0x72, 0xb8, 0x8a, 0xd0);

                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0x163]), one);
                }
            }

            MainMenuWin.Changed = 0;
            if (MainMenuWin.Visible != 0) {

                for (n = 0; n < 6; n++) {
                    if (NeedsFullRedraw != 0
                        || RectUnderCursor[CurrentScreen][0xc8 + n + 40] != 0
                        || ReleasedAction == n + 0xf0
                        || RectDirty[CurrentScreen][0xc8 + n + 40] != 0
                        || PressedAction == n + 0xf0) {

                        RectDirty[CurrentScreen][0xc8 + n + 40] = 0;

                        k = n + 0xf0;
                        c = g_AbilityList[n];
                        if (c == -1) {
                            if (PressedAction == n + 0xf0)
                                ((EQ_Image*)(g_0x00795930[k - 0xf0 + 6]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            else
                                ((EQ_Image*)(g_0x00795930[k - 0xf0]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                        } else if (c > 0x64) {
                            if (c == 0x6f) {
                                if (PressedAction != n + 0xf0 && g_AltTimerReady != 0)   // 0x007cd846
                                    ((EQ_Image*)(g_0x007955e4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x007955e8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            } else if (c == 0x6b) {
                                if (PressedAction != n + 0xf0
                                    && g_pDisplay->GameTimeMs >= ((unsigned int*)g_pSelf->ActorInfo)[63])
                                    ((EQ_Image*)(g_0x0079564c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x00795650))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            } else if (c == 0x69) {
                                if (PressedAction != n + 0xf0
                                    && g_pDisplay->GameTimeMs >= ((unsigned int*)g_pSelf->ActorInfo)[63])
                                    ((EQ_Image*)(g_0x00795654))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x00795658))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            }
                        } else {
                            ci2 = c; ent = SkillDict[ci2];
                            if (ent->AltTimer == 2) {
                                if (PressedAction != n + 0xf0 && g_AltTimerReady != 0)   // 0x007cd846
                                    ((EQ_Image*)(g_0x0079541c[ent->ImageIndex]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x0079541c[ent->ImageIndex2]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            } else {
                                if (PressedAction != n + 0xf0 && g_DoAbilityAvailable[ci2] != 0)   // 0x007cd7e0
                                    ((EQ_Image*)(g_0x0079541c[ent->ImageIndex]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x0079541c[ent->ImageIndex2]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            }
                        }
                    }
                }

            if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                switch (PressedAction) {
                case 0xe3:
                    ((EQ_Image*)(g_0x007957d4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    break;
                case 0xe4:
                    ((EQ_Image*)(g_0x007957d8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    break;
                case 0xe5:
                    ((EQ_Image*)(g_0x00795790))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    break;
                }
            }
            }

            if (PickingAbilitySkill != 0) {
                if (PressedAction >= 0x145 && PressedAction <= 0x162) {
                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][PressedAction][0] + 0xf,
                            ScreenRects[CurrentScreen][PressedAction][1] + 0xc,
                            0x280, 0x1e0);

                    c2 = SkillList[PressedAction - 0x145];
                    if (c2 > 0x64) {
                        switch (c2) {
                        case 0x69:
                            ((EQ_Image*)(g_0x00795658))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6b:
                            ((EQ_Image*)(g_0x00795650))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6f:
                            ((EQ_Image*)(g_0x007955e8))->draw((tagRECT*)(&rcA), one);
                            break;
                        }
                    } else {
                        ((EQ_Image*)(g_0x0079541c[SkillDict[c2]->ImageIndex2]))->draw((tagRECT*)(&rcA), one);
                    }
                }
            }
            break;

        case 4:
            if (g_ScreenMode == 2 && g_pEQMain->CurrentScreen != 4)
                break;
            /* fall through */

        case 0:
            MainMenuWin.Changed = 0;
            if (MainMenuWin.Visible != 0) {
                if (RectUnderCursor[0][0xc8 + 27] != 0
                    || RectDirty[0][0xc8 + 27] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe3) {
                    ((EQ_Image*)(g_0x007957ac))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    RectDirty[CurrentScreen][0xc8 + 27] = 0;
                }

                if (RectUnderCursor[0][0xc8 + 28] != 0
                    || RectDirty[0][0xc8 + 28] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe4) {
                    ((EQ_Image*)(g_0x007957b0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    RectDirty[CurrentScreen][0xc8 + 28] = 0;
                }

                if (RectUnderCursor[0][0xc8 + 29] != 0
                    || RectDirty[0][0xc8 + 29] != 0
                    || NeedsFullRedraw != 0
                    || ReleasedAction == 0xe5) {
                    ((EQ_Image*)(g_0x00795798))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    RectDirty[0][0xc8 + 29] = 0;
                }

                if (PressedAction >= 0 && ReleasedAction != PressedAction) {
                    switch (PressedAction) {
                    case 0xe3:
                        ((EQ_Image*)(g_0x007957d0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                        break;
                    case 0xe4:
                        ((EQ_Image*)(g_0x007957d4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                        break;
                    case 0xe5:
                        ((EQ_Image*)(g_0x00795790))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                        break;
                    case 0xe6:
                        ((EQ_Image*)(g_0x007957f8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 18]), one);
                        break;
                    case 0xe7:
                        if (g_InvitePending != 0)   // 0x007f6afa
                            ((EQ_Image*)(g_0x007957e8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 19]), one);
                        else
                            ((EQ_Image*)(g_0x0079577c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 19]), one);
                        break;
                    case 0xe8:
                        ((EQ_Image*)(g_0x0079576c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 20]), one);
                        break;
                    case 0xe9:
                        ((EQ_Image*)(g_0x007957e4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 21]), one);
                        break;
                    case 0xea:
                        if ((char)g_pControlledPlayer->StandingState == 0x6e)
                            ((EQ_Image*)(g_0x00795764))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 22]), one);
                        else
                            ((EQ_Image*)(g_0x007957f0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 22]), one);
                        break;
                    case 0xeb:
                        if (g_RunMode != 0) {   // 0x0079856d
                            ((EQ_Image*)(g_0x007957f4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 23]), one);
                        } else {
                            g_0x00795584->field_0 = g_pMain2->OverlayHandle;
                            SetRect(&g_0x00795584->field_4, one, 0x1cd, 0x66, 0x1df);
                            ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 23]), one);
                        }
                        break;
                    }
                }

                if (RectUnderCursor[0][0xc8 + 30] != 0 || ReleasedAction == 0xe6 || NeedsFullRedraw != 0) {
                    if (PressedAction != 0xe6) {
                        g_0x00795584->field_0 = g_pEQMain->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x212, 0x14b, 0x277, 0x15d);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 18]), one);
                    }
                }

                if (RectUnderCursor[0][0xc8 + 31] != 0 || ReleasedAction == 0xe7 || NeedsFullRedraw != 0) {
                    if (PressedAction != 0xe7) {
                        if (g_InvitePending != 0) {   // 0x007f6afa
                            ((EQ_Image*)(g_0x007957e0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 19]), one);
                        } else {
                            g_0x00795584->field_0 = g_pEQMain->OverlayHandle;
                            SetRect(&g_0x00795584->field_4, 0x212, 0x162, 0x277, 0x174);
                            ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 19]), one);
                        }
                    }
                }

                if (RectUnderCursor[0][0xc8 + 32] != 0 || ReleasedAction == 0xe8 || NeedsFullRedraw != 0) {
                    if (PressedAction != 0xe8) {
                        g_0x00795584->field_0 = g_pEQMain->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x212, 0x179, 0x277, 0x18b);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 20]), one);
                    }
                }

                if (RectUnderCursor[0][0xc8 + 34] != 0 || ReleasedAction == 0xea || NeedsFullRedraw != 0) {
                    if (PressedAction != 0xea) {
                        if ((char)g_pControlledPlayer->StandingState == 0x6e) {
                            ((EQ_Image*)(g_0x00795760))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 22]), one);
                        } else {
                            g_0x00795584->field_0 = g_pEQMain->OverlayHandle;
                            SetRect(&g_0x00795584->field_4, 0x212, 0x1a7, 0x277, 0x1b9);
                            ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 22]), one);
                        }
                    }
                }

                if (RectUnderCursor[0][0xc8 + 33] != 0 || ReleasedAction == 0xe9 || NeedsFullRedraw != 0) {
                    if (PressedAction != 0xe9) {
                        g_0x00795584->field_0 = g_pEQMain->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x212, 0x190, 0x277, 0x1a2);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 21]), one);
                    }
                }

                if (RectUnderCursor[0][0xc8 + 35] != 0 || ReleasedAction == 0xeb || NeedsFullRedraw != 0) {
                    if (PressedAction != 0xeb) {
                        if (g_RunMode != 0) {   // 0x0079856d
                            g_0x00795584->field_0 = g_pEQMain->OverlayHandle;
                            SetRect(&g_0x00795584->field_4, 0x212, 0x1be, 0x277, 0x1d0);
                        } else {
                            g_0x00795584->field_0 = g_pMain2->OverlayHandle;
                            SetRect(&g_0x00795584->field_4, 0x200, 0x1c0, 0x265, 0x1d2);
                        }
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 23]), one);
                    }
                }
            }
            break;
        }

        InventoryWin.Changed = 0;
        if (InventoryWin.Visible != 0) {
            if (MerchantOpen != 0) {
                ((EQ_Image*)(g_0x0079596c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 18]), one);
                SetRect(&rcA, 0xe9, 0x145, 0xf0, 0x1e0);
                SetRect(&rcB, 0x70, 0x145, 0x77, 0x1e0);
                drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
            } else if (LootOpen != 0) {
                ((EQ_Image*)(g_0x0079596c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 18]), one);
                SetRect(&rcA, 0xe9, 0x145, 0xf0, 0x1e0);
                SetRect(&rcB, 0x70, 0x145, 0x77, 0x1e0);
                drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
            } else if (TradeOpen != 0) {
                if (g_pTradeTarget != 0 && (char)g_pTradeTarget->Type == one) {
                    SetRect(&rcA, 0x190, 0, 0x207, 0x1e0);
                    SetRect(&rcB, 0, 0, 0x280, 0x1e0);
                    drawPartial(g_pMain14->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                } else {
                    ((EQ_Image*)(g_0x00795a3c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 19]), one);
                }

                SetRect(&rcA, 0xe9, 0x13b, 0xf0, 0x1e0);
                SetRect(&rcB, 0x70, 0x13b, 0x77, 0x1e0);
                drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
            } else if (BankOpen != 0) {
                SetRect(&rcA, 0x79, 0, 0xf0, 0x1e0);
                drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(ScreenRects[CurrentScreen][0x4f + 105]), one); // 0x0046a173

                SetRect(&rcA, 0xe9, 0x13b, 0xf0, 0x1e0);
                SetRect(&rcB, 0x70, 0x13b, 0x77, 0x1e0);
                drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
            }

            if (MerchantOpen != 0 || LootOpen != 0) {
                RectDirty[CurrentScreen][0xf8 + 125] = 0;

                if (MerchantOpen != 0) {
                    n = 0;
                    nb = 0;
                    do {
                        RectDirty[CurrentScreen][0xf8 + nb + 12] = 0;
                        RectDirty[CurrentScreen][0xf8 + 45] = one;
                        RectDirty[CurrentScreen][0xf8 + 46] = one;

                        sq = n + ItemListPage * 2;
                        entp = (EQ_Equipment**)&ItemList[sq];
                        if (*entp != 0) {
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0xf8 + nb + 12][0] + 3,
                                    ScreenRects[CurrentScreen][0xf8 + nb + 12][1] + 3,
                                    0x280, 0x1e0);
                            DrawImage((tagRECT*)(&rcA), (*entp)->IconID);

                            if (IsStackable((EQ_Item*)(*entp))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + nb + 12][2] - 0x12,
                                        ScreenRects[CurrentScreen][0xf8 + nb + 12][3] - 0xe,
                                        ScreenRects[CurrentScreen][0xf8 + nb + 12][2],
                                        ScreenRects[CurrentScreen][0xf8 + nb + 12][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                             ((*entp)->StackCount - 1) / (*entp)->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][0xf8 + nb + 12][2] - 0xd,
                                    ScreenRects[CurrentScreen][0xf8 + nb + 12][3] - 9,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                        n++;
                        nb++;
                    } while (n < 0xc);

                    RectDirty[CurrentScreen][0xf8 + 11] = 0;
                    RectDirty[CurrentScreen][0xf8 + 45] = one;
                    RectDirty[CurrentScreen][0xf8 + 46] = one;

                    if (SelectedItem != 0 && *SelectedItem != 0) {
                        SetRect(&rcA,
                                ScreenRects[CurrentScreen][0xf8 + 11][0] + 3,
                                ScreenRects[CurrentScreen][0xf8 + 11][1] + 3,
                                0x280, 0x1e0);
                        DrawImage((tagRECT*)(&rcA), (*SelectedItem)->IconID);

                        if (IsStackable((EQ_Item*)(*SelectedItem))) {   // 0x004f0bd4
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0xf8 + 11][2] - 0x12,
                                    ScreenRects[CurrentScreen][0xf8 + 11][3] - 0xe,
                                    ScreenRects[CurrentScreen][0xf8 + 11][2],
                                    ScreenRects[CurrentScreen][0xf8 + 11][3]);
                            ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                            sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                         (((EQ_Equipment*)*SelectedItem)->StackCount - 1) / ((EQ_Equipment*)*SelectedItem)->MaxCharges + 1);
                            g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                ScreenRects[CurrentScreen][0xf8 + 11][2] - 0xd,
                                ScreenRects[CurrentScreen][0xf8 + 11][3] - 9,
                                0xa, g_FontArial10, one);   // 0x0063d3a8
                        }
                    }
                } else if (LootOpen != 0) {
                    n = 0;
                    nb = 0;
                    do {
                        RectDirty[CurrentScreen][0xf8 + nb + 27] = 0;
                        RectDirty[CurrentScreen][0xf8 + 45] = one;
                        RectDirty[CurrentScreen][0xf8 + 46] = one;

                        sq = n + ItemListPage * 2;
                        entp = (EQ_Equipment**)&ItemList[sq];
                        if (*entp != 0) {
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0xf8 + nb + 27][0] + 3,
                                    ScreenRects[CurrentScreen][0xf8 + nb + 27][1] + 3,
                                    0x280, 0x1e0);
                            ((EQ_Image*)(g_0x0079541c[(*entp)->IconID]))->draw((tagRECT*)(&rcA), one);

                            if (IsStackable((EQ_Item*)(*entp))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + nb + 27][2] - 0x12,
                                        ScreenRects[CurrentScreen][0xf8 + nb + 27][3] - 0xe,
                                        ScreenRects[CurrentScreen][0xf8 + nb + 27][2],
                                        ScreenRects[CurrentScreen][0xf8 + nb + 27][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                             ((*entp)->StackCount - 1) / (*entp)->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][0xf8 + nb + 27][2] - 0xd,
                                    ScreenRects[CurrentScreen][0xf8 + nb + 27][3] - 9,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                        n++;
                        nb++;
                    } while (n < 0x10);
                }

                if (MerchantOpen != 0 && LootOpen == 0 && SelectedItem != 0) {
                    n = 0;
                    i2 = 0;
                    jv = 0;
                    do {
                        if (*SelectedItem != 0
                                && *SelectedItem == ItemList[(short)(n + ItemListPage * 2)]) {
                            if (FrameFlip == 0) {
                                ItemBlink ^= one;
                            }

                            if (ItemBlink != 0) {
                                SetRect(&rcA, 0x167, 0x8a, 0x196, 0xb9);
                            } else {
                                SetRect(&rcA, 0x167, 0xb9, 0x196, 0xe8);
                            }

                            drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                         ScreenRects[CurrentScreen][0xf8 + jv + 12]), one);
                            RectUnderCursor[CurrentScreen][0xf8 + 45] = one;
                            RectUnderCursor[CurrentScreen][0xf8 + 46] = one;
                        }
                        n++;
                        jv++;
                    } while (n < 0xc);
                }

                if (MerchantOpen != 0) {
                    sk = ItemListPage * 2 - 1;
                }
                if (LootOpen != 0) {
                    sk = ItemListPage * 2 - 1;
                }

                RectDirty[CurrentScreen][0xf8 + 45] = 0;
                if (sk >= 0) {
                    ed = (EQ_Equipment**)&ItemList[sk];
                    cnte = sk + 1;
                    do {
                        if (*ed != 0) {
                            RectDirty[CurrentScreen][0xf8 + 45] = one;
                        }
                        ed--;
                    } while (--cnte);
                }

                if (RectDirty[CurrentScreen][0xf8 + 45] != 0) {
                    RectDirty[CurrentScreen][0xf8 + 45] = 0;
                    ((EQ_Image*)(g_0x007959cc))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 45]), one);
                }

                if (MerchantOpen != 0) {
                    sk = ItemListPage * 2 + 0xc;
                }
                if (LootOpen != 0) {
                    sk = ItemListPage * 2 + 0x10;
                }

                RectDirty[CurrentScreen][0xf8 + 46] = 0;
                if (sk < 0x1e) {
                    entp = (EQ_Equipment**)&ItemList[sk];
                    cnt = 0x1e - sk;
                    do {
                        if (*entp != 0) {
                            RectDirty[CurrentScreen][0xf8 + 46] = one;
                        }
                        entp++;
                    } while (--cnt);
                }

                if (RectDirty[CurrentScreen][0xf8 + 46] != 0) {
                    RectDirty[CurrentScreen][0xf8 + 46] = 0;
                    ((EQ_Image*)(g_0x007959d0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 46]), one);
                }

                if (MerchantOpen != 0 && g_pMerchant != 0) {
                    strcpy(numBuf, g_pEverQuest->trimName(g_pMerchant->Name));  // 0x005c63c0; 0x00537d39
                    strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                }

                if (LootOpen != 0) {
                    if (g_pCorpse != 0) {
                        strcpy(numBuf, g_pEverQuest->trimName(g_pCorpse->Name));  // 0x005c63c0; 0x00537d39
                        strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                    } else {
                        strcpy(numBuf, "corpse");  // 0x005c63c0; 0x00600c94
                    }
                }

                g_pTextO->WriteTextHD(numBuf, 0xa, 0xd, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                if (MerchantOpen != 0) {
                    if (PressedAction == 0x112) {
                        if (SelectedItemIndex >= 0x1e && SelectedItem != 0 && *SelectedItem != 0) {
                            SetRect(&rcA, 0x168, 0x77, 0x1b6, 0x89);
                        } else {
                            SetRect(&rcA, 0x168, 0x64, 0x1b6, 0x76);
                        }
                    } else {
                        if (SelectedItemIndex >= 0x1e && SelectedItem != 0 && *SelectedItem != 0) {
                            SetRect(&rcA, 0x168, 0x51, 0x1b6, 0x63);
                        } else {
                            SetRect(&rcA, 0x106, 0x1c2, 0x154, 0x1d4);
                        }
                    }

                    drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0xf8 + 26]), one);
                }

                if (MerchantOpen != 0 && MerchantReady == 0) {
                    if (SelectedItemIndex >= 0x1e && SelectedItem != 0 && *SelectedItem != 0) {
                        SetRect(&rcA, 0x168, 0x77, 0x1b6, 0x89);
                    } else {
                        SetRect(&rcA, 0x168, 0x64, 0x1b6, 0x76);
                    }

                    drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0xf8 + 26]), one);
                }

                if (PressedAction != -1) {
                    switch (PressedAction) {
                    case 0x110:
                        ((EQ_Image*)(g_0x00795970))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 24]), one);
                        break;
                    case 0x111:
                        ((EQ_Image*)(g_0x00795974))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 25]), one);
                        break;
                    case 0x123:
                        ((EQ_Image*)(g_0x00795970))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 43]), one);
                        break;
                    case 0x124:
                        ((EQ_Image*)(g_0x00795974))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 44]), one);
                        break;
                    }
                } else {
                    if (MerchantOpen != 0) {
                        SetRect(&rcA, 0x1af, 0x1b2, 0x1d6, 0x1d3);
                        drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 24]), one);

                        SetRect(&rcA, 0x1e0, 0x1b2, 0x207, 0x1d3);
                        drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 25]), one);
                    }

                    if (LootOpen != 0) {
                        SetRect(&rcA, 0x1af, 0x1b2, 0x1d6, 0x1d3);
                        drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 43]), one);

                        SetRect(&rcA, 0x1e0, 0x1b2, 0x207, 0x1d3);
                        drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 44]), one);
                    }
                }
            } else if (TradeOpen != 0) {
                    if (g_pTradeTarget != 0 && (char)g_pTradeTarget->Type == one) {
                        SetRect(&rcA, 0x190, 0, 0x207, 0x1e0);
                        SetRect(&rcB, 0, 0, 0x280, 0x1e0);
                        drawPartial(g_pMain14->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173

                        strcpy(numBuf, this->truncateTextToWidth(g_pEverQuest->trimName(g_pTradeTarget->Name), 0x5a, 0));  // 0x005c63c0; 0x00537d39; 0x00470e08
                        g_pTextO->WriteTextHD(numBuf, 0xa, 0xf, 0xe, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                        e = (EQ_Equipment**)TradeMyItems;
                        cnt2 = 0;
                        cnt = 4;
                        do {
                            if (*e != 0) {
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + cnt2 + 62][0] + 3,
                                        ScreenRects[CurrentScreen][0xf8 + cnt2 + 62][1] + 3,
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x0079541c[(*e)->IconID]))->draw((tagRECT*)(&rcA), one);

                                if (IsStackable((EQ_Item*)(*e))) {   // 0x004f0bd4
                                    SetRect(&rcA,
                                            ScreenRects[CurrentScreen][0xf8 + cnt2 + 62][2] - 0x12,
                                            ScreenRects[CurrentScreen][0xf8 + cnt2 + 62][3] - 0xe,
                                            ScreenRects[CurrentScreen][0xf8 + cnt2 + 62][2],
                                            ScreenRects[CurrentScreen][0xf8 + cnt2 + 62][3]);
                                    ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                    sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                                 ((*e)->StackCount - 1) / (*e)->MaxCharges + 1);
                                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                        ScreenRects[CurrentScreen][0xf8 + cnt2 + 62][2] - 0xd,
                                        ScreenRects[CurrentScreen][0xf8 + cnt2 + 62][3] - 9,
                                        0xa, g_FontArial10, one);   // 0x0063d3a8
                                }
                            }
                            cnt2++;
                            e++;
                        } while (--cnt);

                        sprintf(numBuf, "%d", TradeMyMoney[0]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x32, 0x10f, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeMyMoney[1]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x32, 0x120, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeMyMoney[2]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x32, 0x131, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeMyMoney[3]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x32, 0x142, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                        if (PressedAction != -1) {
                            if (PressedAction == 0x143) {
                                SetRect(&rcA, 0x168, 0x140, 0x190, 0x168);
                                drawPartial(g_pMain14->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                             ScreenRects[CurrentScreen][0xf8 + 75]), one);
                            }

                            if (PressedAction == 0x144) {
                                ((EQ_Image*)(g_0x00795a44))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 76]), one);
                            }
                        }

                        if (TradeAcceptedSelf != 0) {
                            SetRect(&rcA, 0x168, 0x140, 0x190, 0x168);
                            drawPartial(g_pMain14->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                         ScreenRects[CurrentScreen][0xf8 + 75]), one);
                        }
                    } else {
                        ((EQ_Image*)(g_0x00795a3c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 19]), one);

                        strcpy(numBuf, this->truncateTextToWidth(g_pEverQuest->trimName(g_pTradeTarget->Name), 0x5a, 0));  // 0x005c63c0; 0x00537d39; 0x00470e08
                        if (TradeAcceptedOther != 0)
                            g_pTextO->WriteTextHD(numBuf, 0xa, 0xf, 0xe, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        else
                            g_pTextO->WriteTextHD(numBuf, 0xa, 0xf, 0xd, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                        strcpy(numBuf, this->truncateTextToWidth(g_pSelf->Name, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                        if (TradeAcceptedSelf != 0)
                            g_pTextO->WriteTextHD(numBuf, 0x73, 0xf, 0xe, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x73, 0xf, 0xd, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                        e = (EQ_Equipment**)TradeTargetItems;
                        cnt2 = 0;
                        cnt = 8;
                        do {
                            if (*e != 0) {
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + cnt2 + 52][0] + 3,
                                        ScreenRects[CurrentScreen][0xf8 + cnt2 + 52][1] + 3,
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x0079541c[(*e)->IconID]))->draw((tagRECT*)(&rcA), one);

                                if (IsStackable((EQ_Item*)(*e))) {   // 0x004f0bd4
                                    SetRect(&rcA,
                                            ScreenRects[CurrentScreen][0xf8 + cnt2 + 52][2] - 0x12,
                                            ScreenRects[CurrentScreen][0xf8 + cnt2 + 52][3] - 0xe,
                                            ScreenRects[CurrentScreen][0xf8 + cnt2 + 52][2],
                                            ScreenRects[CurrentScreen][0xf8 + cnt2 + 52][3]);
                                    ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                    sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                                 ((*e)->StackCount - 1) / (*e)->MaxCharges + 1);
                                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                        ScreenRects[CurrentScreen][0xf8 + cnt2 + 52][2] - 0xd,
                                        ScreenRects[CurrentScreen][0xf8 + cnt2 + 52][3] - 9,
                                        0xa, g_FontArial10, one);   // 0x0063d3a8
                                }
                            }
                            cnt2++;
                            e++;
                        } while (--cnt);

                        i = 0;
                        e = (EQ_Equipment**)TradeMyItems;
                        cnt = 8;
                        do {
                            if (*e != 0) {
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + i + 62][0] + 3,
                                        ScreenRects[CurrentScreen][0xf8 + i + 62][1] + 3,
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x0079541c[(*e)->IconID]))->draw((tagRECT*)(&rcA), one);

                                if (IsStackable((EQ_Item*)(*e))) {   // 0x004f0bd4
                                    SetRect(&rcA,
                                            ScreenRects[CurrentScreen][0xf8 + i + 62][2] - 0x12,
                                            ScreenRects[CurrentScreen][0xf8 + i + 62][3] - 0xe,
                                            ScreenRects[CurrentScreen][0xf8 + i + 62][2],
                                            ScreenRects[CurrentScreen][0xf8 + i + 62][3]);
                                    ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                    sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                                 ((*e)->StackCount - 1) / (*e)->MaxCharges + 1);
                                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                        ScreenRects[CurrentScreen][0xf8 + i + 62][2] - 0xd,
                                        ScreenRects[CurrentScreen][0xf8 + i + 62][3] - 9,
                                        0xa, g_FontArial10, one);   // 0x0063d3a8
                                }
                            }
                            i++;
                            e++;
                        } while (--cnt);

                        sprintf(numBuf, "%d", TradeTargetMoney[0]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x2d, 0xf6, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeTargetMoney[1]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x2d, 0x107, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeTargetMoney[2]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x2d, 0x118, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeTargetMoney[3]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x2d, 0x129, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                        sprintf(numBuf, "%d", TradeMyMoney[0]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x78, 0xf6, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeMyMoney[1]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x78, 0x107, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeMyMoney[2]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x78, 0x118, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        sprintf(numBuf, "%d", TradeMyMoney[3]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x78, 0x129, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                        if (PressedAction != -1) {
                            if (PressedAction == 0x143) {
                                ((EQ_Image*)(g_0x00795a40))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 75]), one);
                            }

                            if (PressedAction == 0x144) {
                                ((EQ_Image*)(g_0x00795a44))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 76]), one);
                            }
                        }

                        if (TradeAcceptedSelf != 0) {
                            ((EQ_Image*)(g_0x00795a40))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 75]), one);
                        }
                    }
                } else if (BankOpen != 0) {
                    SetRect(&rcA, 0x79, 0, 0xf0, 0x1e0);
                    drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0x4f + 105]), one);

                    if (HouseBankOpen != 0) {
                        strcpy(numBuf, "House Chest");  // 0x005c63c0; 0x00600ca4
                    } else {
                        strcpy(numBuf, this->truncateTextToWidth(g_pEverQuest->trimName(g_pBanker->Name), 0x5a, 0));  // 0x005c63c0; 0x00537d39; 0x00470e08
                    }
                    g_pTextO->WriteTextHD(numBuf, 0xa, 0xf, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    if (HouseBankOpen != 0) {
                        i = 0;
                        e3 = (EQ_Equipment**)HouseBankItems;
                        cnt = 8;
                        do {
                            if (*e3 != 0) {
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + i + 91][0] + 3,
                                        ScreenRects[CurrentScreen][0x4f + i + 91][1] + 3,
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x0079541c[(*e3)->IconID]))->draw((tagRECT*)(&rcA), one);

                                if (IsStackable((EQ_Item*)(*e3))) {   // 0x004f0bd4
                                    SetRect(&rcA,
                                            ScreenRects[CurrentScreen][0x4f + i + 91][2] - 0x12,
                                            ScreenRects[CurrentScreen][0x4f + i + 91][3] - 0xe,
                                            ScreenRects[CurrentScreen][0x4f + i + 91][2],
                                            ScreenRects[CurrentScreen][0x4f + i + 91][3]);
                                    ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                    sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                                 ((*e3)->StackCount - 1) / (*e3)->MaxCharges + 1);
                                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                        ScreenRects[CurrentScreen][0x4f + i + 91][2] - 0xd,
                                        ScreenRects[CurrentScreen][0x4f + i + 91][3] - 9,
                                        0xa, g_FontArial10, one);   // 0x0063d3a8
                                }
                            }
                            i++;
                            e3++;
                        } while (--cnt);
                    } else {
                        jx = 0;
                        cnt = 8;
                        do {
                            if ((EQ_Equipment*)g_pCharInfo->InventoryBankItem[jx] != 0) {
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + jx + 91][0] + 3,
                                        ScreenRects[CurrentScreen][0x4f + jx + 91][1] + 3,
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->InventoryBankItem[jx])->IconID]))->draw((tagRECT*)(&rcA), one);

                                if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->InventoryBankItem[jx]))) {   // 0x004f0bd4
                                    SetRect(&rcA,
                                            ScreenRects[CurrentScreen][0x4f + jx + 91][2] - 0x12,
                                            ScreenRects[CurrentScreen][0x4f + jx + 91][3] - 0xe,
                                            ScreenRects[CurrentScreen][0x4f + jx + 91][2],
                                            ScreenRects[CurrentScreen][0x4f + jx + 91][3]);
                                    ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                    sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                                 (((EQ_Equipment*)g_pCharInfo->InventoryBankItem[jx])->StackCount - 1)
                                                     / ((EQ_Equipment*)g_pCharInfo->InventoryBankItem[jx])->MaxCharges + 1);
                                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                        ScreenRects[CurrentScreen][0x4f + jx + 91][2] - 0xd,
                                        ScreenRects[CurrentScreen][0x4f + jx + 91][3] - 9,
                                        0xa, g_FontArial10, one);   // 0x0063d3a8
                                }
                            }
                            jx++;
                        } while (--cnt);
                    }

                    if (HouseBankOpen != 0) {
                        sprintf(numBuf, "%d", HouseBankMoney[0]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x4f + 101][0] + 0x28,
                            ScreenRects[CurrentScreen][0x4f + 101][1] + 5,
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", HouseBankMoney[1]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x4f + 102][0] + 0x28,
                            ScreenRects[CurrentScreen][0x4f + 102][1] + 5,
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", HouseBankMoney[2]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x4f + 103][0] + 0x28,
                            ScreenRects[CurrentScreen][0x4f + 103][1] + 5,
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", HouseBankMoney[3]);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x4f + 104][0] + 0x28,
                            ScreenRects[CurrentScreen][0x4f + 104][1] + 5,
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                    } else {
                        sprintf(numBuf, "%d", g_pCharInfo->BankPlatinum);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x4f + 101][0] + 0x28,
                            ScreenRects[CurrentScreen][0x4f + 101][1] + 5,
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", g_pCharInfo->BankGold);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x4f + 102][0] + 0x28,
                            ScreenRects[CurrentScreen][0x4f + 102][1] + 5,
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", g_pCharInfo->BankSilver);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x4f + 103][0] + 0x28,
                            ScreenRects[CurrentScreen][0x4f + 103][1] + 5,
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", g_pCharInfo->BankCopper);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x4f + 104][0] + 0x28,
                            ScreenRects[CurrentScreen][0x4f + 104][1] + 5,
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                    }
                } else if (InspectActive != 0) {
                    if (InspectTarget != 0) {
                        strcpy(numBuf, this->truncateTextToWidth(g_pEverQuest->trimName(InspectTarget->Name), 0x5a, 0));  // 0x005c63c0; 0x00537d39; 0x00470e08
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x163 + 2][0] + 5,
                            ScreenRects[CurrentScreen][0x163 + 2][1],
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                    }

                    displayUserText(); // 0x00484eee
                }

                if (InspectActive == 0 && PressedAction != 0x21) {
                    SetRect(&rcA, 0x8e, 0xe8, 0xdd, 0xfb);
                    drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][33]), one);
                }

                if (PressedAction >= 0)
                switch (PressedAction) {
                case 0x1e:
                    if (SkillsSubScreen == 0 && MerchantOpen == 0 && LootOpen == 0
                        && TradeOpen == 0 && BankOpen == 0) {
                        ((EQ_Image*)(g_0x00795840))->draw((tagRECT*)(ScreenRects[CurrentScreen][30]), one);
                    }
                    break;
                case 0x1f:
                    if (SkillsSubScreen != 0 && MerchantOpen == 0 && LootOpen == 0
                        && TradeOpen == 0 && BankOpen == 0) {
                        ((EQ_Image*)(g_0x00795844))->draw((tagRECT*)(ScreenRects[CurrentScreen][31]), one);
                    }
                    break;
                case 0x21:
                    ((EQ_Image*)(g_0x0079584c))->draw((tagRECT*)(ScreenRects[CurrentScreen][33]), one);
                    break;
                case 0x22:
                    ((EQ_Image*)(g_0x00795928))->draw((tagRECT*)(ScreenRects[CurrentScreen][34]), one);
                    break;
                case 0x199:
                    if ((g_pCharInfo->Expansions & 4) != 0 || (char)g_pSelf->IsGameMaster != 0) {
                        ((EQ_Image*)(g_0x007957dc))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 54]), one);
                        g_pTextO->WriteTextHD("ADV", // 0x0049bf8c; 0x00600c90
                            ScreenRects[CurrentScreen][0x163 + 54][0] + 0xd,
                            ScreenRects[CurrentScreen][0x163 + 54][1] + 2,
                            0x14, g_FontArial14, one);   // 0x0063d3b0
                    }
                    break;
                case 0x1c0:
                    if ((g_pCharInfo->Expansions & 4) != 0 || (char)g_pSelf->IsGameMaster != 0) {
                        ((EQ_Image*)(g_0x007957dc))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 93]), one);
                        g_pTextO->WriteTextHD("FACE", // 0x0049bf8c; 0x00600c9c
                            ScreenRects[CurrentScreen][0x163 + 93][0] + 0xa,
                            ScreenRects[CurrentScreen][0x163 + 93][1] + 2,
                            0x14, g_FontArial14, one);   // 0x0063d3b0
                    }
                    break;
                }

                if (PressedAction != 0x199) {
                    if ((g_pCharInfo->Expansions & 4) != 0 || (char)g_pSelf->IsGameMaster != 0) {
                        ((EQ_Image*)(g_0x007959b0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 54]), one);
                        g_pTextO->WriteTextHD("ADV", // 0x0049bf8c; 0x00600c90
                            ScreenRects[CurrentScreen][0x163 + 54][0] + 0xd,
                            ScreenRects[CurrentScreen][0x163 + 54][1] + 2,
                            0x14, g_FontArial14, one);   // 0x0063d3b0
                    }
                }

                if (PressedAction != 0x1c0) {
                    if ((g_pCharInfo->Expansions & 4) != 0 || (char)g_pSelf->IsGameMaster != 0) {
                        ((EQ_Image*)(g_0x007959b0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 93]), one);
                        g_pTextO->WriteTextHD("FACE", // 0x0049bf8c; 0x00600c9c
                            ScreenRects[CurrentScreen][0x163 + 93][0] + 0xa,
                            ScreenRects[CurrentScreen][0x163 + 93][1] + 2,
                            0x14, g_FontArial14, one);   // 0x0063d3b0
                    }
                }

                if (PressedAction != 0x22) {
                    SetRect(&rcA, 0x9d, 0x1c3, 0xcc, 0x1d5);
                    drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][34]), one);
                }

                if (PressedAction != 0x1e) {
                    if (SkillsSubScreen != 0) {
                        ((EQ_Image*)(g_0x00795840))->draw((tagRECT*)(ScreenRects[CurrentScreen][30]), one);
                    } else {
                        SetRect(&rcA, 8, 0xc, 0x39, 0x1f);
                        drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][30]), one);
                    }
                }

                if (PressedAction != 0x1f) {
                    if (SkillsSubScreen != 0) {
                        SetRect(&rcA, 0x3e, 0xc, 0x6e, 0x1f);
                        drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][31]), one);
                    } else {
                        ((EQ_Image*)(g_0x00795844))->draw((tagRECT*)(ScreenRects[CurrentScreen][31]), one);
                    }
                }

                if (SkillsSubScreen != 0) {
                    ((EQ_Image*)(g_0x00795840))->draw((tagRECT*)(ScreenRects[CurrentScreen][30]), one);
                    RectDirty[CurrentScreen][0x1e] = 0;
                    ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(ScreenRects[CurrentScreen][42]), one);

                    if (PressedAction == 0x28) {
                        ((EQ_Image*)(g_0x007957a0))->draw((tagRECT*)(ScreenRects[CurrentScreen][40]), one);
                    } else {
                        SetRect(&rcA, 0x61, 0x23, 0x6b, 0x34);
                        drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][40]), one);
                    }

                    if (PressedAction == 0x29) {
                        ((EQ_Image*)(g_0x007957a4))->draw((tagRECT*)(ScreenRects[CurrentScreen][41]), one);
                    } else {
                        SetRect(&rcA, 0x61, 0x1c1, 0x6b, 0x1d2);
                        drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][41]), one);
                    }

                    drawSkills(); // 0x004800f5
                } else {
                    short offense, encumb, maxHP, defense;
                    int sum1, sum3;
                    offense = CalcOffense(); // 0x00471236
                    encumb = g_pCharInfo->cur_encumbrance(); // 0x004bbb78
                    strThunk = (g_pCharInfo->*us.m)();
                    curHP = g_pCharInfo->Cur_HP(0); // 0x004b912f
                    maxHP = g_pCharInfo->Max_HP(0); // 0x004b92ec
                    defense = CalcDefense(); // 0x004712bc
                    stv.sta = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Sta)();   // 0x004bb127 (re-typed: the caller's short result kept)
                    stv.str = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Str)();   // 0x004bafcb (re-typed: the caller's short result kept)
                    stv.agi = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Agi)();   // 0x004bb5d8 (re-typed: the caller's short result kept)
                    stv.dex = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Dex)();   // 0x004bb34e (re-typed: the caller's short result kept)
                    stv.intel = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Int)();   // 0x004bb484 (re-typed: the caller's short result kept)
                    stv.cha = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Cha)();   // 0x004bb255 (re-typed: the caller's short result kept)
                    stv.wis = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Wis)();   // 0x004bb726 (re-typed: the caller's short result kept)
                    stv.svPoison = g_pCharInfo->save_poison(g_pCharInfo->Level); // 0x004bae34
                    stv.svMagic = g_pCharInfo->save_magic(g_pCharInfo->Level); // 0x004ba710
                    stv.svDisease = g_pCharInfo->save_disease(g_pCharInfo->Level); // 0x004bac4f
                    stv.svFire = g_pCharInfo->save_fire(g_pCharInfo->Level); // 0x004ba8c1
                    stv.svCold = g_pCharInfo->save_cold(g_pCharInfo->Level); // 0x004baa95

                    if (DrawnLevel == 0) {
                        DrawnLevel = g_pCharInfo->Level;
                        DrawnCurrentHp = curHP;
                        DrawnMaxHp = maxHP;
                        DrawnDefense = defense;
                        DrawnOffense = offense;
                        DrawnSta = stv.sta;
                        DrawnStr = stv.str;
                        DrawnAgi = stv.agi;
                        DrawnDex = stv.dex;
                        DrawnInt = stv.intel;
                        DrawnCha = stv.cha;
                        DrawnWis = stv.wis;
                        DrawnSavePoison = stv.svPoison;
                        DrawnSaveMagic = stv.svMagic;
                        DrawnSaveDisease = stv.svDisease;
                        DrawnSaveFire = stv.svFire;
                        DrawnSaveCold = stv.svCold;
                        DrawnEncumbrance = encumb;
                        DrawnStrThunk = strThunk;
                    }

                    if (DrawnLevel != g_pCharInfo->Level) {
                        NeedsRedraw = one;
                    }
                    if (DrawnCurrentHp != curHP) {
                        NeedsRedraw = one;
                    }
                    if (DrawnMaxHp != maxHP) {
                        NeedsRedraw = one;
                    }
                    if (DrawnDefense != defense) {
                        NeedsRedraw = one;
                    }
                    if (DrawnOffense != offense) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSta != stv.sta) {
                        NeedsRedraw = one;
                    }
                    if (DrawnStr != stv.str) {
                        NeedsRedraw = one;
                    }
                    if (DrawnAgi != stv.agi) {
                        NeedsRedraw = one;
                    }
                    if (DrawnDex != stv.dex) {
                        NeedsRedraw = one;
                    }
                    if (DrawnInt != stv.intel) {
                        NeedsRedraw = one;
                    }
                    if (DrawnCha != stv.cha) {
                        NeedsRedraw = one;
                    }
                    if (DrawnWis != stv.wis) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSavePoison != stv.svPoison) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSaveMagic != stv.svMagic) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSaveDisease != stv.svDisease) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSaveFire != stv.svFire) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSaveCold != stv.svCold) {
                        NeedsRedraw = one;
                    }
                    if (DrawnEncumbrance != encumb) {
                        NeedsRedraw = one;
                    }
                    if (DrawnStrThunk != strThunk) {
                        NeedsRedraw = one;
                    }

                    DrawnLevel = g_pCharInfo->Level;
                    DrawnCurrentHp = curHP;
                    DrawnMaxHp = maxHP;
                    DrawnDefense = defense;
                    DrawnOffense = offense;
                    DrawnSta = stv.sta;
                    DrawnStr = stv.str;
                    DrawnAgi = stv.agi;
                    DrawnDex = stv.dex;
                    DrawnInt = stv.intel;
                    DrawnCha = stv.cha;
                    DrawnWis = stv.wis;
                    DrawnSavePoison = stv.svPoison;
                    DrawnSaveMagic = stv.svMagic;
                    DrawnSaveDisease = stv.svDisease;
                    DrawnSaveFire = stv.svFire;
                    DrawnSaveCold = stv.svCold;
                    DrawnEncumbrance = encumb;
                    DrawnStrThunk = strThunk;

                    InventoryWin.Changed = 0;
                    px = InventoryWin.X + 0xf0;
                    InventoryWin.Changed = 0;
                    py = InventoryWin.Y + 0x14;

                    ((EQ_Image*)(g_0x00795844))->draw((tagRECT*)(ScreenRects[CurrentScreen][31]), one);
                    RectDirty[CurrentScreen][0x1e + 1] = 0;
                    RectDirty[CurrentScreen][0xf8 + 128] = 0;

                    if (g_pCharInfo->Deity == DEITY_MNPC) {
                        strcpy(numBuf, g_pEverQuest->trimName(g_pCharInfo->Name));  // 0x005c63c0; 0x00537d39
                    } else {
                        sprintf(numBuf, g_0x005fc66c, g_pCharInfo->Name);  // 0x005c5f6c
                    }

                    g_pTextO->WriteTextHD(numBuf, px + 5, py + 5, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    sprintf(numBuf, "%d", g_pCharInfo->Level);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, px + 5, py + 0x12, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    g_pTextO->WriteTextHD(g_pEverQuest->GetClassDesc(g_pCharInfo->Class), // 0x0052d5f1 ; 0x0049bf8c
                        px + 0x16, py + 0x12, 7, g_FontArial14, one);   // 0x0063d3b0

                    g_pTextO->WriteTextHD(g_pEverQuest->GetDeityDesc(g_pCharInfo->Deity), // 0x0052ea51 ; 0x0049bf8c
                        px + 5, py + 0x1f, 7, g_FontArial14, one);   // 0x0063d3b0

                    stv.sum2 = g_pCharInfo->TotalSpellAffects(0x45, one, 0) // 0x004c6b6d
                         + g_pCharInfo->TotalSpellAffects(0, one, 0); // 0x004c6b6d
                    sum1 = g_pCharInfo->TotalSpellAffects(0x37, one, 0) // 0x004c6b6d
                         + g_pCharInfo->TotalSpellAffects(one, one, 0); // 0x004c6b6d
                    sum3 = g_pCharInfo->TotalSpellAffects(2, one, 0); // 0x004c6b6d

                    g_pTextO->WriteTextHD("HP", px + 0xf, py + 0x30, 7, // 0x0049bf8c; 0x00600c8c
                        g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d/%d", curHP, maxHP);  // 0x005c5f6c; 0x005fb34c
                    colour = 7;
                    if (stv.sum2 > 0) colour = 0xe;
                    else if (stv.sum2 < 0) colour = 0xd;
                    g_pTextO->WriteTextHD(numBuf, px + 0x28, py + 0x30, // 0x0049bf8c
                        colour, g_FontArial14, one);   // 0x0063d3b0

                    g_pTextO->WriteTextHD("AC", px + 0xf, py + 0x3d, 7, // 0x0049bf8c; 0x00600c88
                        g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d/1000", defense);  // 0x005c5f6c; 0x00600c80
                    colour = 7;
                    if (sum1 > 0) colour = 0xe;
                    else if (sum1 < 0) colour = 0xd;
                    g_pTextO->WriteTextHD(numBuf, px + 0x28, py + 0x3d, // 0x0049bf8c
                        colour, g_FontArial14, one);   // 0x0063d3b0

                    g_pTextO->WriteTextHD("ATK", px + 0xf, py + 0x4a, 7, // 0x0049bf8c; 0x00600c7c
                        g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d/1000", offense);  // 0x005c5f6c; 0x00600c80
                    colour = 7;
                    if (sum3 > 0) colour = 0xe;
                    else if (sum3 < 0) colour = 0xd;
                    g_pTextO->WriteTextHD(numBuf, px + 0x28, py + 0x4a, // 0x0049bf8c
                        colour, g_FontArial14, one);   // 0x0063d3b0

                    g_pTextO->WriteTextHD("NEXT LEVEL", px + 0x19, py + 0x5a, 7, // 0x0049bf8c; 0x00600c70
                        g_FontArial14, one);   // 0x0063d3b0
                    doLevelGuage((int)g_pCharInfo->Experience); // 0x00484c35

                    if (g_pCharInfo->AlternateAdvancementShareOfExpPercent != 0) {
                        g_pTextO->WriteTextHD("ALT LEVEL", px + 0x19, py + 0x6e, 7, // 0x0049bf8c; 0x00600c64
                            g_FontArial14, one);   // 0x0063d3b0
                        doAltLevelGuage(g_pCharInfo->AlternateAdvancementExperience); // 0x00484a3c

                        g_pTextO->WriteTextHD("ABILITY", px + 0x19, py + 0x82, 7, // 0x0049bf8c; 0x00600c5c
                            g_FontArial14, one);   // 0x0063d3b0
                        g_pTextO->WriteTextHD("POINTS", px + 0x19, py + 0x8e, 7, // 0x0049bf8c; 0x00600c54
                            g_FontArial14, one);   // 0x0063d3b0

                        if (g_pCharInfo->AlternateAdvancementUnspent < 0xa)
                            sprintf(numBuf, "  %d", g_pCharInfo->AlternateAdvancementUnspent);  // 0x005c5f6c; 0x00600c4c
                        else if (g_pCharInfo->AlternateAdvancementUnspent < 0x63)
                            sprintf(numBuf, " %d", g_pCharInfo->AlternateAdvancementUnspent);  // 0x005c5f6c; 0x00600c48
                        else
                            sprintf(numBuf, "%d", g_pCharInfo->AlternateAdvancementUnspent);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, px + 0x46, py + 0x88, 7, // 0x0049bf8c
                            g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("STR", px + 0x19, py + 0x9d, 7, // 0x0049bf8c; 0x00600c44
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.str);  // 0x005c5f6c; 0x005fb348
                        if (stv.str > g_pCharInfo->BaseSTR)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x9d, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.str < g_pCharInfo->BaseSTR)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x9d, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x9d, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("STA", px + 0x19, py + 0xac, 7, // 0x0049bf8c; 0x00600c40
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.sta);  // 0x005c5f6c; 0x005fb348
                        if (stv.sta > g_pCharInfo->BaseSTA)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xac, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.sta < g_pCharInfo->BaseSTA)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xac, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xac, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("AGI", px + 0x19, py + 0xbb, 7, // 0x0049bf8c; 0x00600c3c
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.agi);  // 0x005c5f6c; 0x005fb348
                        if (stv.agi > g_pCharInfo->BaseAGI)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xbb, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.agi < g_pCharInfo->BaseAGI)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xbb, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xbb, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("DEX", px + 0x19, py + 0xca, 7, // 0x0049bf8c; 0x00600c38
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.dex);  // 0x005c5f6c; 0x005fb348
                        if (stv.dex > g_pCharInfo->BaseDEX)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xca, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.dex < g_pCharInfo->BaseDEX)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xca, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xca, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("WIS", px + 0x19, py + 0xd9, 7, // 0x0049bf8c; 0x00600c34
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.wis);  // 0x005c5f6c; 0x005fb348
                        if (stv.wis > g_pCharInfo->BaseWIS)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xd9, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.wis < g_pCharInfo->BaseWIS)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xd9, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xd9, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("INT", px + 0x19, py + 0xe8, 7, // 0x0049bf8c; 0x00600c30
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.intel);  // 0x005c5f6c; 0x005fb348
                        if (stv.intel > g_pCharInfo->BaseINT)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xe8, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.intel < g_pCharInfo->BaseINT)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xe8, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xe8, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("CHA", px + 0x19, py + 0xf7, 7, // 0x0049bf8c; 0x00600c2c
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.cha);  // 0x005c5f6c; 0x005fb348
                        if (stv.cha > g_pCharInfo->BaseCHA)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xf7, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.cha < g_pCharInfo->BaseCHA)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xf7, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xf7, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("POISON", px + 0xf, py + 0x109, 7, // 0x0049bf8c; 0x00600c24
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svPoison);  // 0x005c5f6c; 0x005fb348
                        if (stv.svPoison > g_pCharInfo->basesave_poison()) // 0x004badff
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x109, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svPoison < g_pCharInfo->basesave_poison()) // 0x004badff
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x109, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x109, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("MAGIC", px + 0xf, py + 0x118, 7, // 0x0049bf8c; 0x00600c1c
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svMagic);  // 0x005c5f6c; 0x005fb348
                        if (stv.svMagic > g_pCharInfo->basesave_magic()) // 0x004ba6d7
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x118, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svMagic < g_pCharInfo->basesave_magic()) // 0x004ba6d7
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x118, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x118, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("DISEASE", px + 0xf, py + 0x127, 7, // 0x0049bf8c; 0x00600c14
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svDisease);  // 0x005c5f6c; 0x005fb348
                        if (stv.svDisease > g_pCharInfo->basesave_disease()) // 0x004bac17
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x127, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svDisease < g_pCharInfo->basesave_disease()) // 0x004bac17
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x127, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x127, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("FIRE", px + 0xf, py + 0x136, 7, // 0x0049bf8c; 0x00600c0c
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svFire);  // 0x005c5f6c; 0x005fb348
                        if (stv.svFire > g_pCharInfo->basesave_fire()) // 0x004ba884
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x136, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svFire < g_pCharInfo->basesave_fire()) // 0x004ba884
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x136, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x136, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("COLD", px + 0xf, py + 0x145, 7, // 0x0049bf8c; 0x00600c04
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svCold);  // 0x005c5f6c; 0x005fb348
                        if (stv.svCold > g_pCharInfo->basesave_cold()) // 0x004baa58
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x145, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svCold < g_pCharInfo->basesave_cold()) // 0x004baa58
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x145, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x145, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                    } else {
                        g_pTextO->WriteTextHD("STR", px + 0x19, py + 0x78, 7, // 0x0049bf8c; 0x00600c44
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.str);  // 0x005c5f6c; 0x005fb348
                        if (stv.str > g_pCharInfo->BaseSTR)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x78, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.str < g_pCharInfo->BaseSTR)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x78, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x78, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("STA", px + 0x19, py + 0x87, 7, // 0x0049bf8c; 0x00600c40
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.sta);  // 0x005c5f6c; 0x005fb348
                        if (stv.sta > g_pCharInfo->BaseSTA)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x87, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.sta < g_pCharInfo->BaseSTA)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x87, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x87, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("AGI", px + 0x19, py + 0x96, 7, // 0x0049bf8c; 0x00600c3c
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.agi);  // 0x005c5f6c; 0x005fb348
                        if (stv.agi > g_pCharInfo->BaseAGI)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x96, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.agi < g_pCharInfo->BaseAGI)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x96, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0x96, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("DEX", px + 0x19, py + 0xa5, 7, // 0x0049bf8c; 0x00600c38
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.dex);  // 0x005c5f6c; 0x005fb348
                        if (stv.dex > g_pCharInfo->BaseDEX)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xa5, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.dex < g_pCharInfo->BaseDEX)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xa5, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xa5, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("WIS", px + 0x19, py + 0xb4, 7, // 0x0049bf8c; 0x00600c34
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.wis);  // 0x005c5f6c; 0x005fb348
                        if (stv.wis > g_pCharInfo->BaseWIS)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xb4, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.wis < g_pCharInfo->BaseWIS)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xb4, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xb4, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("INT", px + 0x19, py + 0xc3, 7, // 0x0049bf8c; 0x00600c30
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.intel);  // 0x005c5f6c; 0x005fb348
                        if (stv.intel > g_pCharInfo->BaseINT)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xc3, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.intel < g_pCharInfo->BaseINT)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xc3, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xc3, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("CHA", px + 0x19, py + 0xd2, 7, // 0x0049bf8c; 0x00600c2c
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.cha);  // 0x005c5f6c; 0x005fb348
                        if (stv.cha > g_pCharInfo->BaseCHA)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xd2, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.cha < g_pCharInfo->BaseCHA)
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xd2, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x37, py + 0xd2, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("POISON", px + 0xf, py + 0xe6, 7, // 0x0049bf8c; 0x00600c24
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svPoison);  // 0x005c5f6c; 0x005fb348
                        if (stv.svPoison > g_pCharInfo->basesave_poison()) // 0x004badff
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0xe6, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svPoison < g_pCharInfo->basesave_poison()) // 0x004badff
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0xe6, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0xe6, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("MAGIC", px + 0xf, py + 0xf5, 7, // 0x0049bf8c; 0x00600c1c
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svMagic);  // 0x005c5f6c; 0x005fb348
                        if (stv.svMagic > g_pCharInfo->basesave_magic()) // 0x004ba6d7
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0xf5, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svMagic < g_pCharInfo->basesave_magic()) // 0x004ba6d7
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0xf5, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0xf5, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("DISEASE", px + 0xf, py + 0x104, 7, // 0x0049bf8c; 0x00600c14
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svDisease);  // 0x005c5f6c; 0x005fb348
                        if (stv.svDisease > g_pCharInfo->basesave_disease()) // 0x004bac17
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x104, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svDisease < g_pCharInfo->basesave_disease()) // 0x004bac17
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x104, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x104, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("FIRE", px + 0xf, py + 0x113, 7, // 0x0049bf8c; 0x00600c0c
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svFire);  // 0x005c5f6c; 0x005fb348
                        if (stv.svFire > g_pCharInfo->basesave_fire()) // 0x004ba884
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x113, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svFire < g_pCharInfo->basesave_fire()) // 0x004ba884
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x113, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x113, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD("COLD", px + 0xf, py + 0x122, 7, // 0x0049bf8c; 0x00600c04
                            g_FontArial14, one);   // 0x0063d3b0
                        sprintf(numBuf, "%d", stv.svCold);  // 0x005c5f6c; 0x005fb348
                        if (stv.svCold > g_pCharInfo->basesave_cold()) // 0x004baa58
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x122, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svCold < g_pCharInfo->basesave_cold()) // 0x004baa58
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x122, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, px + 0x41, py + 0x122, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                    }

                    sprintf(numBuf, "WEIGHT ALLOWANCE  %d/%d", encumb, strThunk);  // 0x005c5f6c; 0x00600bec
                    if (encumb > strThunk)
                        g_pTextO->WriteTextHD(numBuf, px - 0x96, py + 0x13b, // 0x0049bf8c
                            0xd, g_FontArial14, one);   // 0x0063d3b0
                    else
                        g_pTextO->WriteTextHD(numBuf, px - 0x96, py + 0x13b, // 0x0049bf8c
                            7, g_FontArial14, one);   // 0x0063d3b0
                }

                if (InspectActive == 0) {
                    rcp2 = &ScreenRects[4][22];
                    cnt = 8;
                    do {
                        drawRectangle(*rcp2); // 0x00485a97
                        rcp2++;
                    } while (--cnt);

                    iA = 0x16;
                    j = 0;
                    cnt = 8;
                    do {
                        if ((EQ_Equipment*)g_pCharInfo->Inventory[j + 22] != 0) {
                            if (((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->IconID >= 0x1f4
                                && ((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->IconID <= 0xbba) {
                                ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][iA]), one);
                            } else {
                                ((EQ_Image*)(g_0x00795f98))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][iA]), one);
                            }

                            if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[j + 22]))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][iA][2] - 0xf,
                                        ScreenRects[CurrentScreen][iA][3] - 0xb,
                                        ScreenRects[CurrentScreen][iA][2],
                                        ScreenRects[CurrentScreen][iA][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                    (((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->StackCount - 1)
                                        / ((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][iA][2] - 0xa,
                                    ScreenRects[CurrentScreen][iA][3] - 6,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                        iA++;
                        j++;
                    } while (--cnt);
                }

                if (MerchantOpen != 0 && LootOpen == 0 && SelectedItem != 0) {
                    iB = 0x16;
                    j = 0;
                    cnt = 8;
                    do {
                        if (*SelectedItem != 0
                            && *SelectedItem == (EQ_Equipment*)g_pCharInfo->Inventory[j + 22]) {
                            if (FrameFlip == 0) {
                                ItemBlink ^= one;
                            }

                            if (ItemBlink != 0) {
                                SetRect(&rcA, 0x167, 0x8a, 0x196, 0xb9);
                            } else {
                                SetRect(&rcA, 0x167, 0xb9, 0x196, 0xe8);
                            }

                            SetRect(&rcB,
                                    ScreenRects[CurrentScreen][iB][0] - 3,
                                    ScreenRects[CurrentScreen][iB][1] - 3,
                                    0x280, 0x1e0);
                            drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                        }
                        iB++;
                        j++;
                    } while (--cnt);
                }

                jb3 = 0;
                rcp3 = &ScreenRects[4][1];
                cnt = 0x15;
                do {
                    drawRectangle(*rcp3); // 0x00485a97

                    if (g_InvWinLabels == one) {
                        switch (jb3) {
                        case 1:
                            strcpy(numBuf, "HEAD");  // 0x005c63c0; 0x00600be4
                            break;
                        case 2:
                            strcpy(numBuf, "FACE");  // 0x005c63c0; 0x00600c9c
                            break;
                        case 0:
                        case 3:
                            strcpy(numBuf, "EAR");  // 0x005c63c0; 0x00600be0
                            break;
                        case 4:
                            strcpy(numBuf, "NECK");  // 0x005c63c0; 0x00600bd8
                            break;
                        case 5:
                            strcpy(numBuf, "SHLDR");  // 0x005c63c0; 0x00600bd0
                            break;
                        case 6:
                            strcpy(numBuf, "ARMS");  // 0x005c63c0; 0x00600bc8
                            break;
                        case 7:
                            strcpy(numBuf, "BACK");  // 0x005c63c0; 0x00600bc0
                            break;
                        case 8:
                        case 9:
                            strcpy(numBuf, "WRIST");  // 0x005c63c0; 0x00600bb8
                            break;
                        case 10:
                            strcpy(numBuf, "RANGE");  // 0x005c63c0; 0x00600bb0
                            break;
                        case 11:
                            strcpy(numBuf, "HANDS");  // 0x005c63c0; 0x00600ba8
                            break;
                        case 12:
                            strcpy(numBuf, "PRI");  // 0x005c63c0; 0x00600ba4
                            break;
                        case 13:
                            strcpy(numBuf, "SEC");  // 0x005c63c0; 0x00600ba0
                            break;
                        case 14:
                        case 15:
                            strcpy(numBuf, "FINGER");  // 0x005c63c0; 0x00600b98
                            break;
                        case 16:
                            strcpy(numBuf, "CHEST");  // 0x005c63c0; 0x00600b90
                            break;
                        case 17:
                            strcpy(numBuf, "LEGS");  // 0x005c63c0; 0x00600b88
                            break;
                        case 18:
                            strcpy(numBuf, "FEET");  // 0x005c63c0; 0x00600b80
                            break;
                        case 19:
                            strcpy(numBuf, "WAIST");  // 0x005c63c0; 0x00600b78
                            break;
                        case 20:
                            strcpy(numBuf, "AMMO");  // 0x005c63c0; 0x00600b70
                            break;
                        }

                        g_pTextO->WriteTextHD(numBuf, (*rcp3)[0] + 2, (*rcp3)[1] + 2, // 0x0049bf8c
                                                   0xa, g_FontArial10, one);   // 0x0063d3a8
                    }
                    jb3++;
                    rcp3++;
                } while (--cnt);

                if (InspectActive != 0) {
                    i2 = one;

                    cnt = 0x15;
                    do {
                        if (InspectItemIcons[i2] >= 0x1f4) {
                            ((EQ_Image*)(g_0x0079541c[InspectItemIcons[i2]]))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][i2]), one);
                        }
                        i2++;

                    } while (--cnt);
                    return;
                }

                g_pTextO->WriteTextHD("AUTO EQUIP", // 0x0049bf8c; 0x00600b64
                    ScreenRects[CurrentScreen][32][0] + 0xa,
                    ScreenRects[CurrentScreen][32][1] + 0x32,
                    7, g_FontArial14, one);   // 0x0063d3b0
                g_pTextO->WriteTextHD("AREA", // 0x0049bf8c; 0x00600b5c
                    ScreenRects[CurrentScreen][32][0] + 0x1b,
                    ScreenRects[CurrentScreen][32][1] + 0x41,
                    7, g_FontArial14, one);   // 0x0063d3b0

                i2 = one;
                cnt = 5;
                do {
                    if ((EQ_Equipment*)g_pCharInfo->Inventory[i2] != 0) {
                        ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[i2])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][i2]), one);
                    }
                    i2++;
                } while (--cnt);

                if ((EQ_Equipment*)g_pCharInfo->Inventory[7] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[7])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][7]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[9] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[9])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][9]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[10] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[10])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][10]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[12] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[12])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][12]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[15] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[15])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][15]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[16] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[16])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][16]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[6] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[6])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][6]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[8] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[8])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][8]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[17] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[17])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][17]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[18] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[18])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][18]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[19] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[19])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][19]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[20] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[20])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][20]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[13] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[13])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][13]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[14] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[14])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][14]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[11] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[11])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][11]), one);

                    if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[11]))) {   // 0x004f0bd4
                        SetRect(&rcA,
                                ScreenRects[CurrentScreen][11][2] - 0xf,
                                ScreenRects[CurrentScreen][11][3] - 0xb,
                                ScreenRects[CurrentScreen][11][2],
                                ScreenRects[CurrentScreen][11][3]);
                        ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                        sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                            (((EQ_Equipment*)g_pCharInfo->Inventory[11])->StackCount - 1)
                                / ((EQ_Equipment*)g_pCharInfo->Inventory[11])->MaxCharges + 1);
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][11][2] - 0xa,
                            ScreenRects[CurrentScreen][11][3] - 6,
                            0xa, g_FontArial10, one);   // 0x0063d3a8
                    }
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[21] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[21])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][21]), one);

                    if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[21]))) {   // 0x004f0bd4
                        SetRect(&rcA,
                                ScreenRects[CurrentScreen][21][2] - 0xf,
                                ScreenRects[CurrentScreen][21][3] - 0xb,
                                ScreenRects[CurrentScreen][21][2],
                                ScreenRects[CurrentScreen][21][3]);
                        ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                        sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                            (((EQ_Equipment*)g_pCharInfo->Inventory[21])->StackCount - 1)
                                / ((EQ_Equipment*)g_pCharInfo->Inventory[21])->MaxCharges + 1);
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][21][2] - 0xa,
                            ScreenRects[CurrentScreen][21][3] - 6,
                            0xa, g_FontArial10, one);   // 0x0063d3a8
                    }
                }

                g_pTextO->WriteTextHD("PLATINUM", // 0x0049bf8c; 0x00600b50
                    ScreenRects[CurrentScreen][35][0] + 0xa,
                    ScreenRects[CurrentScreen][35][1],
                    0xa, g_FontArial14, one);   // 0x0063d3b0
                sprintf(numBuf, "%d", g_pCharInfo->Platinum);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][35][0] + 0x14,
                    ScreenRects[CurrentScreen][35][1] + 0x14,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                g_pTextO->WriteTextHD("GOLD", // 0x0049bf8c; 0x00600b48
                    ScreenRects[CurrentScreen][36][0] + 0xa,
                    ScreenRects[CurrentScreen][36][1],
                    0xa, g_FontArial14, one);   // 0x0063d3b0
                sprintf(numBuf, "%d", g_pCharInfo->Gold);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][36][0] + 0x14,
                    ScreenRects[CurrentScreen][36][1] + 0x14,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                g_pTextO->WriteTextHD("SILVER", // 0x0049bf8c; 0x00600b40
                    ScreenRects[CurrentScreen][37][0] + 0xa,
                    ScreenRects[CurrentScreen][37][1],
                    0xa, g_FontArial14, one);   // 0x0063d3b0
                sprintf(numBuf, "%d", g_pCharInfo->Silver);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][37][0] + 0x14,
                    ScreenRects[CurrentScreen][37][1] + 0x14,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                g_pTextO->WriteTextHD("COPPER", // 0x0049bf8c; 0x00600b38
                    ScreenRects[CurrentScreen][38][0] + 0xa,
                    ScreenRects[CurrentScreen][38][1],
                    0xa, g_FontArial14, one);   // 0x0063d3b0
                sprintf(numBuf, "%d", g_pCharInfo->Copper);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][38][0] + 0x14,
                    ScreenRects[CurrentScreen][38][1] + 0x14,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                if (MerchantOpen != 0 && SelectedItem != 0) {
                    i = one;
                    j = 0;
                    cnt = 0x15;
                    do {
                        if (*SelectedItem != 0
                            && *SelectedItem == (EQ_Equipment*)g_pCharInfo->Inventory[j + 1]) {
                            if (FrameFlip == 0) {
                                ItemBlink ^= one;
                            }

                            if (ItemBlink != 0) {
                                SetRect(&rcA, 0x167, 0x8a, 0x196, 0xb9);
                            } else {
                                SetRect(&rcA, 0x167, 0xb9, 0x196, 0xe8);
                            }

                            SetRect(&rcB,
                                    ScreenRects[CurrentScreen][i][0] - 3,
                                    ScreenRects[CurrentScreen][i][1] - 3,
                                    0x280, 0x1e0);
                            drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                        }
                        j++;
                        i++;
                    } while (--cnt);
                }
        }

        TrackWin.Changed = 0;
        if (TrackWin.Visible != 0) {
            drawTracking();
        }
    } else {
        NeedsFullRedraw = one;
        if (g_pTextIO != 0) {
            g_pTextIO->NeedsRedraw = one;
        }

        strcpy(nameBuf, "main draw 4");  // 0x005c63c0; 0x00600b2c

        if (CurrentScreen <= 3 || CurrentScreen == 5) {
            if (NeedsFullRedraw != 0) {
                EQ_Overlay::draw(one); // 0x0046a0cc
            } else if (g_0x007989dc == 0) {
                UpdatePartyVitals((int)g_pDragItem->PreviousRect, (int)g_pDragItem->PreviousRect, one); // 0x0046a14b
            }

            if ((RectUnderCursor[CurrentScreen][0xc8 + 38] != 0
                 || RectDirty[CurrentScreen][0xc8 + 38] != 0)
                && g_pTextIO != 0) {
                RectDirty[CurrentScreen][0xc8 + 38] = 0;
                g_pTextIO->NeedsRedraw = one;
            }

            if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0xf8 + 4] != 0) {
                UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xf8 + 4]), (int)(// 0x0046a14b
                             ScreenRects[CurrentScreen][0xf8 + 4]), one);

                if (g_pCharInfo->Deity == DEITY_MNPC) {
                    strcpy(numBuf, this->truncateTextToWidth(  // 0x005c63c0; 0x00470e08
                        g_pEverQuest->trimName(g_pCharInfo->Name), 0x4b, 0)); // 0x00537d39
                } else {
                    strcpy(numBuf,  // 0x005c63c0
                        this->truncateTextToWidth(g_pSelf->Name, 0x4b, 0));   // 0x00470e08
                }

                if (g_pTarget != 0 && g_pTarget == g_pSelf) {
                    g_pTextO->WriteTextHD(numBuf, 0x21d, 0xd, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    strcpy(numBuf,  // 0x005c63c0
                        this->truncateTextToWidth(g_pCharInfo->LastName, 0x4b, 0));   // 0x00470e08
                    g_pTextO->WriteTextHD(numBuf, 0x21d, 0x19, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                } else if (strcmp(g_pCharInfo->Name, g_GroupLeader) == 0) {  // 0x005c6940
                    g_pTextO->WriteTextHD(numBuf, 0x21d, 0xd, 0xf, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    strcpy(numBuf,  // 0x005c63c0
                        this->truncateTextToWidth(g_pCharInfo->LastName, 0x4b, 0));   // 0x00470e08
                    g_pTextO->WriteTextHD(numBuf, 0x21d, 0x19, 0xf, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                } else {
                    g_pTextO->WriteTextHD(numBuf, 0x21d, 0xd, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    strcpy(numBuf,  // 0x005c63c0
                        this->truncateTextToWidth(g_pCharInfo->LastName, 0x4b, 0));   // 0x00470e08
                    g_pTextO->WriteTextHD(numBuf, 0x21d, 0x19, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                }
            }

            if (PressedAction != 0xe1) {
                if (NeedsFullRedraw != 0
                    || RectUnderCursor[CurrentScreen][0xc8 + 25] != 0
                    || ReleasedAction == 0xe1) {
                    if (g_0x00798734 != 0) {
                        ((EQ_Image*)(g_0x00795780))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 13]), one);
                    } else {
                        UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 13]), (int)(// 0x0046a14b
                                     ScreenRects[CurrentScreen][0xd4 + 13]), one);
                    }
                }
            }

            drawVials(); // 0x0048366d

            if (NeedsFullRedraw != 0
                || RectUnderCursor[CurrentScreen][0xc8 + 26] != 0
                || RectDirty[CurrentScreen][0xc8 + 26] != 0) {
                if (g_pTarget != 0) {
                    strcpy(numBuf,  // 0x005c63c0
                        g_pEverQuest->trimName(g_pTarget->Name)); // 0x00537d39
                    strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                    g_pTextO->WriteTextHD(numBuf, 0x215, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0xd4 + 14][1],
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                }
            }

            if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                switch (PressedAction) {
                case 0xdc:
                    ((EQ_Image*)(g_0x007957c0))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 8]), one);
                    break;
                case 0xdd:
                    ((EQ_Image*)(g_0x007957bc))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 9]), one);
                    break;
                case 0xde:
                    ((EQ_Image*)(g_0x007957c4))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 10]), one);
                    break;
                case 0xdf:
                    SetRect(&rcA, 0xc, 0x101, 0x50, 0x112);
                    ((EQ_Image*)(g_0x007957c8))->draw((tagRECT*)(&rcA), one);
                    break;
                case 0xe0:
                    ((EQ_Image*)(g_0x007957cc))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 12]), one);
                    break;
                case 0xd2:
                    ((EQ_Image*)(g_0x00795a10))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xc8 + 10]), one);
                    break;
                case 0xd3:
                    ((EQ_Image*)(g_0x00795a14))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xc8 + 11]), one);
                    break;
                case 0xe1:
                    ((EQ_Image*)(g_0x00795780))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 13]), one);
                    break;
                }
            }

            if (ReleasedAction >= 0) {
                switch (ReleasedAction) {
                case 0xd2:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xc8 + 10]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xc8 + 10]), one);
                    break;
                case 0xd3:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xc8 + 11]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xc8 + 11]), one);
                    break;
                case 0xdc:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 8]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 8]), one);
                    break;
                case 0xdd:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 9]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 9]), one);
                    break;
                case 0xde:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 10]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 10]), one);
                    break;
                case 0xdf:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 11]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 11]), one);
                    break;
                case 0xe0:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 12]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 12]), one);
                    break;
                }
            }

            MenuPanelRedraw = 0;
            if (Unknown98B84 != 0) {
                MenuPanelRedraw = one;
            }

            if (TrackSelectionOpen != 0) {
                MenuPanelRedraw = one;
                drawTracking();
            } else if (MenuPage != 0) {
                g_pTextIO->NeedsRedraw = one;
                strcpy(nameBuf, "main draw 5");  // 0x005c63c0; 0x00600b20

                if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0x39 + 52] != 0) {
                    MenuPanelRedraw = one;
                    g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                    SetRect(&g_0x00795584->field_4, 0, 0, 0x77, 0x1e0);
                    ((EQ_Image*)(g_0x00795584))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 30]), one);
                }

                switch (MenuPage) {
                case 1:
                    if (MenuPanelRedraw != 0) {
                        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x77, 0, 0xdd, 0x12);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 24]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0x13, 0xdd, 0x25);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 25]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0x26, 0xdd, 0x38);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 26]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0x39, 0xdd, 0x4b);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 27]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0x4c, 0xdd, 0x5e);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 28]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);

                        if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                            switch (PressedAction) {
                            case 0x67:
                                SetRect(&g_0x00795584->field_4, 0xdd, one, 0x143, 0x12);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 24]), one);
                                break;
                            case 0x68:
                                SetRect(&g_0x00795584->field_4, 0xdd, 0x13, 0x143, 0x25);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 25]), one);
                                break;
                            case 0x69:
                                SetRect(&g_0x00795584->field_4, 0xdd, 0x26, 0x143, 0x38);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 26]), one);
                                break;
                            case 0x6a:
                                SetRect(&g_0x00795584->field_4, 0xdd, 0x39, 0x143, 0x4b);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 27]), one);
                                break;
                            case 0x6b:
                                SetRect(&g_0x00795584->field_4, 0xdd, 0x4c, 0x143, 0x5e);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 28]), one);
                                break;
                            case 0x6e:
                                SetRect(&g_0x00795584->field_4, 0x77, 0x10d, 0xa7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);
                                break;
                            }
                        }
                    }
                    break;

                case 2:
                    if (MenuPanelRedraw != 0) {
                        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x78, 0x80, 0xdc, 0x91);

                        SetRect(&rcA, 9, 0xa, 0x6d, 0x1b);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 55]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0x5f, 0xdd, 0x6c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 56]), one);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 70]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x95, 0xec);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 57]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x95, 0xec);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 58]), one);

                        SetRect(&g_0x00795584->field_4, 0x78, 0xed, 0xdf, 0xf9);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 59]), one);

                        SetRect(&rcA, (short)((short)g_SoundRealism * 0x36 / 0x14) + 0x1c,   // 0x00798b04
                                ScreenRects[CurrentScreen][0x4f + 61][1] - 1,
                                0x280, 0x1e0);
                        ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x78, 0xed, 0xdf, 0xf9);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 62]), one);

                        SetRect(&rcA, (short)((short)g_MusicVolume * 0x36 / 0x14) + 0x1c,   // 0x00798afc
                                ScreenRects[CurrentScreen][0x4f + 64][1] - 1,
                                0x280, 0x1e0);
                        ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x78, 0xed, 0xdf, 0xf9);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 65]), one);

                        SetRect(&rcA, (short)((short)g_SoundVolume * 0x36 / 0x14) + 0x1c,   // 0x00798b00
                                ScreenRects[CurrentScreen][0x4f + 67][1] - 1,
                                0x280, 0x1e0);
                        ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);

                        g_pTextO->WriteTextHD("SOUND REALISM", // 0x0049bf8c; 0x00600b10
                            ScreenRects[CurrentScreen][0x4f + 59][0] + 3,
                            ScreenRects[CurrentScreen][0x4f + 59][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("MUSIC LEVEL", // 0x0049bf8c; 0x00600b04
                            ScreenRects[CurrentScreen][0x4f + 62][0] + 0xf,
                            ScreenRects[CurrentScreen][0x4f + 62][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("SOUND LEVEL", // 0x0049bf8c; 0x00600af8
                            ScreenRects[CurrentScreen][0x4f + 65][0] + 0xf,
                            ScreenRects[CurrentScreen][0x4f + 65][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("FAST ITEM", // 0x0049bf8c; 0x00600aec
                            ScreenRects[CurrentScreen][0x4f + 55][0] - 0xc,
                            ScreenRects[CurrentScreen][0x4f + 55][1] - 0x19,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("DESTROY", // 0x0049bf8c; 0x00600ae4
                            ScreenRects[CurrentScreen][0x4f + 55][0] - 9,
                            ScreenRects[CurrentScreen][0x4f + 55][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_FastItemDestroy != 0) {   // 0x00798b1c
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 55][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 55][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 55][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 55][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        g_pTextO->WriteTextHD("TRADE", // 0x0049bf8c; 0x00600ad4
                            ScreenRects[CurrentScreen][0x4f + 56][0] + 0x21,
                            ScreenRects[CurrentScreen][0x4f + 56][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_PlayerTrade == 0) {   // 0x00798ad8
                            g_pTextO->WriteTextHD("TRADE OFF", // 0x0049bf8c; 0x00600ac8
                                ScreenRects[CurrentScreen][0x4f + 56][0] + 0x15,
                                ScreenRects[CurrentScreen][0x4f + 56][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        } else if (g_PlayerTrade == one) {   // 0x00798ad8
                            g_pTextO->WriteTextHD("PARTY ONLY", // 0x0049bf8c; 0x00600abc
                                ScreenRects[CurrentScreen][0x4f + 56][0] + 0x12,
                                ScreenRects[CurrentScreen][0x4f + 56][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else if (g_PlayerTrade == 2) {   // 0x00798ad8
                            g_pTextO->WriteTextHD("EVERYONE", // 0x0049bf8c; 0x00600ab0
                                ScreenRects[CurrentScreen][0x4f + 56][0] + 0x17,
                                ScreenRects[CurrentScreen][0x4f + 56][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        }

                        g_pTextO->WriteTextHD("ANONYMOUS", // 0x0049bf8c; 0x00600aa4
                            ScreenRects[CurrentScreen][0x4f + 57][0] - 0x12,
                            ScreenRects[CurrentScreen][0x4f + 57][1] - 0x12,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_AnonymousState != 0) {   // 0x00798ad0
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 57][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 57][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 57][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 57][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        g_pTextO->WriteTextHD("AUTO-HELP", // 0x0049bf8c; 0x00600a98
                            ScreenRects[CurrentScreen][0x4f + 58][0] - 0xf,
                            ScreenRects[CurrentScreen][0x4f + 58][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_0x00798ad4 != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 58][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 58][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 58][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 58][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x95, 0xec);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 68]), one);

                        g_pTextO->WriteTextHD("GUILD INVITES", // 0x0049bf8c; 0x00600a88
                            ScreenRects[CurrentScreen][0x4f + 68][0] - 0x1b,
                            ScreenRects[CurrentScreen][0x4f + 68][1] - 0x12,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_GuildInvites != 0) {   // 0x00798adc
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 68][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 68][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 68][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 68][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x95, 0xec);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 69]), one);

                        g_pTextO->WriteTextHD("LOOT AUTOSPLIT", // 0x0049bf8c; 0x00600a78
                            ScreenRects[CurrentScreen][0x4f + 69][0] - 0x21,
                            ScreenRects[CurrentScreen][0x4f + 69][1] - 0x12,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_pCharInfo->IsAutoSplitEnabled != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 69][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 69][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 69][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 69][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        g_pTextO->WriteTextHD("DROPPING", // 0x0049bf8c; 0x00600a6c
                            ScreenRects[CurrentScreen][0x4f + 70][0] + 0x19,
                            ScreenRects[CurrentScreen][0x4f + 70][1] - 0x12,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_FastDrop == one) {
                            g_pTextO->WriteTextHD("FAST DROP", // 0x0049bf8c; 0x00600a60
                                ScreenRects[CurrentScreen][0x4f + 70][0] + 0x15,
                                ScreenRects[CurrentScreen][0x4f + 70][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        } else if (g_FastDrop == 0) {
                            g_pTextO->WriteTextHD("CONFIRM", // 0x0049bf8c; 0x00600a58
                                ScreenRects[CurrentScreen][0x4f + 70][0] + 0x1a,
                                ScreenRects[CurrentScreen][0x4f + 70][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("NEVER", // 0x0049bf8c; 0x00600a50
                                ScreenRects[CurrentScreen][0x4f + 70][0] + 0x20,
                                ScreenRects[CurrentScreen][0x4f + 70][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                            switch (PressedAction) {
                            case 0x8a:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 59][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 59][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0x8b:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 60][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 60][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0x8d:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 62][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 62][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0x8e:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 63][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 63][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0x90:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 65][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 65][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0x91:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 66][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 66][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0x6e:
                                SetRect(&g_0x00795584->field_4, 0x77, 0x10d, 0xa7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);
                                break;
                            }
                        }
                    }
                    break;
                case 3:
                    if (MenuPanelRedraw != 0) {
                        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x78, 0x93, 0xdc, 0xa5);

                        SetRect(&rcA, 9, 0xa, 0x6d, 0x1b);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x78, 0xed, 0xdf, 0xf9);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 71]), one);

                        SetRect(&rcA,
                                (short)((short)g_Gamma * 0x36 / 8) + 0x1c,   // 0x00798acc
                                ScreenRects[CurrentScreen][0x4f + 73][1] - 1,
                                0x280, 0x1e0);
                        ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0x5f, 0xdd, 0x6d);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 74]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 75]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);

                        SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);

                        g_pTextO->WriteTextHD("GAMMA", // 0x0049bf8c; 0x00600a48
                            ScreenRects[CurrentScreen][0x4f + 71][0] + 0x1e,
                            ScreenRects[CurrentScreen][0x4f + 71][1] - 0x19,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("CORRECTION", // 0x0049bf8c; 0x00600a3c
                            ScreenRects[CurrentScreen][0x4f + 71][0] + 0xf,
                            ScreenRects[CurrentScreen][0x4f + 71][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("SKY", // 0x0049bf8c; 0x00600a38
                            ScreenRects[CurrentScreen][0x4f + 74][0] + 0x23,
                            ScreenRects[CurrentScreen][0x4f + 74][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        switch (g_Sky) {   // 0x00798ae0
                        case 0:
                            g_pTextO->WriteTextHD("3D SKY OFF", // 0x0049bf8c; 0x00600a0c
                                ScreenRects[CurrentScreen][0x4f + 74][0] + 0x14,
                                ScreenRects[CurrentScreen][0x4f + 74][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                            break;
                        case 1:
                            g_pTextO->WriteTextHD("SINGLE LAYER", // 0x0049bf8c; 0x00600a18
                                ScreenRects[CurrentScreen][0x4f + 74][0] + 0xc,
                                ScreenRects[CurrentScreen][0x4f + 74][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                            break;
                        case 2:
                            g_pTextO->WriteTextHD("DOUBLE LAYER", // 0x0049bf8c; 0x00600a28
                                ScreenRects[CurrentScreen][0x4f + 74][0] + 0xa,
                                ScreenRects[CurrentScreen][0x4f + 74][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                            break;
                        }

                        g_pTextO->WriteTextHD("PARTICLE", // 0x0049bf8c; 0x00600a00
                            ScreenRects[CurrentScreen][0x4f + 75][0] - 0xa,
                            ScreenRects[CurrentScreen][0x4f + 75][1] - 0x19,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("DENSITY", // 0x0049bf8c; 0x006009f8
                            ScreenRects[CurrentScreen][0x4f + 75][0] - 6,
                            ScreenRects[CurrentScreen][0x4f + 75][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        switch (g_ParticleDensity) {   // 0x00798ae4
                        case 0:
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 75][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 75][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                            break;
                        case 1:
                            g_pTextO->WriteTextHD("LOW", // 0x0049bf8c; 0x006009e8
                                ScreenRects[CurrentScreen][0x4f + 75][0] + 4,
                                ScreenRects[CurrentScreen][0x4f + 75][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                            break;
                        case 2:
                            g_pTextO->WriteTextHD("MED", // 0x0049bf8c; 0x006009ec
                                ScreenRects[CurrentScreen][0x4f + 75][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 75][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                            break;
                        case 3:
                            g_pTextO->WriteTextHD("HIGH", // 0x0049bf8c; 0x006009f0
                                ScreenRects[CurrentScreen][0x4f + 75][0] + 2,
                                ScreenRects[CurrentScreen][0x4f + 75][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                            break;
                        }

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 78]), one);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 79]), one);

                        g_pTextO->WriteTextHD("PC NAMES", // 0x0049bf8c; 0x006009dc
                            ScreenRects[CurrentScreen][0x4f + 78][0] - 0xa,
                            ScreenRects[CurrentScreen][0x4f + 78][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_PCNames != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 78][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 78][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 78][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 78][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        g_pTextO->WriteTextHD("NPC NAMES", // 0x0049bf8c; 0x006009d0
                            ScreenRects[CurrentScreen][0x4f + 79][0] - 0xc,
                            ScreenRects[CurrentScreen][0x4f + 79][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_0x00798af8 != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 79][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 79][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 79][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 79][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        SetRect(&g_0x00795584->field_4, 0x77, 0x5f, 0xdd, 0x6c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 80]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 81]), one);

                        g_pTextO->WriteTextHD("VIDEO MODE", // 0x0049bf8c; 0x006009c4
                            ScreenRects[CurrentScreen][0x4f + 80][0] + 0xf,
                            ScreenRects[CurrentScreen][0x4f + 80][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_VideoMode == 0) {   // 0x007cf264
                            g_pTextO->WriteTextHD("640 x 480", // 0x0049bf8c; 0x006009b8
                                ScreenRects[CurrentScreen][0x4f + 80][0] + 0x1b,
                                ScreenRects[CurrentScreen][0x4f + 80][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else if (g_VideoMode == one) {   // 0x007cf264
                            g_pTextO->WriteTextHD("800 x 600", // 0x0049bf8c; 0x006009ac
                                ScreenRects[CurrentScreen][0x4f + 80][0] + 0x1b,
                                ScreenRects[CurrentScreen][0x4f + 80][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else if (g_VideoMode == 2) {   // 0x007cf264
                            g_pTextO->WriteTextHD("1024 x 768", // 0x0049bf8c; 0x006009a0
                                ScreenRects[CurrentScreen][0x4f + 80][0] + 0x1d,
                                ScreenRects[CurrentScreen][0x4f + 80][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else if (g_VideoMode == 3) {   // 0x007cf264
                            g_pTextO->WriteTextHD("1280 x 1024", // 0x0049bf8c; 0x00600994
                                ScreenRects[CurrentScreen][0x4f + 80][0] + 0x1d,
                                ScreenRects[CurrentScreen][0x4f + 80][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else if (g_VideoMode == 4) {   // 0x007cf264
                            g_pTextO->WriteTextHD("1600 x 1200", // 0x0049bf8c; 0x00600988
                                ScreenRects[CurrentScreen][0x4f + 80][0] + 0x1d,
                                ScreenRects[CurrentScreen][0x4f + 80][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        }

                        g_pTextO->WriteTextHD("SCREENS SAME", // 0x0049bf8c; 0x00600978
                            ScreenRects[CurrentScreen][0x4f + 81][0] - 0x1a,
                            ScreenRects[CurrentScreen][0x4f + 81][1] - 0x19,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("RESOLUTION", // 0x0049bf8c; 0x0060096c
                            ScreenRects[CurrentScreen][0x4f + 81][0] - 0x14,
                            ScreenRects[CurrentScreen][0x4f + 81][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_0x00798af0 != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 81][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 81][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 81][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 81][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 82]), one);

                        g_pTextO->WriteTextHD("LEVEL OF", // 0x0049bf8c; 0x00600960
                            ScreenRects[CurrentScreen][0x4f + 82][0] - 0xc,
                            ScreenRects[CurrentScreen][0x4f + 82][1] - 0x19,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("DETAIL", // 0x0049bf8c; 0x00600958
                            ScreenRects[CurrentScreen][0x4f + 82][0] - 6,
                            ScreenRects[CurrentScreen][0x4f + 82][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_LevelOfDetail != 0) {   // 0x00798ae8
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 82][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 82][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 82][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 82][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                            switch (PressedAction) {
                            case 0x6f:
                                SetRect(&g_0x00795584->field_4,
                                        0x77, 0x10d, 0xa7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                                break;
                            case 0x70:
                                SetRect(&g_0x00795584->field_4,
                                        0xa7, 0x10d, 0xd7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                                break;
                            case 0x96:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 71][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 71][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0x97:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 72][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 72][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(&rcA), one);
                                break;
                            }
                        }
                    }
                    break;

                case 4:
                    if (MenuPanelRedraw != 0) {
                        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x78, 0xa6, 0xdc, 0xb8);

                        SetRect(&rcA, 9, 0xa, 0x6d, 0x1b);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x78, 0xed, 0xdf, 0xf9);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 86]), one);

                        SetRect(&rcA,
                                (short)((short)(g_MouseSensitivity - 1) * 0x36 / 7) + 0x1c,   // 0x00798b0c
                                ScreenRects[CurrentScreen][0x4f + 86][1] - 1,
                                0x280, 0x1e0);
                        ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 88]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 89]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 90]), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);

                        g_pTextO->WriteTextHD("MOUSE", // 0x0049bf8c; 0x00600950
                            ScreenRects[CurrentScreen][0x4f + 86][0] + 0x1e,
                            ScreenRects[CurrentScreen][0x4f + 86][1] - 0x19,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("SENSITIVITY", // 0x0049bf8c; 0x00600944
                            ScreenRects[CurrentScreen][0x4f + 86][0] + 0xf,
                            ScreenRects[CurrentScreen][0x4f + 86][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        g_pTextO->WriteTextHD("INVERT Y AXIS", // 0x0049bf8c; 0x00600934
                            ScreenRects[CurrentScreen][0x4f + 88][0] - 0x14,
                            ScreenRects[CurrentScreen][0x4f + 88][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_InvertYAxis != 0) {   // 0x00798b10
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 88][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 88][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 88][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 88][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        g_pTextO->WriteTextHD("LOOK SPRING", // 0x0049bf8c; 0x00600928
                            ScreenRects[CurrentScreen][0x4f + 89][0] - 0x19,
                            ScreenRects[CurrentScreen][0x4f + 89][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_LookSpring != 0) {   // 0x00798b14
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 89][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 89][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 89][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 89][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        g_pTextO->WriteTextHD("MOUSE LOOK", // 0x0049bf8c; 0x0060091c
                            ScreenRects[CurrentScreen][0x4f + 90][0] - 0x16,
                            ScreenRects[CurrentScreen][0x4f + 90][1] - 0xf,
                            0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_MouseLook != 0) {   // 0x00798b18
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 90][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 90][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 90][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 90][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                            switch (PressedAction) {
                            case 0x6e:
                                SetRect(&g_0x00795584->field_4,
                                        0x77, 0x10d, 0xa7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);
                                break;
                            case 0xa5:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 86][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 86][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0xa6:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 87][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 87][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(&rcA), one);
                                break;
                            }
                        }
                    }
                    break;

                case 5:
                    if (MenuPanelRedraw != 0) {
                        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x78, 0xb9, 0xdc, 0xcb);

                        SetRect(&rcA, 9, 0xa, 0x6d, 0x1b);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0x5f, 0xdd, 0x6d);

                        lim = 9;
                        if (MenuSubPage == 0xb)
                            lim = one;
                        lim = lim + 0x7d;
                        for (n = 0x7d; n < lim; n++) {
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][n]), one);
                            ScreenRects[CurrentScreen][n][1] += 0xe;
                            ScreenRects[CurrentScreen][n][3] += 0xe;
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][n]), one);
                            ScreenRects[CurrentScreen][n][1] -= 0xe;
                            ScreenRects[CurrentScreen][n][3] -= 0xe;
                        }

                        switch (MenuSubPage) {
                        case 0:
                            g_pTextO->WriteTextHD("AUTORUN/WALK", // 0x0049bf8c; 0x0060090c
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("JUMP", // 0x0049bf8c; 0x00600904
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("MOVE FORWARD", // 0x0049bf8c; 0x006008f4
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("MOVE BACK", // 0x0049bf8c; 0x006008e8
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("MOVE RIGHT", // 0x0049bf8c; 0x006008dc
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("MOVE LEFT", // 0x0049bf8c; 0x006008d0
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("MOUSE LOOK", // 0x0049bf8c; 0x0060091c
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("AUTOATTACK", // 0x0049bf8c; 0x006008c4
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CONSIDER", // 0x0049bf8c; 0x006008b8
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 1:
                            g_pTextO->WriteTextHD("DUCK", // 0x0049bf8c; 0x006008b0
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HAIL", // 0x0049bf8c; 0x006008a8
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("INVENTORY", // 0x0049bf8c; 0x0060089c
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TELL", // 0x0049bf8c; 0x00600894
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USE CNTRSCRN", // 0x0049bf8c; 0x00600884
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("PITCH UP", // 0x0049bf8c; 0x00600878
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("PITCH DOWN", // 0x0049bf8c; 0x0060086c
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CENTERVIEW", // 0x0049bf8c; 0x00600860
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("ZOOM IN", // 0x0049bf8c; 0x00600858
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 2:
                            g_pTextO->WriteTextHD("ZOOM OUT", // 0x0049bf8c; 0x0060084c
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TOGGLE CAMERA", // 0x0049bf8c; 0x0060083c
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("FULLSCREEN", // 0x0049bf8c; 0x00600830
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TARGET ME", // 0x0049bf8c; 0x00600824
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TARGET PARTY 1", // 0x0049bf8c; 0x00600814
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TARGET PARTY 2", // 0x0049bf8c; 0x00600804
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TARGET PARTY 3", // 0x0049bf8c; 0x006007f4
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TARGET PARTY 4", // 0x0049bf8c; 0x006007e4
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TARGET PARTY 5", // 0x0049bf8c; 0x006007d4
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 3:
                            g_pTextO->WriteTextHD("NEAREST PC", // 0x0049bf8c; 0x006007c8
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("NEAREST NPC", // 0x0049bf8c; 0x006007bc
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TOGGLE NETSTAT", // 0x0049bf8c; 0x006007ac
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 1", // 0x0049bf8c; 0x0060079c
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 2", // 0x0049bf8c; 0x0060078c
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 3", // 0x0049bf8c; 0x0060077c
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 4", // 0x0049bf8c; 0x0060076c
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 5", // 0x0049bf8c; 0x0060075c
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 6", // 0x0049bf8c; 0x0060074c
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 4:
                            g_pTextO->WriteTextHD("USER DEFINED 7", // 0x0049bf8c; 0x0060073c
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 8", // 0x0049bf8c; 0x0060072c
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 9", // 0x0049bf8c; 0x0060071c
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER DEFINED 10", // 0x0049bf8c; 0x0060070c
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 1", // 0x0049bf8c; 0x00600700
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 2", // 0x0049bf8c; 0x006006f4
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 3", // 0x0049bf8c; 0x006006e8
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 4", // 0x0049bf8c; 0x006006dc
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 5", // 0x0049bf8c; 0x006006d0
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 5:
                            g_pTextO->WriteTextHD("USER PAGE 6", // 0x0049bf8c; 0x006006c4
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 7", // 0x0049bf8c; 0x006006b8
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 8", // 0x0049bf8c; 0x006006ac
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 9", // 0x0049bf8c; 0x006006a0
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("USER PAGE 10", // 0x0049bf8c; 0x00600690
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CAST GEM 1", // 0x0049bf8c; 0x00600684
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CAST GEM 2", // 0x0049bf8c; 0x00600678
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CAST GEM 3", // 0x0049bf8c; 0x0060066c
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CAST GEM 4", // 0x0049bf8c; 0x00600660
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 6:
                            g_pTextO->WriteTextHD("CAST GEM 5", // 0x0049bf8c; 0x00600654
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CAST GEM 6", // 0x0049bf8c; 0x00600648
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CAST GEM 7", // 0x0049bf8c; 0x0060063c
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CAST GEM 8", // 0x0049bf8c; 0x00600630
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("REPLY", // 0x0049bf8c; 0x00600628
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CYCLE REPLY", // 0x0049bf8c; 0x0060061c
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CYCLE REPLY BK", // 0x0049bf8c; 0x0060060c
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("BACKDROP POLY", // 0x0049bf8c; 0x006005fc
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("TOGGLE TARGET", // 0x0049bf8c; 0x006005ec
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 7:
                            g_pTextO->WriteTextHD("SPELLBOOK", // 0x0049bf8c; 0x006005e0
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("ABILITIES", // 0x0049bf8c; 0x006005d4
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("COMBAT", // 0x0049bf8c; 0x006005cc
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("SOCIALS", // 0x0049bf8c; 0x006005c4
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("MAIN", // 0x0049bf8c; 0x006005bc
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("WHO", // 0x0049bf8c; 0x006005b8
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("INVITE/FOLLOW", // 0x0049bf8c; 0x006005a8
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("DISBAND", // 0x0049bf8c; 0x006005a0
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CAMP", // 0x0049bf8c; 0x00600598
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 8:
                            g_pTextO->WriteTextHD("SIT/STAND", // 0x0049bf8c; 0x0060058c
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("RUN/WALK", // 0x0049bf8c; 0x00600580
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CLIP IN", // 0x0049bf8c; 0x00600578
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CLIP OUT", // 0x0049bf8c; 0x0060056c
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("VOICE ON", // 0x0049bf8c; 0x00600560
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("SCREENCAP", // 0x0049bf8c; 0x00600554
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HISTORY UP", // 0x0049bf8c; 0x00600548
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HISTORY DOWN", // 0x0049bf8c; 0x00600538
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CHAT LEFT", // 0x0049bf8c; 0x0060052c
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 9:
                            g_pTextO->WriteTextHD("CHAT RIGHT", // 0x0049bf8c; 0x00600520
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CHAT BEGIN", // 0x0049bf8c; 0x00600514
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CHAT END", // 0x0049bf8c; 0x00600508
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("PAGE UP", // 0x0049bf8c; 0x00600500
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("PAGE DOWN", // 0x0049bf8c; 0x006004f4
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CMD MODE SAY", // 0x0049bf8c; 0x006004e4
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("CMD MODE EMOTE", // 0x0049bf8c; 0x006004d4
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("LOCK WINDOWS", // 0x0049bf8c; 0x006004c4
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HIDE PLAYER WIN", // 0x0049bf8c; 0x006004b4
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 0xa:
                            g_pTextO->WriteTextHD("HIDE PARTY WIN", // 0x0049bf8c; 0x006004a4
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HIDE TARGET WIN", // 0x0049bf8c; 0x00600494
                                ScreenRects[CurrentScreen][0x4f + 47][0],
                                ScreenRects[CurrentScreen][0x4f + 47][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HIDE SPELLS WIN", // 0x0049bf8c; 0x00600484
                                ScreenRects[CurrentScreen][0x4f + 48][0],
                                ScreenRects[CurrentScreen][0x4f + 48][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HIDE BUFF WIN", // 0x0049bf8c; 0x00600474
                                ScreenRects[CurrentScreen][0x4f + 49][0],
                                ScreenRects[CurrentScreen][0x4f + 49][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HIDE HOTBOX WIN", // 0x0049bf8c; 0x00600464
                                ScreenRects[CurrentScreen][0x4f + 50][0],
                                ScreenRects[CurrentScreen][0x4f + 50][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HIDE CHAT WIN", // 0x0049bf8c; 0x00600454
                                ScreenRects[CurrentScreen][0x4f + 51][0],
                                ScreenRects[CurrentScreen][0x4f + 51][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("HIDE MAIN WIN", // 0x0049bf8c; 0x00600444
                                ScreenRects[CurrentScreen][0x4f + 52][0],
                                ScreenRects[CurrentScreen][0x4f + 52][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("ALT. ADVANCE", // 0x0049bf8c; 0x00600434
                                ScreenRects[CurrentScreen][0x4f + 53][0],
                                ScreenRects[CurrentScreen][0x4f + 53][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            g_pTextO->WriteTextHD("BAZAAR SELL WIN", // 0x0049bf8c; 0x00600424
                                ScreenRects[CurrentScreen][0x4f + 54][0],
                                ScreenRects[CurrentScreen][0x4f + 54][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                            SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                            break;
                        case 0xb:
                            g_pTextO->WriteTextHD("REPLY TARGET", // 0x0049bf8c; 0x00600414
                                ScreenRects[CurrentScreen][0x4f + 46][0],
                                ScreenRects[CurrentScreen][0x4f + 46][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                            SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);
                            break;
                        }

                        if (KeymapEditIndex != 0) {
                            if (KeymapEditAlternate == 0) {
                                g_pTextO->WriteTextHD(">", // 0x0049bf8c; 0x005fbb8c
                                    ScreenRects[CurrentScreen][0x4f - MenuSubPage * 9 + KeymapEditIndex + 45][0] + 1,
                                    ScreenRects[CurrentScreen][0x4f - MenuSubPage * 9 + KeymapEditIndex + 45][1] - 1,
                                    0xa, g_FontArial15, one);   // 0x0063d3b4
                            } else {
                                g_pTextO->WriteTextHD(">", // 0x0049bf8c; 0x005fbb8c
                                    ScreenRects[CurrentScreen][0x4f - MenuSubPage * 9 + KeymapEditIndex + 45][0] + 1,
                                    ScreenRects[CurrentScreen][0x4f - MenuSubPage * 9 + KeymapEditIndex + 45][1] + 0xd,
                                    0xa, g_FontArial15, one);   // 0x0063d3b4
                            }
                        }

                        for (n = 0x7d; n < lim; n++) {
                            renderKeyBindingText(n, n + MenuSubPage * 9 - 0x7c, 0);   // 0x0046a5df
                            renderKeyBindingText(n, n + MenuSubPage * 9 - 0x7c, one);   // 0x0046a5df
                        }

                        if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                            switch (PressedAction) {
                            case 0x6e:
                                SetRect(&g_0x00795584->field_4,
                                        0x77, 0x10d, 0xa7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);
                                break;
                            case 0x6f:
                                SetRect(&g_0x00795584->field_4,
                                        0x77, 0x10d, 0xa7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                                break;
                            case 0x70:
                                SetRect(&g_0x00795584->field_4,
                                        0xa7, 0x10d, 0xd7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                                break;
                            }
                        }
                    }
                    break;

                case 6:
                    if (MenuPanelRedraw != 0) {
                        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x78, 0xcc, 0xdd, 0xde);

                        SetRect(&rcA, 9, 0xa, 0x6d, 0x1b);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);

                        j = 0x72;
                        cnt = 0xa;
                        do {
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][j]), one);
                            j++;
                        } while (--cnt);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);

                        SetRect(&g_0x00795584->field_4, 0xa7, 0xfa, 0xd7, 0x10c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);

                        g_pTextO->WriteTextHD("GUILD CHAT", // 0x0049bf8c; 0x00600408
                            ScreenRects[CurrentScreen][0x4f + 35][0] - 0x12,
                            ScreenRects[CurrentScreen][0x4f + 35][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("SOCIALS", // 0x0049bf8c; 0x006005c4
                            ScreenRects[CurrentScreen][0x4f + 36][0] - 8,
                            ScreenRects[CurrentScreen][0x4f + 36][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("GROUP CHAT", // 0x0049bf8c; 0x006003fc
                            ScreenRects[CurrentScreen][0x4f + 37][0] - 0x12,
                            ScreenRects[CurrentScreen][0x4f + 37][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("SHOUTS", // 0x0049bf8c; 0x006003f4
                            ScreenRects[CurrentScreen][0x4f + 38][0] - 7,
                            ScreenRects[CurrentScreen][0x4f + 38][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("AUCTIONS", // 0x0049bf8c; 0x006003e8
                            ScreenRects[CurrentScreen][0x4f + 39][0] - 0xf,
                            ScreenRects[CurrentScreen][0x4f + 39][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("OUT OF CHARCTR", // 0x0049bf8c; 0x006003d8
                            ScreenRects[CurrentScreen][0x4f + 40][0] - 0x25,
                            ScreenRects[CurrentScreen][0x4f + 40][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("MY MISSES", // 0x0049bf8c; 0x006003cc
                            ScreenRects[CurrentScreen][0x4f + 41][0] - 0xf,
                            ScreenRects[CurrentScreen][0x4f + 41][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("OTHERS MISSES", // 0x0049bf8c; 0x006003bc
                            ScreenRects[CurrentScreen][0x4f + 42][0] - 0x1d,
                            ScreenRects[CurrentScreen][0x4f + 42][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("OTHERS HITS", // 0x0049bf8c; 0x006003b0
                            ScreenRects[CurrentScreen][0x4f + 43][0] - 0x15,
                            ScreenRects[CurrentScreen][0x4f + 43][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                        g_pTextO->WriteTextHD("ATKR MISSING ME", // 0x0049bf8c; 0x006003a0
                            ScreenRects[CurrentScreen][0x4f + 44][0] - 0x22,
                            ScreenRects[CurrentScreen][0x4f + 44][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4

                        if (g_filter_guild_chat != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 35][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 35][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 35][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 35][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_socials != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 36][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 36][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 36][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 36][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_group_chat != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 37][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 37][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 37][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 37][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_shouts != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 38][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 38][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 38][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 38][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_auctions != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 39][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 39][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 39][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 39][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_oocs != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 40][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 40][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 40][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 40][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_my_misses != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 41][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 41][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 41][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 41][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_other_miss != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 42][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 42][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 42][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 42][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_other_hit != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 43][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 43][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 43][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 43][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (g_filter_atk_miss_me != 0) {
                            g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                                ScreenRects[CurrentScreen][0x4f + 44][0] + 8,
                                ScreenRects[CurrentScreen][0x4f + 44][1] - 1,
                                7, g_FontArial15, one);   // 0x0063d3b4
                        } else {
                            g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                                ScreenRects[CurrentScreen][0x4f + 44][0] + 5,
                                ScreenRects[CurrentScreen][0x4f + 44][1] - 1,
                                0xd, g_FontArial15, one);   // 0x0063d3b4
                        }

                        if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                            switch (PressedAction) {
                            case 0x6f:
                                SetRect(&g_0x00795584->field_4,
                                        0x77, 0x10d, 0xa7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 32]), one);
                                break;
                            case 0x70:
                                SetRect(&g_0x00795584->field_4,
                                        0xa7, 0x10d, 0xd7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 33]), one);
                                break;
                            }
                        }
                    }
                    break;

                case 7:
                        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, 0x78, 0x93, 0xdc, 0xa5);

                        SetRect(&rcA, 9, 0xa, 0x6d, 0x1b);
                        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(&rcA), one);

                        g_pTextO->WriteTextHD("CLIP PLANE", // 0x0049bf8c; 0x00600394
                            ScreenRects[CurrentScreen][0x4f + 84][0] + 0xf,
                            ScreenRects[CurrentScreen][0x4f + 84][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4

                        SetRect(&g_0x00795584->field_4, 0x78, 0xed, 0xdf, 0xf9);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 84]), one);

                        SetRect(&rcA, (short)((short)g_ClipPlane * 0x36 / 0x14) + 0x1c,   // 0x00798b28
                                ScreenRects[CurrentScreen][0x4f + 84][1] - 1,
                                0x280, 0x1e0);
                        ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(&rcA), one);

                        SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);

                        if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                            switch (PressedAction) {
                            case 0x6e:
                                SetRect(&g_0x00795584->field_4,
                                        0x77, 0x10d, 0xa7, 0x11f);
                                ((EQ_Image*)(g_0x00795584))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);
                                break;
                            case 0xa3:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 84][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 84][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(&rcA), one);
                                break;
                            case 0xa4:
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + 85][0] + 1,
                                        ScreenRects[CurrentScreen][0x4f + 85][1],
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(&rcA), one);
                                break;
                            }
                        }
                    break;

                case 8:
                    g_0x00795584->field_0 = g_pMain10->OverlayHandle;
                    SetRect(&g_0x00795584->field_4, 0x78, 0xcc, 0xdd, 0xde);

                    SetRect(&rcA, 9, 0xa, 0x6d, 0x1b);
                    ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(&rcA), one);

                    SetRect(&g_0x00795584->field_4, 0x77, 0xdf, 0x96, 0xed);

                    j = 0x72;
                    cnt = 6;
                    do {
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][j]), one);
                        j++;
                    } while (--cnt);

                    g_pTextO->WriteTextHD("PC SPELLS", // 0x0049bf8c; 0x00600388
                        ScreenRects[CurrentScreen][0x4f + 35][0] - 0x12,
                        ScreenRects[CurrentScreen][0x4f + 35][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                    g_pTextO->WriteTextHD("NPC SPELLS", // 0x0049bf8c; 0x0060037c
                        ScreenRects[CurrentScreen][0x4f + 36][0] - 0x14,
                        ScreenRects[CurrentScreen][0x4f + 36][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                    g_pTextO->WriteTextHD("BARD SONGS", // 0x0049bf8c; 0x00600370
                        ScreenRects[CurrentScreen][0x4f + 37][0] - 0x14,
                        ScreenRects[CurrentScreen][0x4f + 37][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                    g_pTextO->WriteTextHD("DAMAGE SHIELDS", // 0x0049bf8c; 0x00600360
                        ScreenRects[CurrentScreen][0x4f + 38][0] - 0x23,
                        ScreenRects[CurrentScreen][0x4f + 38][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                    g_pTextO->WriteTextHD("CRITICAL SPELLS", // 0x0049bf8c; 0x00600350
                        ScreenRects[CurrentScreen][0x4f + 39][0] - 0x23,
                        ScreenRects[CurrentScreen][0x4f + 39][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4
                    g_pTextO->WriteTextHD("CRITICAL MELEE", // 0x0049bf8c; 0x00600340
                        ScreenRects[CurrentScreen][0x4f + 40][0] - 0x23,
                        ScreenRects[CurrentScreen][0x4f + 40][1] - 0xf, 0xa, g_FontArial15, one);   // 0x0063d3b4

                    switch (g_filter_pcspells) {
                    case 0:
                        g_pTextO->WriteTextHD("ALL", // 0x0049bf8c; 0x00600338
                            ScreenRects[CurrentScreen][0x4f + 35][0] + 5,
                            ScreenRects[CurrentScreen][0x4f + 35][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 1:
                        g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                            ScreenRects[CurrentScreen][0x4f + 35][0] + 5,
                            ScreenRects[CurrentScreen][0x4f + 35][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 2:
                        g_pTextO->WriteTextHD("GRP", // 0x0049bf8c; 0x0060033c
                            ScreenRects[CurrentScreen][0x4f + 35][0] + 4,
                            ScreenRects[CurrentScreen][0x4f + 35][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    }

                    if (g_filter_npcspells != 0) {
                        g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                            ScreenRects[CurrentScreen][0x4f + 36][0] + 5,
                            ScreenRects[CurrentScreen][0x4f + 36][1] - 1,
                            0xd, g_FontArial15, one);   // 0x0063d3b4
                    } else {
                        g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                            ScreenRects[CurrentScreen][0x4f + 36][0] + 8,
                            ScreenRects[CurrentScreen][0x4f + 36][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                    }

                    switch (g_filter_bardsongs) {
                    case 0:
                        g_pTextO->WriteTextHD("ALL", // 0x0049bf8c; 0x00600338
                            ScreenRects[CurrentScreen][0x4f + 37][0] + 5,
                            ScreenRects[CurrentScreen][0x4f + 37][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 1:
                        g_pTextO->WriteTextHD("ME", // 0x0049bf8c; 0x00600334
                            ScreenRects[CurrentScreen][0x4f + 37][0] + 6,
                            ScreenRects[CurrentScreen][0x4f + 37][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 2:
                        g_pTextO->WriteTextHD("GRP", // 0x0049bf8c; 0x0060033c
                            ScreenRects[CurrentScreen][0x4f + 37][0] + 4,
                            ScreenRects[CurrentScreen][0x4f + 37][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 3:
                        g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                            ScreenRects[CurrentScreen][0x4f + 37][0] + 5,
                            ScreenRects[CurrentScreen][0x4f + 37][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    }

                    if (g_filter_dmgshields != 0) {
                        g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                            ScreenRects[CurrentScreen][0x4f + 38][0] + 5,
                            ScreenRects[CurrentScreen][0x4f + 38][1] - 1,
                            0xd, g_FontArial15, one);   // 0x0063d3b4
                    } else {
                        g_pTextO->WriteTextHD("ON", // 0x0049bf8c; 0x00600ae0
                            ScreenRects[CurrentScreen][0x4f + 38][0] + 8,
                            ScreenRects[CurrentScreen][0x4f + 38][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                    }

                    switch (g_filter_criticalspells) {
                    case 0:
                        g_pTextO->WriteTextHD("ALL", // 0x0049bf8c; 0x00600338
                            ScreenRects[CurrentScreen][0x4f + 39][0] + 5,
                            ScreenRects[CurrentScreen][0x4f + 39][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 1:
                        g_pTextO->WriteTextHD("ME", // 0x0049bf8c; 0x00600334
                            ScreenRects[CurrentScreen][0x4f + 39][0] + 6,
                            ScreenRects[CurrentScreen][0x4f + 39][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 2:
                        g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                            ScreenRects[CurrentScreen][0x4f + 39][0] + 4,
                            ScreenRects[CurrentScreen][0x4f + 39][1] - 1,
                            0xd, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    }

                    switch (g_filter_criticalmelee) {
                    case 0:
                        g_pTextO->WriteTextHD("ALL", // 0x0049bf8c; 0x00600338
                            ScreenRects[CurrentScreen][0x4f + 40][0] + 5,
                            ScreenRects[CurrentScreen][0x4f + 40][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 1:
                        g_pTextO->WriteTextHD("ME", // 0x0049bf8c; 0x00600334
                            ScreenRects[CurrentScreen][0x4f + 40][0] + 6,
                            ScreenRects[CurrentScreen][0x4f + 40][1] - 1,
                            7, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    case 2:
                        g_pTextO->WriteTextHD("OFF", // 0x0049bf8c; 0x00600adc
                            ScreenRects[CurrentScreen][0x4f + 40][0] + 4,
                            ScreenRects[CurrentScreen][0x4f + 40][1] - 1,
                            0xd, g_FontArial15, one);   // 0x0063d3b4
                        break;
                    }

                    SetRect(&g_0x00795584->field_4, 0x77, 0xfa, 0xa7, 0x10c);
                    ((EQ_Image*)(g_0x00795584))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);

                    if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                        if (PressedAction == 0x6e) {
                            SetRect(&g_0x00795584->field_4,
                                    0x77, 0x10d, 0xa7, 0x11f);
                            ((EQ_Image*)(g_0x00795584))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0x4f + 31]), one);
                        }
                    }
                    break;

                }
            } else {
                strcpy(nameBuf, "main draw 6");  // 0x005c63c0; 0x00600328
                if (CurrentScreen != 5)
                    doCharIconAnim(); // 0x0047f6ee

                if (g_pCharInfo->Class == one
                    || g_pCharInfo->Class == CLASS_MONK
                    || g_pCharInfo->Class == CLASS_ROGUE) {
                    SetRect(&rcA, 0x127, 0xa, 0x16e, 0x1c);
                    SetRect(&rcB, 0xa, 0x102, 0x280, 0x1e0);
                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                }

                i = 0;
                cnt = 8;
                do {
                    if (g_pCharInfo->MemorizedSpell[i] != -1) {
                        if (DrawnMemorizedSpells[i] != g_pCharInfo->MemorizedSpell[i]
                            || NeedsFullRedraw != 0
                            || RectUnderCursor[CurrentScreen][0xc8 + i + 12] != 0
                            || SpellGemState[i] != 0) {

                            UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + i]), (int)(// 0x0046a14b
                                         ScreenRects[CurrentScreen][0xd4 + i]), one);

                            v = SpellGemState[i];
                            if (v > 0 && v < 8) {
                                switch (v) {
                                case 1:
                                    ((EQ_Image*)(g_0x00797360))->draw(
                                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                    break;
                                case 2:
                                case 6:
                                    ((EQ_Image*)(g_0x00797364))->draw(
                                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                    break;
                                case 3:
                                    ((EQ_Image*)(g_0x00797368))->draw(
                                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                    break;
                                case 4:
                                    ((EQ_Image*)(g_0x0079736c))->draw(
                                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                    break;
                                case 5:
                                    ((EQ_Image*)(g_0x00797368))->draw(
                                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                    break;
                                case 7:
                                    ((EQ_Image*)(g_0x00797360))->draw(
                                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]), one);
                                    break;
                                }
                            } else {
                                gidx = g_pCharInfo->MemorizedSpell[i];
                                if (gidx >= 0 && gidx < 0xfa0)
                                    spell = g_pSpellManager->Spells[gidx];
                                else
                                    spell = g_pSpellManager->DefaultSpell;
                                DrawImage((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + i]),
                                             spell->GemIcon);
                            }

                            DrawnMemorizedSpells[i] = g_pCharInfo->MemorizedSpell[i];
                        }
                    }
                    i++;
                } while (--cnt);

                if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0x39 - 55] != 0) {
                    drawPartial(g_pEQMain->OverlayHandle, (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][2]),
                                 (int)(ScreenRects[CurrentScreen][2]), one);

                    sprintf(numBuf, "%d", g_HotkeyPage + 1);  // 0x007f69f6; 0x005c5f6c; 0x005fb348
                    if (g_HotkeyPage < 9)   // 0x007f69f6
                        g_pTextO->WriteTextHD(numBuf, 0x3b, 0x134, 0xa, // 0x0049bf8c
                                                   g_FontArial14, one);   // 0x0063d3b0
                    else
                        g_pTextO->WriteTextHD(numBuf, 0x37, 0x134, 0xa, // 0x0049bf8c
                                                   g_FontArial14, one);   // 0x0063d3b0
                }

                i = 0;
                cnt = 6;
                do {
                    if (((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Type == 7) {   // 0x007F6862; 0x007f69f6
                        if (NeedsFullRedraw != 0
                            || RectUnderCursor[CurrentScreen][0xc8 + i] != 0
                            || RectDirty[CurrentScreen][0xc8 + i] != 0
                            || DrawnMemorizedSpells[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id]   // 0x007F6862; 0x007f69f6
                                 != g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id]   // 0x007F6862; 0x007f69f6
                            || SpellGemState[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id] != 0) {   // 0x007F6862; 0x007f69f6

                            SetRect(&rcA, 0x51, 0x2d, 0x78, 0x54);
                            UpdatePartyVitals((int)(&rcA), (int)(ScreenRects[CurrentScreen][0xc8 + i]), one); // 0x0046a14b

                            if (g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id] != -1) {   // 0x007F6862; 0x007f69f6
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xc8 + i][0] + 7,
                                        ScreenRects[CurrentScreen][0xc8 + i][1] + 9,
                                        ScreenRects[CurrentScreen][0xc8 + i][0] + 0x64,
                                        ScreenRects[CurrentScreen][0xc8 + i][1] + 0x64);

                                v = SpellGemState[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id];   // 0x007F6862; 0x007f69f6
                                if (v > 0 && v < 8) {
                                    switch (v) {
                                    case 1:
                                        ((EQ_Image*)(g_0x00797360))->draw((tagRECT*)(&rcA), one);
                                        break;
                                    case 2:
                                    case 6:
                                        ((EQ_Image*)(g_0x00797364))->draw((tagRECT*)(&rcA), one);
                                        break;
                                    case 3:
                                        ((EQ_Image*)(g_0x00797368))->draw((tagRECT*)(&rcA), one);
                                        break;
                                    case 4:
                                        ((EQ_Image*)(g_0x0079736c))->draw((tagRECT*)(&rcA), one);
                                        break;
                                    case 5:
                                        ((EQ_Image*)(g_0x00797368))->draw((tagRECT*)(&rcA), one);
                                        break;
                                    case 7:
                                        ((EQ_Image*)(g_0x00797360))->draw((tagRECT*)(&rcA), one);
                                        break;
                                    }
                                } else {
                                    gidx = g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id];   // 0x007F6862; 0x007f69f6
                                    if (gidx >= 0 && gidx < 0xfa0)
                                        spell = g_pSpellManager->Spells[gidx];
                                    else
                                        spell = g_pSpellManager->DefaultSpell;
                                    DrawImage((tagRECT*)(&rcA), spell->GemIcon);
                                }
                            }
                        }
                        DrawnMemorizedSpells[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id]   // 0x007F6862; 0x007f69f6
                            = g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[g_HotkeyPage * 10 + i].Id];   // 0x007F6862; 0x007f69f6
                    }
                    i++;
                } while (--cnt);

                i = 0;
                cnt = 6;
                do {
                    if (NeedsFullRedraw != 0
                        || RectUnderCursor[CurrentScreen][0xc8 + i] != 0
                        || RectDirty[CurrentScreen][0xc8 + i] != 0
                        || ReleasedAction == i + 0xc8
                        || PressedAction == i + 0xc8) {
                        RectDirty[CurrentScreen][0xc8 + i] = 0;
                        drawHotButton(i); // 0x004932bf
                    }
                    i++;
                } while (--cnt);
            }
        }

        strcpy(nameBuf, "main draw 7");  // 0x005c63c0; 0x0060031c

        switch (CurrentScreen) {
        case 0:
            if (RectUnderCursor[0][0xc8 + 27] != 0 || RectDirty[0][0xc8 + 27] != 0 || NeedsFullRedraw != 0
                || ReleasedAction == 0xe3) {
                ((EQ_Image*)(g_0x007957ac))->draw((tagRECT*)(ScreenRects[0][0xd4 + 15]), one);
                RectDirty[CurrentScreen][0xc8 + 27] = 0;
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 28] != 0
                || RectDirty[CurrentScreen][0xc8 + 28] != 0
                || NeedsFullRedraw != 0 || ReleasedAction == 0xe4) {
                ((EQ_Image*)(g_0x007957b0))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                RectDirty[CurrentScreen][0xc8 + 28] = 0;
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 29] != 0
                || RectDirty[CurrentScreen][0xc8 + 29] != 0
                || NeedsFullRedraw != 0 || ReleasedAction == 0xe5) {
                ((EQ_Image*)(g_0x00795798))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                RectDirty[CurrentScreen][0xc8 + 29] = 0;
            }

            if (PressedAction >= 0 && ReleasedAction != PressedAction) {
                switch (PressedAction) {
                case 0xe3:
                    ((EQ_Image*)(g_0x007957d0))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    break;
                case 0xe4:
                    ((EQ_Image*)(g_0x007957d4))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    break;
                case 0xe5:
                    ((EQ_Image*)(g_0x00795790))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    break;
                case 0xe6:
                    ((EQ_Image*)(g_0x007957f8))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 18]), one);
                    break;
                case 0xe7:
                    if (g_InvitePending != 0)   // 0x007f6afa
                        ((EQ_Image*)(g_0x007957e8))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 19]), one);
                    else
                        ((EQ_Image*)(g_0x0079577c))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 19]), one);
                    break;
                case 0xe8:
                    ((EQ_Image*)(g_0x0079576c))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 20]), one);
                    break;
                case 0xe9:
                    ((EQ_Image*)(g_0x007957e4))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 21]), one);
                    break;
                case 0xea:
                    if ((char)g_pControlledPlayer->StandingState == 0x6e)
                        ((EQ_Image*)(g_0x00795764))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 22]), one);
                    else
                        ((EQ_Image*)(g_0x007957f0))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 22]), one);
                    break;
                case 0xeb:
                    if (g_RunMode != 0) {   // 0x0079856d
                        ((EQ_Image*)(g_0x007957f4))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 23]), one);
                    } else {
                        g_0x00795584->field_0 = g_pMain2->OverlayHandle;
                        SetRect(&g_0x00795584->field_4, one, 0x1cd, 0x66, 0x1df);
                        ((EQ_Image*)(g_0x00795584))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 23]), one);
                    }
                    break;
                }
            }

            if ((RectUnderCursor[CurrentScreen][0xc8 + 31] != 0
                 || ReleasedAction == 0xe7 || NeedsFullRedraw != 0)
                && PressedAction != 0xe7 && g_InvitePending != 0) {   // 0x007f6afa
                ((EQ_Image*)(g_0x007957e0))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 19]), one);
            }

            if ((RectUnderCursor[CurrentScreen][0xc8 + 32] != 0
                 || ReleasedAction == 0xe8 || NeedsFullRedraw != 0)
                && PressedAction != 0xe8) {
                ((EQ_Image*)(g_0x00795768))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 20]), one);
            }

            if ((RectUnderCursor[CurrentScreen][0xc8 + 34] != 0
                 || ReleasedAction == 0xea || NeedsFullRedraw != 0)
                && PressedAction != 0xea) {
                if ((char)g_pControlledPlayer->StandingState == 0x6e)
                    ((EQ_Image*)(g_0x00795760))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 22]), one);
                else
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 22]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 22]), one);
            }

            if ((RectUnderCursor[CurrentScreen][0xc8 + 35] != 0
                 || ReleasedAction == 0xeb || NeedsFullRedraw != 0)
                && PressedAction != 0xeb) {
                if (g_RunMode != 0) {   // 0x0079856d
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 23]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 23]), one);
                } else {
                    g_0x00795584->field_0 = g_pMain2->OverlayHandle;
                    SetRect(&g_0x00795584->field_4, 0x200, 0x1c0, 0x265, 0x1d2);
                    ((EQ_Image*)(g_0x00795584))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 23]), one);
                }
            }

            if (ReleasedAction >= 0) {
                switch (ReleasedAction) {
                case 0xe6:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 18]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 18]), one);
                    break;
                case 0xe7:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 19]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 19]), one);
                    break;
                case 0xe9:
                    UpdatePartyVitals((int)(ScreenRects[CurrentScreen][0xd4 + 21]), (int)(// 0x0046a14b
                                 ScreenRects[CurrentScreen][0xd4 + 21]), one);
                    break;
                }
            }

            strcpy(nameBuf, "main draw 8");  // 0x005c63c0; 0x00600310
            break;

        case 1:
            if (RectUnderCursor[1][227] != 0 || RectDirty[1][227] != 0 || NeedsFullRedraw != 0
                || ReleasedAction == 0xe3) {
                ((EQ_Image*)(g_0x007957b0))->draw((tagRECT*)(ScreenRects[1][227]), one);
                RectDirty[CurrentScreen][0xc8 + 27] = 0;
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 28] != 0
                || RectDirty[CurrentScreen][0xc8 + 28] != 0
                || NeedsFullRedraw != 0 || ReleasedAction == 0xe4) {
                ((EQ_Image*)(g_0x00795794))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                RectDirty[CurrentScreen][0xc8 + 28] = 0;
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 29] != 0
                || RectDirty[CurrentScreen][0xc8 + 29] != 0
                || NeedsFullRedraw != 0 || ReleasedAction == 0xe5) {
                ((EQ_Image*)(g_0x00795798))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                RectDirty[CurrentScreen][0xc8 + 29] = 0;
            }

            if (NeedsFullRedraw != 0 || RectDirty[CurrentScreen][0xc8 + 37] != 0
                || RectUnderCursor[CurrentScreen][0xc8 + 37] != 0) {
                ((EQ_Image*)(g_0x00795788))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 25]), one);
                i = 0;
                cnt2 = 6;
                do {
                        RectDirty[CurrentScreen][0xc8 + i + 40] = one;
                    i++;
                } while (--cnt2);
            }

            if (PickingAbilitySkill != 0) {
                for (n = 0; n < SkillListCount; n++) {
                    ((EQ_Image*)(g_0x0079582c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x145 + n]), one);

                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][0x145 + n][0] + 0xf,
                            ScreenRects[CurrentScreen][0x145 + n][1] + 0xc,
                            0x280, 0x1e0);

                    c2 = SkillList[n];
                    if (c2 > 0x64) {
                        switch (c2) {
                        case 0x69:
                            ((EQ_Image*)(g_0x00795654))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6b:
                            ((EQ_Image*)(g_0x0079564c))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6f:
                            ((EQ_Image*)(g_0x007955e4))->draw((tagRECT*)(&rcA), one);
                            break;
                        }
                    } else {
                        ((EQ_Image*)(g_0x0079541c[SkillDict[c2]->ImageIndex]))->draw((tagRECT*)(&rcA), one);
                    }
                }

                if (SkillListCount != 0) {
                    SetRect(&rcA, 0x72, 0xd0, 0x8a, 0x112);
                    SetRect(&rcB, ScreenRects[CurrentScreen][0x163][0],
                                  ScreenRects[CurrentScreen][0x163][3],
                                  0x280, 0x1e0);
                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173

                    if (PressedAction == 0x163)
                        SetRect(&rcA, 0x72, 0xa0, 0x8a, 0xb8);
                    else
                        SetRect(&rcA, 0x72, 0xb8, 0x8a, 0xd0);

                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0x163]), one);
                }
            }


            for (n = 0; n < 6; n++) {
                if (NeedsFullRedraw != 0
                    || RectUnderCursor[CurrentScreen][0xc8 + n + 40] != 0
                    || ReleasedAction == n + 0xf0
                    || RectDirty[CurrentScreen][0xc8 + n + 40] != 0
                    || PressedAction == n + 0xf0) {

                    RectDirty[CurrentScreen][0xc8 + n + 40] = 0;

                    k = n + 0xf0;
                    c = g_AbilityList[n];
                    if (c == -1) {
                        if (PressedAction == n + 0xf0)
                            ((EQ_Image*)(g_0x00795930[k - 0xf0 + 6]))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                        else
                            ((EQ_Image*)(g_0x00795930[k - 0xf0]))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                    } else if (c > 0x64) {
                        if (c == 0x6f) {
                            if (PressedAction != n + 0xf0 && g_AltTimerReady != 0)   // 0x007cd846
                                ((EQ_Image*)(g_0x007955e4))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            else
                                ((EQ_Image*)(g_0x007955e8))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                        } else if (c == 0x6b) {
                            if (PressedAction != n + 0xf0
                                && g_pDisplay->GameTimeMs >= ((unsigned int*)g_pSelf->ActorInfo)[63])
                                ((EQ_Image*)(g_0x0079564c))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            else
                                ((EQ_Image*)(g_0x00795650))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                        } else if (c == 0x69) {
                            if (PressedAction != n + 0xf0
                                && g_pDisplay->GameTimeMs >= ((unsigned int*)g_pSelf->ActorInfo)[63])
                                ((EQ_Image*)(g_0x00795654))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            else
                                ((EQ_Image*)(g_0x00795658))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                        }
                    } else {
                        mvx = c;
                        ent = SkillDict[mvx];
                        if (ent->AltTimer == 2 && g_pEQMain != 0) {
                            if (PressedAction != n + 0xf0 && g_AltTimerReady != 0)   // 0x007cd846
                                ((EQ_Image*)(g_0x0079541c[ent->ImageIndex]))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            else
                                ((EQ_Image*)(g_0x0079541c[ent->ImageIndex2]))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                        } else {
                            if (PressedAction != n + 0xf0 && g_DoAbilityAvailable[mvx] != 0)   // 0x007cd7e0
                                ((EQ_Image*)(g_0x0079541c[ent->ImageIndex]))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                            else
                                ((EQ_Image*)(g_0x0079541c[ent->ImageIndex2]))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][0xf0 + n]), one);
                        }
                    }
                }
            }

            if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                switch (PressedAction) {
                case 0xe3:
                    ((EQ_Image*)(g_0x007957d4))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    break;
                case 0xe4:
                    ((EQ_Image*)(g_0x007957d8))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    break;
                case 0xe5:
                    ((EQ_Image*)(g_0x00795790))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    break;
                }
            }

            if (PickingAbilitySkill != 0) {
                if (PressedAction >= 0x145 && PressedAction <= 0x162) {
                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][PressedAction][0] + 0xf,
                            ScreenRects[CurrentScreen][PressedAction][1] + 0xc,
                            0x280, 0x1e0);

                    c2 = SkillList[PressedAction - 0x145];
                    if (c2 > 0x64) {
                        switch (c2) {
                        case 0x69:
                            ((EQ_Image*)(g_0x00795658))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6b:
                            ((EQ_Image*)(g_0x00795650))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6f:
                            ((EQ_Image*)(g_0x007955e8))->draw((tagRECT*)(&rcA), one);
                            break;
                        }
                    } else {
                        ((EQ_Image*)(g_0x0079541c[SkillDict[c2]->ImageIndex2]))->draw((tagRECT*)(&rcA), one);
                    }
                }
            }

            strcpy(nameBuf, "main draw 9");  // 0x005c63c0; 0x00600304
            break;

        case 2:
            if (RectUnderCursor[2][227] != 0 || RectDirty[2][227] != 0 || NeedsFullRedraw != 0
                || ReleasedAction == 0xe3) {
                ((EQ_Image*)(g_0x007957ac))->draw((tagRECT*)(ScreenRects[2][227]), one);
                RectDirty[CurrentScreen][0xc8 + 27] = 0;
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 28] != 0
                || RectDirty[CurrentScreen][0xc8 + 28] != 0
                || NeedsFullRedraw != 0 || ReleasedAction == 0xe4) {
                ((EQ_Image*)(g_0x00795794))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                RectDirty[CurrentScreen][0xc8 + 28] = 0;
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 29] != 0
                || RectDirty[CurrentScreen][0xc8 + 29] != 0
                || NeedsFullRedraw != 0 || ReleasedAction == 0xe5) {
                ((EQ_Image*)(g_0x00795798))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                RectDirty[CurrentScreen][0xc8 + 29] = 0;
            }

            if (NeedsFullRedraw != 0 || RectDirty[CurrentScreen][0xc8 + 37] != 0
                || RectUnderCursor[CurrentScreen][0xc8 + 37] != 0) {
                ((EQ_Image*)(g_0x00795788))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 25]), one);
                i = 0;
                cnt2 = 6;
                do {
                        RectDirty[CurrentScreen][0xc8 + i + 46] = one;
                    i++;
                } while (--cnt2);
            }

            if (PickingCombatSkill != 0) {
                for (n = 0; n < CombatSkillCount; n++) {
                    ((EQ_Image*)(g_0x0079582c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x145 + n]), one);

                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][0x145 + n][0] + 0xf,
                            ScreenRects[CurrentScreen][0x145 + n][1] + 0xc,
                            0x280, 0x1e0);

                    c2 = SkillList[n];
                    if (c2 > 0x64) {
                        switch (c2) {
                        case 0x69:
                            ((EQ_Image*)(g_0x00795654))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6b:
                            ((EQ_Image*)(g_0x0079564c))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6f:
                            ((EQ_Image*)(g_0x007955e4))->draw((tagRECT*)(&rcA), one);
                            break;
                        }
                    } else {
                        ((EQ_Image*)(g_0x0079541c[SkillDict[c2]->ImageIndex]))->draw((tagRECT*)(&rcA), one);
                    }
                }

                if (CombatSkillCount != 0) {
                    SetRect(&rcA, 0x72, 0xd0, 0x8a, 0x112);
                    SetRect(&rcB, ScreenRects[CurrentScreen][0x163][0],
                                  ScreenRects[CurrentScreen][0x163][3],
                                  0x280, 0x1e0);
                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173

                    if (PressedAction == 0x163)
                        SetRect(&rcA, 0x72, 0xa0, 0x8a, 0xb8);
                    else
                        SetRect(&rcA, 0x72, 0xb8, 0x8a, 0xd0);

                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0x163]), one);
                }
            }

            for (n = 0; n < 4; n++) {
                if (NeedsFullRedraw != 0
                    || RectUnderCursor[CurrentScreen][0xf8 + n] != 0
                    || RectDirty[CurrentScreen][0xf8 + n] != 0
                    || ReleasedAction == n + 0xf8
                    || PressedAction == n + 0xf8) {

                    RectDirty[CurrentScreen][0xf8 + n] = 0;

                    c = g_DoAbilityList[n];
                    if (c >= 0) {
                        if (c > 0x64) {
                            if (c == 0x6f && (c = g_DoAbilityList[n], g_pEQMain != 0)) {
                                    if (PressedAction != n + 0xf8 && g_AltTimerReady != 0)   // 0x007cd846
                                        ((EQ_Image*)(g_0x007955e4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                    else
                                        ((EQ_Image*)(g_0x007955e8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            } else if (c == 0x6b) {
                                if (PressedAction != n + 0xf8
                                    && g_pDisplay->GameTimeMs >= ((unsigned int*)g_pSelf->ActorInfo)[63])
                                    ((EQ_Image*)(g_0x0079564c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x00795650))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            } else if (c == 0x69) {
                                if (PressedAction != n + 0xf8
                                    && g_pDisplay->GameTimeMs >= ((unsigned int*)g_pSelf->ActorInfo)[63])
                                    ((EQ_Image*)(g_0x00795654))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x00795658))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            }
                        } else {
                            cntb = c; ent = SkillDict[cntb];
                            if (ent->AltTimer == 2 && g_pEQMain != 0) {
                                if (PressedAction != n + 0xf8 && g_AltTimerReady != 0)   // 0x007cd846
                                    ((EQ_Image*)(g_0x0079541c[ent->ImageIndex]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x0079541c[ent->ImageIndex2]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            } else {
                                if (PressedAction == n + 0xf8 || g_DoAbilityAvailable[cntb] == 0)   // 0x007cd7e0
                                    ((EQ_Image*)(g_0x0079541c[ent->ImageIndex2]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                                else
                                    ((EQ_Image*)(g_0x0079541c[ent->ImageIndex]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            }
                        }
                    } else {
                        if (n == 0) {
                            if (PressedAction == 0xf8)
                                ((EQ_Image*)(g_0x0079581c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            else
                                ((EQ_Image*)(g_0x00795804))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                        } else if (n == 1) {
                            if (PressedAction == 0xf9)
                                ((EQ_Image*)(g_0x00795820))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            else
                                ((EQ_Image*)(g_0x00795808))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                        } else if (n == 2) {
                            if (PressedAction == 0xfa)
                                ((EQ_Image*)(g_0x00795824))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            else
                                ((EQ_Image*)(g_0x0079580c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                        } else if (n == 3) {
                            if (PressedAction == 0xfb)
                                ((EQ_Image*)(g_0x00795828))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                            else
                                ((EQ_Image*)(g_0x00795810))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + n]), one);
                        }
                    }
                }
            }

            if (PressedAction >= 0) {
                switch (PressedAction) {
                case 0xe3:
                    ((EQ_Image*)(g_0x007957d0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                    break;
                case 0xe4:
                    ((EQ_Image*)(g_0x007957d8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                    break;
                case 0xe5:
                    ((EQ_Image*)(g_0x00795790))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                    break;
                case 0xf6:
                    ((EQ_Image*)(g_0x00795814))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf6]), one);
                    break;
                case 0xf7:
                    ((EQ_Image*)(g_0x00795818))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf7]), one);
                    break;
                }
            }

            if (g_PrimaryAttackReady == 0)   // 0x007cd844
                ((EQ_Image*)(g_0x00795814))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf6]), one);

            if (g_PrimaryAttackReady == 0)   // 0x007cd844
                ((EQ_Image*)(g_0x00795818))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf7]), one);

            if (PickingCombatSkill != 0) {
                if (PressedAction >= 0x145 && PressedAction <= 0x162) {
                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][PressedAction][0] + 0xf,
                            ScreenRects[CurrentScreen][PressedAction][1] + 0xc,
                            0x280, 0x1e0);

                    c2 = SkillList[PressedAction - 0x145];
                    if (c2 > 0x64) {
                        switch (c2) {
                        case 0x69:
                            ((EQ_Image*)(g_0x00795658))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6b:
                            ((EQ_Image*)(g_0x00795650))->draw((tagRECT*)(&rcA), one);
                            break;
                        case 0x6f:
                            ((EQ_Image*)(g_0x007955e8))->draw((tagRECT*)(&rcA), one);
                            break;
                        }
                    } else {
                        ((EQ_Image*)(g_0x0079541c[SkillDict[c2]->ImageIndex2]))->draw((tagRECT*)(&rcA), one);
                    }
                }
            }

            if (NeedsFullRedraw != 0
                || RectUnderCursor[CurrentScreen][0xc8 + 46] != 0
                || RectDirty[CurrentScreen][0xc8 + 46] != 0) {
                if ((EQ_Equipment*)g_pCharInfo->Inventory[13] != 0)
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[13])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf6]), one);
            }

            if (NeedsFullRedraw != 0
                || RectUnderCursor[CurrentScreen][0xc8 + 47] != 0
                || RectDirty[CurrentScreen][0xc8 + 47] != 0) {
                if ((EQ_Equipment*)g_pCharInfo->Inventory[11] != 0)
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[11])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf7]), one);

                if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[11]))) {   // 0x004f0bd4
                    SetRect(&rcA,
                            ScreenRects[CurrentScreen][0xf7][2] - 0x13,
                            ScreenRects[CurrentScreen][0xf7][3] - 0xf,
                            ScreenRects[CurrentScreen][0xf7][2],
                            ScreenRects[CurrentScreen][0xf7][3]);
                    ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                    sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                 (((EQ_Equipment*)g_pCharInfo->Inventory[11])->StackCount - 1)
                                     / ((EQ_Equipment*)g_pCharInfo->Inventory[11])->MaxCharges + 1);

                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                               ScreenRects[CurrentScreen][0xf7][0] + 0x1a,
                                               ScreenRects[CurrentScreen][0xf7][1] + 0x1d,
                                               0xa, g_FontArial10, one);   // 0x0063d3a8
                }
            }

            strcpy(nameBuf, "main draw 10");  // 0x005c63c0; 0x006002f4
            break;

        case 3:
            if (RectUnderCursor[3][227] != 0 || RectDirty[3][227] != 0 || NeedsFullRedraw != 0
                || ReleasedAction == 0xe3) {
                ((EQ_Image*)(g_0x007957ac))->draw((tagRECT*)(ScreenRects[3][227]), one);
                RectDirty[CurrentScreen][0xc8 + 27] = 0;
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 28] != 0
                || RectDirty[CurrentScreen][0xc8 + 28] != 0
                || NeedsFullRedraw != 0 || ReleasedAction == 0xe4) {
                ((EQ_Image*)(g_0x007957b0))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                RectDirty[CurrentScreen][0xc8 + 28] = 0;
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 29] != 0
                || RectDirty[CurrentScreen][0xc8 + 29] != 0
                || NeedsFullRedraw != 0 || ReleasedAction == 0xe5) {
                ((EQ_Image*)(g_0x00795794))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                RectDirty[CurrentScreen][0xc8 + 29] = 0;
            }

            if (NeedsFullRedraw != 0 || RectDirty[CurrentScreen][0xc8 + 37] != 0
                || RectUnderCursor[CurrentScreen][0xc8 + 37] != 0) {
                ((EQ_Image*)(g_0x00795784))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 25]), one);
                i = 0;
                cnt2 = 0xc;
                do {
                        RectDirty[CurrentScreen][0x39 + i] = one;
                    i++;
                } while (--cnt2);
            }

            if (PressedAction >= 0) {
                sdisp = PressedAction;
                if (sdisp >= 0x39) {
                    if (sdisp > 0x44) {
                        if (sdisp != 0x4e) {
                            if (sdisp != 0x4f) {
                                if (sdisp != 0xe3) {
                                    if (sdisp != 0xe4) {
                                        if (sdisp == 0xe5)
                                            ((EQ_Image*)(g_0x007957d8))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 17]), one);
                                    } else
                                        ((EQ_Image*)(g_0x007957d4))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 16]), one);
                                } else
                                    ((EQ_Image*)(g_0x007957d0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xd4 + 15]), one);
                            } else
                                ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4f]), one);
                        } else
                            ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4e]), one);
                    } else
                        ((EQ_Image*)(g_0x007957dc))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][sdisp]), one);
                }
            }

            i = 0;
            cnt12 = 12;
            for (;;) {
                if (NeedsFullRedraw != 0
                    || RectUnderCursor[CurrentScreen][0x39 + i] != 0
                    || ReleasedAction == i + 0x39
                    || RectDirty[CurrentScreen][0x39 + i] != 0) {

                    if (PressedAction != i + 0x39)
                        ((EQ_Image*)(g_0x007959b0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x39 + i]), one);

                    RectDirty[CurrentScreen][0x39 + i] = 0;

                    len = (short)strlen(g_Socials[g_SocialPage * 12 + i].Name);  // 0x007F67F9; 0x005c69d0
                    sum2 = 0;
                    textLen = 0;
                    if (len > 0) {
                        textp = g_Socials[g_SocialPage * 12 + i].Name;   // 0x007f67f9
                        cnt = len;
                        do {
                            if (*textp > 0)
                                sum2 = sum2 + g_0x00809448[*textp].field_0;
                            textp++;
                        } while (--cnt);
                    }
                    sum2 = sum2 >> 1;
                    if (sum2 > 0x14)
                        sum2 = 0x14;

                    g_pTextO->WriteTextHD(g_Socials[g_SocialPage * 12 + i].Name, ScreenRects[CurrentScreen][0x39 + i][0] - sum2 + 0x17, ScreenRects[CurrentScreen][0x39 + i][1] + 5, g_Socials[g_SocialPage * 12 + i].Color, g_FontArial12, one);   // 0x007F67F9; 0x0063d3ac; 0x0049bf8c
                }
                i++;
                if (--cnt12 == 0) break;
            }

            if (PressedAction != 0x4e)
                ((EQ_Image*)(g_0x00795a54))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4e]), one);

            if (PressedAction != 0x4f)
                ((EQ_Image*)(g_0x00795a58))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4f]), one);

            sprintf(numBuf, "%d", g_SocialPage + 1);  // 0x007F67F9; 0x005c5f6c; 0x005fb348

            if (g_SocialPage < 9)   // 0x007f67f9
                tx3 = ScreenRects[CurrentScreen][0x4e][0] + 0x1b;
            else
                tx3 = ScreenRects[CurrentScreen][0x4e][0] + 0x18;

            dcx = ScreenRects[CurrentScreen][0x4e][1] - 2;
            dcy = dcx + 1;
            SetRect(&rcA, ScreenRects[CurrentScreen][0x4e][0] + 0x14,
                          dcx,
                          ScreenRects[CurrentScreen][0x4e][0] + 0x15,
                          dcy);
            ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);
            g_pTextO->WriteTextHD(numBuf, tx3, // 0x0049bf8c
                                       dcy,
                                       0xa, g_FontArial14, one);   // 0x0063d3b0

            if (SocialEditOpen != 0) {
                SetRect(&rcA, 0x6f, 0x140, 0x79, 0x14a);
                ((EQ_Image*)(g_0x00795a50))->draw((tagRECT*)(&rcA), one);

                switch (g_SocialEditLine) {   // 0x007F67FC
                case 0:
                    g_pTextO->WriteTextHD(">", 0x7a, 0x163, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 1:
                    g_pTextO->WriteTextHD(">", 0x7a, 0x177, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 2:
                    g_pTextO->WriteTextHD(">", 0x7a, 0x18b, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 3:
                    g_pTextO->WriteTextHD(">", 0x7a, 0x19f, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 4:
                    g_pTextO->WriteTextHD(">", 0x7a, 0x1b3, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                case 5:
                    g_pTextO->WriteTextHD(">", 0xd2, 0x14b, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fbb8c
                    break;
                }

                g_pTextO->WriteTextHD(g_EditSocial.Name, 0xd7, 0x14b, 0xa, g_FontArial14, one); // 0x007F62E8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD("A", 0x19f, 0x14b, g_EditSocial.Color, g_FontArial14, one); // 0x007F67F8; 0x0063d3b0; 0x0049bf8c; 0x00600cb0
                g_pTextO->WriteTextHD(g_EditSocial.Line[0], 0x84, 0x161, 0xa, g_FontArial14, one); // 0x007F62F8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD(g_EditSocial.Line[1], 0x84, 0x175, 0xa, g_FontArial14, one); // 0x007F63F8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD((g_EditSocial.Line[2]), 0x84, 0x189, 0xa, g_FontArial14, one); // 0x007F64F8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD(g_EditSocial.Line[3], 0x84, 0x19d, 0xa, g_FontArial14, one); // 0x007F65F8; 0x0063d3b0; 0x0049bf8c
                g_pTextO->WriteTextHD((g_EditSocial.Line[4]), 0x84, 0x1b1, 0xa, g_FontArial14, one); // 0x007F66F8; 0x0063d3b0; 0x0049bf8c
            }

            if (PressedAction == 0x4c)
                ((EQ_Image*)(g_0x00795a0c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4c]), one);

            if (PressedAction == 0x4d)
                ((EQ_Image*)(g_0x00795928))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x4d]), one);

            strcpy(nameBuf, "main draw 11");  // 0x005c63c0; 0x006002e4
            break;

        case 4:
            if (NeedsFullRedraw != 0) {
                if (MerchantOpen != 0) {
                    ((EQ_Image*)(g_0x0079596c))->draw((tagRECT*)(ScreenRects[4][373]), one);
                } else if (LootOpen != 0) {
                    ((EQ_Image*)(g_0x0079596c))->draw((tagRECT*)(ScreenRects[4][373]), one);
                } else if (TradeOpen != 0) {
                    if (g_pTradeTarget != 0 && (char)g_pTradeTarget->Type == one) {
                        SetRect(&rcA, 0x190, 0, 0x207, 0x1e0);
                        SetRect(&rcB, 0, 0, 0x280, 0x1e0);
                        drawPartial(g_pMain14->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                    } else {
                        ((EQ_Image*)(g_0x00795a3c))->draw((tagRECT*)(ScreenRects[4][374]), one);
                    }
                } else if (BankOpen != 0) {
                    SetRect(&rcA, 0x79, 0, 0xf0, 0x1e0);
                    drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0x4f + 105]), one);
                } else {
                    ((EQ_Image*)(g_0x00795830))->draw((tagRECT*)(ScreenRects[4][377]), one);

                    if (SkillsSubScreen == 0)
                        ((EQ_Image*)(g_0x00795838))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 21]), one);

                    if (SkillsSubScreen != 0)
                        ((EQ_Image*)(g_0x00795840))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][30]), one);
                    else
                        ((EQ_Image*)(g_0x00795844))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][31]), one);
                }

                if (InspectActive == 0)
                    ((EQ_Image*)(g_0x00795834))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 20]), one);
            }

            if (MerchantOpen != 0 || LootOpen != 0) {
                if (RectUnderCursor[CurrentScreen][0xc8 + 173] != 0
                    || RectDirty[CurrentScreen][0xc8 + 173] != 0) {
                    RectDirty[CurrentScreen][0xc8 + 173] = 0;

                    cly = g_pDragItem->PreviousRect[1];
                    clx = g_pDragItem->PreviousRect[0];

                    clj = clx - ScreenRects[CurrentScreen][0x163 + 18][0];
                    if (clj < 0) {
                        clj = 0;
                        clx = ScreenRects[CurrentScreen][0x163 + 18][0];
                    }

                    clw = g_pDragItem->PreviousRect[2]
                        - ScreenRects[CurrentScreen][0x163 + 18][0];
                    if (clw > ScreenRects[CurrentScreen][0x163 + 18][2]
                            - ScreenRects[CurrentScreen][0x163 + 18][0])
                        clw = ScreenRects[CurrentScreen][0x163 + 18][2]
                            - ScreenRects[CurrentScreen][0x163 + 18][0];

                    ck = cly - ScreenRects[CurrentScreen][0x163 + 18][1];
                    if (ck < 0) {
                        ck = 0;
                        cly = ScreenRects[CurrentScreen][0x163 + 18][1];
                    }

                    clh = g_pDragItem->PreviousRect[3]
                        - ScreenRects[CurrentScreen][0x163 + 18][1];
                    if (clh > ScreenRects[CurrentScreen][0x163 + 18][3]
                            - ScreenRects[CurrentScreen][0x163 + 18][1])
                        clh = ScreenRects[CurrentScreen][0x163 + 18][3]
                            - ScreenRects[CurrentScreen][0x163 + 18][1];

                    clj = clj + g_0x0079596c->field_4.left;
                    if (clj > g_0x0079596c->field_4.right)
                        clj = g_0x0079596c->field_4.right;

                    clw = clw + g_0x0079596c->field_4.left;
                    if (clw > g_0x0079596c->field_4.right)
                        clw = g_0x0079596c->field_4.right;

                    j4 = g_0x0079596c->field_4.top;
                    ck = ck + j4;
                    if (ck > g_0x0079596c->field_4.bottom)
                        ck = g_0x0079596c->field_4.bottom;

                    clh = clh + j4;
                    if (clh > g_0x0079596c->field_4.bottom)
                        clh = g_0x0079596c->field_4.bottom;

                    if (clw > clj && clh > ck) {
                        SetRect(&rcA, clj, ck, clw, clh);
                        SetRect(&rcB, clx, cly, clx, cly);

                        if (LootOpen != 0) {
                            drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                        }

                        if (MerchantOpen != 0) {
                            drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                        }
                    }
                }

                if (MerchantOpen != 0) {
                    n = 0;
                    nx = 0;
                    do {
                        if (RectDirty[CurrentScreen][0xf8 + nx + 12] != 0
                            || RectUnderCursor[CurrentScreen][0xf8 + nx + 12] != 0
                            || NeedsFullRedraw != 0) {
                            RectDirty[CurrentScreen][0xf8 + nx + 12] = 0;
                            RectDirty[CurrentScreen][0xf8 + 45] = one;
                            RectDirty[CurrentScreen][0xf8 + 46] = one;

                            entp = (EQ_Equipment**)&ItemList[(short)(n + ItemListPage * 2)];
                            if (*entp != 0
                                && (RectUnderCursor[CurrentScreen][0xf8 + nx + 12] != 0
                                    || NeedsFullRedraw != 0)) {
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + nx + 12][0] + 3,
                                        ScreenRects[CurrentScreen][0xf8 + nx + 12][1] + 3,
                                        0x280, 0x1e0);
                                DrawImage((tagRECT*)(&rcA), (*entp)->IconID);

                                if (IsStackable((EQ_Item*)(*entp))) {   // 0x004f0bd4
                                    SetRect(&rcA,
                                            ScreenRects[CurrentScreen][0xf8 + nx + 12][2] - 0x12,
                                            ScreenRects[CurrentScreen][0xf8 + nx + 12][3] - 0xe,
                                            ScreenRects[CurrentScreen][0xf8 + nx + 12][2],
                                            ScreenRects[CurrentScreen][0xf8 + nx + 12][3]);
                                    ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                    sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                                 ((*entp)->StackCount - 1) / (*entp)->MaxCharges + 1);
                                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                        ScreenRects[CurrentScreen][0xf8 + nx + 12][2] - 0xd,
                                        ScreenRects[CurrentScreen][0xf8 + nx + 12][3] - 9,
                                        0xa, g_FontArial10, one);   // 0x0063d3a8
                                }
                            }
                        }
                        n++;
                        nx++;
                    } while (n < 0xc);

                    if (RectDirty[CurrentScreen][0xf8 + 11] != 0
                        || RectUnderCursor[CurrentScreen][0xf8 + 11] != 0
                        || NeedsFullRedraw != 0) {
                        RectDirty[CurrentScreen][0xf8 + 11] = 0;
                        RectDirty[CurrentScreen][0xf8 + 45] = one;
                        RectDirty[CurrentScreen][0xf8 + 46] = one;

                        if (SelectedItem != 0 && *SelectedItem != 0
                            && (RectUnderCursor[CurrentScreen][0xf8 + 11] != 0
                                || NeedsFullRedraw != 0)) {
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0xf8 + 11][0] + 3,
                                    ScreenRects[CurrentScreen][0xf8 + 11][1] + 3,
                                    0x280, 0x1e0);
                            DrawImage((tagRECT*)(&rcA), (*SelectedItem)->IconID);

                            if (IsStackable((EQ_Item*)(*SelectedItem))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + 11][2] - 0x12,
                                        ScreenRects[CurrentScreen][0xf8 + 11][3] - 0xe,
                                        ScreenRects[CurrentScreen][0xf8 + 11][2],
                                        ScreenRects[CurrentScreen][0xf8 + 11][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                             (((EQ_Equipment*)*SelectedItem)->StackCount - 1) / ((EQ_Equipment*)*SelectedItem)->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][0xf8 + 11][2] - 0xd,
                                    ScreenRects[CurrentScreen][0xf8 + 11][3] - 9,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                    }
                } else if (LootOpen != 0) {
                    n = 0;
                    nx = 0;
                    do {
                        if (RectDirty[CurrentScreen][0xf8 + nx + 27] != 0
                            || RectUnderCursor[CurrentScreen][0xf8 + nx + 27] != 0
                            || NeedsFullRedraw != 0) {
                            RectDirty[CurrentScreen][0xf8 + nx + 27] = 0;
                            RectDirty[CurrentScreen][0xf8 + 45] = one;
                            RectDirty[CurrentScreen][0xf8 + 46] = one;

                            entp = (EQ_Equipment**)&ItemList[(short)(n + ItemListPage * 2)];
                            if (*entp != 0
                                && (RectUnderCursor[CurrentScreen][0xf8 + nx + 27] != 0
                                    || NeedsFullRedraw != 0)) {
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + nx + 27][0] + 3,
                                        ScreenRects[CurrentScreen][0xf8 + nx + 27][1] + 3,
                                        0x280, 0x1e0);
                                ((EQ_Image*)(g_0x0079541c[(*entp)->IconID]))->draw((tagRECT*)(&rcA), one);

                                if (IsStackable((EQ_Item*)(*entp))) {   // 0x004f0bd4
                                    SetRect(&rcA,
                                            ScreenRects[CurrentScreen][0xf8 + nx + 27][2] - 0x12,
                                            ScreenRects[CurrentScreen][0xf8 + nx + 27][3] - 0xe,
                                            ScreenRects[CurrentScreen][0xf8 + nx + 27][2],
                                            ScreenRects[CurrentScreen][0xf8 + nx + 27][3]);
                                    ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                    sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                                 ((*entp)->StackCount - 1) / (*entp)->MaxCharges + 1);
                                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                        ScreenRects[CurrentScreen][0xf8 + nx + 27][2] - 0xd,
                                        ScreenRects[CurrentScreen][0xf8 + nx + 27][3] - 9,
                                        0xa, g_FontArial10, one);   // 0x0063d3a8
                                }
                            }
                        }
                        n++;
                        nx++;
                    } while (n < 0x10);
                }

                if (MerchantOpen != 0 && LootOpen == 0 && SelectedItem != 0) {
                    n = 0;
                    rectIndex = 0;
                    do {
                        if (*SelectedItem != 0
                                && *SelectedItem == ItemList[(short)(n + ItemListPage * 2)]) {
                            if (FrameFlip == 0) {
                                ItemBlink ^= one;
                            }

                            if (ItemBlink != 0) {
                                SetRect(&rcA, 0x167, 0x8a, 0x196, 0xb9);
                            } else {
                                SetRect(&rcA, 0x167, 0xb9, 0x196, 0xe8);
                            }

                            drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                         ScreenRects[CurrentScreen][0xf8 + rectIndex + 12]), one);
                            RectUnderCursor[CurrentScreen][0xf8 + 45] = one;
                            RectUnderCursor[CurrentScreen][0xf8 + 46] = one;
                        }
                        n++;
                        rectIndex++;
                    } while (n < 0xc);
                }

                if (NeedsFullRedraw != 0
                    || RectUnderCursor[CurrentScreen][0xf8 + 45] != 0
                    || RectDirty[CurrentScreen][0xf8 + 45] != 0) {
                    if (MerchantOpen != 0) {
                        sk = ItemListPage * 2 - 1;
                    }
                    if (LootOpen != 0) {
                        sk = ItemListPage * 2 - 1;
                    }

                    RectDirty[CurrentScreen][0xf8 + 45] = 0;
                    if (sk >= 0) {
                        ef = (EQ_Equipment**)&ItemList[sk];
                        cntc = sk + 1;
                        do {
                            if (*ef != 0) {
                                RectDirty[CurrentScreen][0xf8 + 45] = one;
                            }
                            ef--;
                        } while (--cntc);
                    }

                    if (RectDirty[CurrentScreen][0xf8 + 45] != 0) {
                        RectDirty[CurrentScreen][0xf8 + 45] = 0;
                        ((EQ_Image*)(g_0x007959cc))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 45]), one);
                    }
                }

                if (NeedsFullRedraw != 0
                    || RectUnderCursor[CurrentScreen][0xf8 + 46] != 0
                    || RectDirty[CurrentScreen][0xf8 + 46] != 0) {
                    if (MerchantOpen != 0) {
                        sk = ItemListPage * 2 + 0xc;
                    }
                    if (LootOpen != 0) {
                        sk = ItemListPage * 2 + 0x10;
                    }

                    RectDirty[CurrentScreen][0xf8 + 46] = 0;
                    if (sk < 0x1e) {
                        entp = (EQ_Equipment**)&ItemList[sk];
                        cnt2 = 0x1e - sk;
                        do {
                            if (*entp != 0) {
                                RectDirty[CurrentScreen][0xf8 + 46] = one;
                            }
                            entp++;
                        } while (--cnt2);
                    }

                    if (RectDirty[CurrentScreen][0xf8 + 46] != 0) {
                        RectDirty[CurrentScreen][0xf8 + 46] = 0;
                        ((EQ_Image*)(g_0x007959d0))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 46]), one);
                    }
                }

                if (RectUnderCursor[CurrentScreen][0xf8 + 125] != 0 || NeedsFullRedraw != 0) {
                    if (MerchantOpen != 0 && g_pMerchant != 0) {
                        strcpy(numBuf, g_pEverQuest->trimName(g_pMerchant->Name));  // 0x005c63c0; 0x00537d39
                        strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                    }

                    if (LootOpen != 0) {
                        if (g_pCorpse != 0) {
                            strcpy(numBuf, g_pEverQuest->trimName(g_pCorpse->Name));  // 0x005c63c0; 0x00537d39
                            strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                        } else {
                            strcpy(numBuf, "corpse");  // 0x005c63c0; 0x00600c94
                        }
                    }

                    g_pTextO->WriteTextHD(numBuf, 0xa, 0xd, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                }

                if (MerchantOpen != 0) {
                    if (ReleasedAction == 0x112 || PressedAction == 0x112
                        || RectUnderCursor[CurrentScreen][0xf8 + 26] != 0
                        || NeedsFullRedraw != 0) {
                        if (PressedAction == 0x112) {
                            if (SelectedItemIndex >= 0x1e && SelectedItem != 0 && *SelectedItem != 0) {
                                SetRect(&rcA, 0x168, 0x77, 0x1b6, 0x89);
                            } else {
                                SetRect(&rcA, 0x168, 0x64, 0x1b6, 0x76);
                            }
                        } else {
                            if (SelectedItemIndex >= 0x1e && SelectedItem != 0 && *SelectedItem != 0) {
                                SetRect(&rcA, 0x168, 0x51, 0x1b6, 0x63);
                            } else {
                                SetRect(&rcA, 0x106, 0x1c2, 0x154, 0x1d4);
                            }
                        }

                        drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 26]), one);
                    }
                }

                if (MerchantOpen != 0 && MerchantReady == 0) {
                    if (SelectedItemIndex >= 0x1e && SelectedItem != 0 && *SelectedItem != 0) {
                        SetRect(&rcA, 0x168, 0x77, 0x1b6, 0x89);
                    } else {
                        SetRect(&rcA, 0x168, 0x64, 0x1b6, 0x76);
                    }

                    drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0xf8 + 26]), one);
                }

                if (PressedAction != -1) {
                    switch (PressedAction) {
                    case 0x110:
                        ((EQ_Image*)(g_0x00795970))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 24]), one);
                        break;
                    case 0x111:
                        ((EQ_Image*)(g_0x00795974))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 25]), one);
                        break;
                    case 0x123:
                        ((EQ_Image*)(g_0x00795970))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 43]), one);
                        break;
                    case 0x124:
                        ((EQ_Image*)(g_0x00795974))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 44]), one);
                        break;
                    }
                } else {
                    if (MerchantOpen != 0
                        && (ReleasedAction == 0x110
                            || RectUnderCursor[CurrentScreen][0xf8 + 24] != 0)) {
                        SetRect(&rcA, 0x1af, 0x1b2, 0x1d6, 0x1d3);
                        drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 24]), one);
                    }

                    if (MerchantOpen != 0
                        && (ReleasedAction == 0x111
                            || RectUnderCursor[CurrentScreen][0xf8 + 25] != 0)) {
                        SetRect(&rcA, 0x1e0, 0x1b2, 0x207, 0x1d3);
                        drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 25]), one);
                    }

                    if (LootOpen != 0
                        && (ReleasedAction == 0x123
                            || RectUnderCursor[CurrentScreen][0xf8 + 43] != 0)) {
                        SetRect(&rcA, 0x1af, 0x1b2, 0x1d6, 0x1d3);
                        drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 43]), one);
                    }

                    if (LootOpen != 0
                        && (ReleasedAction == 0x124
                            || RectUnderCursor[CurrentScreen][0xf8 + 44] != 0)) {
                        SetRect(&rcA, 0x1e0, 0x1b2, 0x207, 0x1d3);
                        drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 44]), one);
                    }
                }
            } else {
            if (TradeOpen != 0) {
                if (g_pTradeTarget != 0 && (char)g_pTradeTarget->Type == one) {
                    SetRect(&rcA, 0x190, 0, 0x207, 0x1e0);
                    SetRect(&rcB, 0, 0, 0x280, 0x1e0);
                    drawPartial(g_pMain14->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173

                    strcpy(numBuf, this->truncateTextToWidth(g_pEverQuest->trimName(g_pTradeTarget->Name), 0x5a, 0));  // 0x005c63c0; 0x00537d39; 0x00470e08
                    g_pTextO->WriteTextHD(numBuf, 0xa, 0xf, 0xe, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    e4 = (EQ_Equipment**)TradeMyItems;
                    iC = 0;
                    cnt = 4;
                    do {
                        if (*e4 != 0) {
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 62][0] + 3,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 62][1] + 3,
                                    0x280, 0x1e0);
                            ((EQ_Image*)(g_0x0079541c[(*e4)->IconID]))->draw((tagRECT*)(&rcA), one);

                            if (IsStackable((EQ_Item*)(*e4))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 62][2] - 0x12,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 62][3] - 0xe,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 62][2],
                                        ScreenRects[CurrentScreen][0xf8 + iC + 62][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                             ((*e4)->StackCount - 1) / (*e4)->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][0xf8 + iC + 62][2] - 0xd,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 62][3] - 9,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                        iC++;
                        e4++;
                    } while (--cnt);

                    sprintf(numBuf, "%d", TradeMyMoney[0]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x32, 0x10f, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeMyMoney[1]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x32, 0x120, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeMyMoney[2]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x32, 0x131, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeMyMoney[3]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x32, 0x142, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    if (PressedAction != -1) {
                        if (PressedAction == 0x143) {
                            SetRect(&rcA, 0x168, 0x140, 0x190, 0x168);
                            drawPartial(g_pMain14->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                         ScreenRects[CurrentScreen][0xf8 + 75]), one);
                        }

                        if (PressedAction == 0x144) {
                            ((EQ_Image*)(g_0x00795a44))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 76]), one);
                        }
                    }

                    if (TradeAcceptedSelf != 0) {
                        SetRect(&rcA, 0x168, 0x140, 0x190, 0x168);
                        drawPartial(g_pMain14->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][0xf8 + 75]), one);
                    }
                } else {
                    ((EQ_Image*)(g_0x00795a3c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 19]), one);

                    strcpy(numBuf, this->truncateTextToWidth(g_pEverQuest->trimName(g_pTradeTarget->Name), 0x5a, 0));  // 0x005c63c0; 0x00537d39; 0x00470e08
                    if (TradeAcceptedOther != 0)
                            g_pTextO->WriteTextHD(numBuf, 0xa, 0xf, 0xe, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        else
                            g_pTextO->WriteTextHD(numBuf, 0xa, 0xf, 0xd, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    strcpy(numBuf, this->truncateTextToWidth(g_pSelf->Name, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                    if (TradeAcceptedSelf != 0)
                            g_pTextO->WriteTextHD(numBuf, 0x73, 0xf, 0xe, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x73, 0xf, 0xd, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    e5 = (EQ_Equipment**)TradeTargetItems;
                    iC = 0;
                    cnt = 8;
                    do {
                        if (*e5 != 0) {
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 52][0] + 3,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 52][1] + 3,
                                    0x280, 0x1e0);
                            ((EQ_Image*)(g_0x0079541c[(*e5)->IconID]))->draw((tagRECT*)(&rcA), one);

                            if (IsStackable((EQ_Item*)(*e5))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 52][2] - 0x12,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 52][3] - 0xe,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 52][2],
                                        ScreenRects[CurrentScreen][0xf8 + iC + 52][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                             ((*e5)->StackCount - 1) / (*e5)->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][0xf8 + iC + 52][2] - 0xd,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 52][3] - 9,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                        iC++;
                        e5++;
                    } while (--cnt);

                    iC = 0;
                    e6 = (EQ_Equipment**)TradeMyItems;
                    cnt = 8;
                    do {
                        if (*e6 != 0) {
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 62][0] + 3,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 62][1] + 3,
                                    0x280, 0x1e0);
                            ((EQ_Image*)(g_0x0079541c[(*e6)->IconID]))->draw((tagRECT*)(&rcA), one);

                            if (IsStackable((EQ_Item*)(*e6))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 62][2] - 0x12,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 62][3] - 0xe,
                                        ScreenRects[CurrentScreen][0xf8 + iC + 62][2],
                                        ScreenRects[CurrentScreen][0xf8 + iC + 62][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                             ((*e6)->StackCount - 1) / (*e6)->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][0xf8 + iC + 62][2] - 0xd,
                                    ScreenRects[CurrentScreen][0xf8 + iC + 62][3] - 9,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                        iC++;
                        e6++;
                    } while (--cnt);

                    sprintf(numBuf, "%d", TradeTargetMoney[0]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x2d, 0xf6, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeTargetMoney[1]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x2d, 0x107, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeTargetMoney[2]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x2d, 0x118, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeTargetMoney[3]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x2d, 0x129, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    sprintf(numBuf, "%d", TradeMyMoney[0]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x78, 0xf6, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeMyMoney[1]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x78, 0x107, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeMyMoney[2]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x78, 0x118, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c
                    sprintf(numBuf, "%d", TradeMyMoney[3]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x78, 0x129, 7, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                    if (PressedAction != -1) {
                        if (PressedAction == 0x143) {
                            ((EQ_Image*)(g_0x00795a40))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 75]), one);
                        }

                        if (PressedAction == 0x144) {
                            ((EQ_Image*)(g_0x00795a44))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 76]), one);
                        }
                    }

                    if (TradeAcceptedSelf != 0) {
                        ((EQ_Image*)(g_0x00795a40))->draw((tagRECT*)(ScreenRects[CurrentScreen][0xf8 + 75]), one);
                    }
                }
            } else if (BankOpen != 0) {
                SetRect(&rcA, 0x79, 0, 0xf0, 0x1e0);
                drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][0x4f + 105]), one);

                if (HouseBankOpen != 0) {
                    strcpy(numBuf, "House Chest");  // 0x005c63c0; 0x00600ca4
                } else {
                    strcpy(numBuf, this->truncateTextToWidth(g_pEverQuest->trimName(g_pBanker->Name), 0x5a, 0));  // 0x005c63c0; 0x00537d39; 0x00470e08
                }
                g_pTextO->WriteTextHD(numBuf, 0xa, 0xf, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

                if (HouseBankOpen != 0) {
                    e7 = (EQ_Equipment**)HouseBankItems;
                    iC = 0;
                    cnt = 8;
                    do {
                        if (*e7 != 0) {
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0x4f + iC + 91][0] + 3,
                                    ScreenRects[CurrentScreen][0x4f + iC + 91][1] + 3,
                                    0x280, 0x1e0);
                            ((EQ_Image*)(g_0x0079541c[(*e7)->IconID]))->draw((tagRECT*)(&rcA), one);

                            if (IsStackable((EQ_Item*)(*e7))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + iC + 91][2] - 0x12,
                                        ScreenRects[CurrentScreen][0x4f + iC + 91][3] - 0xe,
                                        ScreenRects[CurrentScreen][0x4f + iC + 91][2],
                                        ScreenRects[CurrentScreen][0x4f + iC + 91][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                             ((*e7)->StackCount - 1) / (*e7)->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][0x4f + iC + 91][2] - 0xd,
                                    ScreenRects[CurrentScreen][0x4f + iC + 91][3] - 9,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                        iC++;
                        e7++;
                    } while (--cnt);
                } else {
                    j = 0;
                    cnt = 8;
                    do {
                        if ((EQ_Equipment*)g_pCharInfo->InventoryBankItem[j] != 0) {
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][0x4f + j + 91][0] + 3,
                                    ScreenRects[CurrentScreen][0x4f + j + 91][1] + 3,
                                    0x280, 0x1e0);
                            ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->InventoryBankItem[j])->IconID]))->draw((tagRECT*)(&rcA), one);

                            if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->InventoryBankItem[j]))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][0x4f + j + 91][2] - 0x12,
                                        ScreenRects[CurrentScreen][0x4f + j + 91][3] - 0xe,
                                        ScreenRects[CurrentScreen][0x4f + j + 91][2],
                                        ScreenRects[CurrentScreen][0x4f + j + 91][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                             (((EQ_Equipment*)g_pCharInfo->InventoryBankItem[j])->StackCount - 1)
                                                 / ((EQ_Equipment*)g_pCharInfo->InventoryBankItem[j])->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][0x4f + j + 91][2] - 0xd,
                                    ScreenRects[CurrentScreen][0x4f + j + 91][3] - 9,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                        j++;
                    } while (--cnt);
                }

                if (HouseBankOpen != 0) {
                    sprintf(numBuf, "%d", HouseBankMoney[0]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0x4f + 101][0] + 0x28,
                        ScreenRects[CurrentScreen][0x4f + 101][1] + 5,
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d", HouseBankMoney[1]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0x4f + 102][0] + 0x28,
                        ScreenRects[CurrentScreen][0x4f + 102][1] + 5,
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d", HouseBankMoney[2]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0x4f + 103][0] + 0x28,
                        ScreenRects[CurrentScreen][0x4f + 103][1] + 5,
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d", HouseBankMoney[3]);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0x4f + 104][0] + 0x28,
                        ScreenRects[CurrentScreen][0x4f + 104][1] + 5,
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                } else {
                    sprintf(numBuf, "%d", g_pCharInfo->BankPlatinum);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0x4f + 101][0] + 0x28,
                        ScreenRects[CurrentScreen][0x4f + 101][1] + 5,
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d", g_pCharInfo->BankGold);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0x4f + 102][0] + 0x28,
                        ScreenRects[CurrentScreen][0x4f + 102][1] + 5,
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d", g_pCharInfo->BankSilver);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0x4f + 103][0] + 0x28,
                        ScreenRects[CurrentScreen][0x4f + 103][1] + 5,
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                    sprintf(numBuf, "%d", g_pCharInfo->BankCopper);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][0x4f + 104][0] + 0x28,
                        ScreenRects[CurrentScreen][0x4f + 104][1] + 5,
                        0xa, g_FontArial14, one);   // 0x0063d3b0
                }
            } else {
                if (InspectActive != 0) {
                    SetRect(&rcA, 0x1de, 0, 0x257, 0x1e0);
                    SetRect(&rcB, 0x207, 0, 0x280, 0x1e0);
                    drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173

                    if (InspectTarget != 0) {
                        strcpy(numBuf, this->truncateTextToWidth(g_pEverQuest->trimName(InspectTarget->Name), 0x5a, 0));  // 0x005c63c0; 0x00537d39; 0x00470e08
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][0x163 + 2][0] + 5,
                            ScreenRects[CurrentScreen][0x163 + 2][1],
                            0xa, g_FontArial14, one);   // 0x0063d3b0
                    }

                    displayUserText(); // 0x00484eee
                }
                if (RectUnderCursor[CurrentScreen][0xc8 + 177] != 0) {
                    clx = g_pDragItem->PreviousRect[0];
                    cly = g_pDragItem->PreviousRect[1];

                    clj = clx - ScreenRects[CurrentScreen][0x163 + 22][0];
                    if (clj < 0) {
                        clj = 0;
                        clx = ScreenRects[CurrentScreen][0x163 + 22][0];
                    }

                    clw = g_pDragItem->PreviousRect[2] - ScreenRects[CurrentScreen][0x163 + 22][0];
                    if (clw > ScreenRects[CurrentScreen][0x163 + 22][2]
                            - ScreenRects[CurrentScreen][0x163 + 22][0])
                        clw = ScreenRects[CurrentScreen][0x163 + 22][2]
                            - ScreenRects[CurrentScreen][0x163 + 22][0];

                    ck = cly - ScreenRects[CurrentScreen][0x163 + 22][1];
                    if (ck < 0) {
                        ck = 0;
                        cly = ScreenRects[CurrentScreen][0x163 + 22][1];
                    }

                    clh = g_pDragItem->PreviousRect[3] - ScreenRects[CurrentScreen][0x163 + 22][1];
                    if (clh > ScreenRects[CurrentScreen][0x163 + 22][3]
                            - ScreenRects[CurrentScreen][0x163 + 22][1])
                        clh = ScreenRects[CurrentScreen][0x163 + 22][3]
                            - ScreenRects[CurrentScreen][0x163 + 22][1];

                    clj = clj + g_0x00795830->field_4.left;
                    if (clj > g_0x00795830->field_4.right)
                        clj = g_0x00795830->field_4.right;

                    clw = clw + g_0x00795830->field_4.left;
                    if (clw > g_0x00795830->field_4.right)
                        clw = g_0x00795830->field_4.right;

                    tx5 = g_0x00795830->field_4.top;
                    ck = ck + tx5;
                    if (ck > g_0x00795830->field_4.bottom)
                        ck = g_0x00795830->field_4.bottom;

                    clh = clh + tx5;
                    if (clh > g_0x00795830->field_4.bottom)
                        clh = g_0x00795830->field_4.bottom;

                    if (clw >= clj && clh >= ck) {
                        SetRect(&rcA, clj, ck, clw, clh);
                        SetRect(&rcB, clx, cly, clx + 1, cly + 1);
                        drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                    }
                }

                if (SkillsSubScreen == 0 && RectUnderCursor[CurrentScreen][0xc8 + 176] != 0) {
                    clx = g_pDragItem->PreviousRect[0];
                    cly = g_pDragItem->PreviousRect[1];

                    clj = clx - ScreenRects[CurrentScreen][0x163 + 21][0];
                    if (clj < 0) {
                        clj = 0;
                        clx = ScreenRects[CurrentScreen][0x163 + 21][0];
                    }

                    clw = g_pDragItem->PreviousRect[2] - ScreenRects[CurrentScreen][0x163 + 21][0];
                    if (clw > ScreenRects[CurrentScreen][0x163 + 21][2]
                            - ScreenRects[CurrentScreen][0x163 + 21][0])
                        clw = ScreenRects[CurrentScreen][0x163 + 21][2]
                            - ScreenRects[CurrentScreen][0x163 + 21][0];

                    ck = cly - ScreenRects[CurrentScreen][0x163 + 21][1];
                    if (ck < 0) {
                        ck = 0;
                        cly = ScreenRects[CurrentScreen][0x163 + 21][1];
                    }

                    clh = g_pDragItem->PreviousRect[3] - ScreenRects[CurrentScreen][0x163 + 21][1] + 2;
                    if (clh > ScreenRects[CurrentScreen][0x163 + 21][3]
                            - ScreenRects[CurrentScreen][0x163 + 21][1] + 2)
                        clh = ScreenRects[CurrentScreen][0x163 + 21][3]
                            - ScreenRects[CurrentScreen][0x163 + 21][1] + 2;

                    clj = clj + g_0x00795838->field_4.left;
                    if (clj > g_0x00795838->field_4.right)
                        clj = g_0x00795838->field_4.right;

                    clw = clw + g_0x00795838->field_4.left;
                    if (clw > g_0x00795838->field_4.right)
                        clw = g_0x00795838->field_4.right;

                    ck = ck + g_0x00795838->field_4.top;
                    if (ck > g_0x00795838->field_4.bottom)
                        ck = g_0x00795838->field_4.bottom;

                    clh = clh + g_0x00795838->field_4.top;
                    if (clh > g_0x00795838->field_4.bottom)
                        clh = g_0x00795838->field_4.bottom;

                    if (clw >= clj && clh >= ck) {
                        SetRect(&rcA, clj, ck, clw, clh);
                        SetRect(&rcB, clx, cly, clx + 1, cly + 1);
                        drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                    }
                }
            }
            }

            if (RectUnderCursor[CurrentScreen][0xc8 + 175] != 0 && InspectActive == 0) {
                clx = g_pDragItem->PreviousRect[0];
                cly = g_pDragItem->PreviousRect[1];

                clj = clx - ScreenRects[CurrentScreen][0x163 + 20][0];
                if (clj < 0) {
                    clj = 0;
                    clx = ScreenRects[CurrentScreen][0x163 + 20][0];
                }

                clw = g_pDragItem->PreviousRect[2] - ScreenRects[CurrentScreen][0x163 + 20][0];
                if (clw > ScreenRects[CurrentScreen][0x163 + 20][2]
                        - ScreenRects[CurrentScreen][0x163 + 20][0])
                    clw = ScreenRects[CurrentScreen][0x163 + 20][2]
                        - ScreenRects[CurrentScreen][0x163 + 20][0];

                ck = cly - ScreenRects[CurrentScreen][0x163 + 20][1];
                if (ck < 0) {
                    ck = 0;
                    cly = ScreenRects[CurrentScreen][0x163 + 20][1];
                }

                clh = g_pDragItem->PreviousRect[3] - ScreenRects[CurrentScreen][0x163 + 20][1];
                if (clh > ScreenRects[CurrentScreen][0x163 + 20][3]
                        - ScreenRects[CurrentScreen][0x163 + 20][1])
                    clh = ScreenRects[CurrentScreen][0x163 + 20][3]
                        - ScreenRects[CurrentScreen][0x163 + 20][1];

                clj = clj + g_0x00795834->field_4.left;
                if (clj > g_0x00795834->field_4.right)
                    clj = g_0x00795834->field_4.right;

                clw = clw + g_0x00795834->field_4.left;
                if (clw > g_0x00795834->field_4.right)
                    clw = g_0x00795834->field_4.right;

                tx6 = g_0x00795834->field_4.top;
                ck = ck + tx6;
                if (ck > g_0x00795834->field_4.bottom)
                    ck = g_0x00795834->field_4.bottom;

                clh = clh + tx6;
                if (clh > g_0x00795834->field_4.bottom)
                    clh = g_0x00795834->field_4.bottom;

                if (clw > clj && clh > ck) {
                    SetRect(&rcA, clj, ck, clw, clh);
                    SetRect(&rcB, clx, cly, clx + 1, cly + 1);
                    drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                }
            }

            if (InspectActive == 0 && PressedAction != 0x27) {
                if (RectUnderCursor[CurrentScreen][0x39 - 18] != 0
                    || RectDirty[CurrentScreen][0x1e + 9] != 0
                    || NeedsFullRedraw != 0) {
                    if (DetailedInventoryOpen != 0) {
                        SetRect(&rcA, 0x159, 0x17e, 0x1bd, 0x18f);
                        drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][39]), one);
                    } else {
                        SetRect(&rcA, 0x82, 8, 0xe6, 0x19);
                        drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][39]), one);
                    }
                }
            }

            if (InspectActive == 0 && PressedAction != 0x21) {
                if (RectUnderCursor[CurrentScreen][0x39 - 24] != 0
                    || ReleasedAction == 0x21
                    || NeedsFullRedraw != 0) {
                    SetRect(&rcA, 0x8e, 0xe8, 0xdd, 0xfb);
                    drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][33]), one);
                }
            }

            if ((RectUnderCursor[CurrentScreen][0xc8 + 38] != 0
                 || RectDirty[CurrentScreen][0xc8 + 38] != 0)
                && g_pTextIO != 0) {
                RectDirty[CurrentScreen][0xc8 + 38] = 0;
                g_pTextIO->NeedsRedraw = one;
            }

            if (PressedAction >= 0)
            switch (PressedAction) {
            case 0x1e:
                if (SkillsSubScreen == 0 && MerchantOpen == 0 && LootOpen == 0
                    && TradeOpen == 0 && BankOpen == 0) {
                    ((EQ_Image*)(g_0x00795840))->draw((tagRECT*)(ScreenRects[CurrentScreen][30]), one);
                }
                break;
            case 0x1f:
                if (SkillsSubScreen != 0 && MerchantOpen == 0 && LootOpen == 0
                    && TradeOpen == 0 && BankOpen == 0) {
                    ((EQ_Image*)(g_0x00795844))->draw((tagRECT*)(ScreenRects[CurrentScreen][31]), one);
                }
                break;
            case 0x21:
                ((EQ_Image*)(g_0x0079584c))->draw((tagRECT*)(ScreenRects[CurrentScreen][33]), one);
                break;
            case 0x22:
                ((EQ_Image*)(g_0x00795928))->draw((tagRECT*)(ScreenRects[CurrentScreen][34]), one);
                break;
            case 0x27:
                SetRect(&rcA, 0x159, 0x17e, 0x1bd, 0x18f);
                drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][39]), one);
                break;
            }

            if (ReleasedAction != -1) {
                if (RectUnderCursor[CurrentScreen][0x39 - 27] != 0 || ReleasedAction == 0x1e) {
                    if (SkillsSubScreen != 0) {
                        if (MerchantOpen == 0 && LootOpen == 0
                            && TradeOpen == 0 && BankOpen == 0) {
                            ((EQ_Image*)(g_0x00795840))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][30]), one);
                        }
                    } else {
                        if (MerchantOpen == 0 && LootOpen == 0
                            && TradeOpen == 0 && BankOpen == 0) {
                            SetRect(&rcA, 0xa, 0xc, 0x39, 0x1f);
                            drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                         ScreenRects[CurrentScreen][30]), one);
                        }
                    }
                }

                if (RectUnderCursor[CurrentScreen][0x39 - 26] != 0 || ReleasedAction == 0x1f) {
                    if (SkillsSubScreen != 0) {
                        if (MerchantOpen == 0 && LootOpen == 0
                            && TradeOpen == 0 && BankOpen == 0) {
                            SetRect(&rcA, 0x3e, 0xc, 0x6c, 0x1f);
                            drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                         ScreenRects[CurrentScreen][31]), one);
                        }
                    } else {
                        if (MerchantOpen == 0 && LootOpen == 0
                            && TradeOpen == 0 && BankOpen == 0) {
                            ((EQ_Image*)(g_0x00795844))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][31]), one);
                        }
                    }
                }

                if (RectUnderCursor[CurrentScreen][0x39 - 23] != 0 || ReleasedAction == 0x22) {
                    SetRect(&rcA, 0x9d, 0x1c3, 0xcc, 0x1d5);
                    drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][34]), one);
                }
            }

            if (MerchantOpen == 0 && LootOpen == 0 && TradeOpen == 0
                && BankOpen == 0) {
                if (SkillsSubScreen != 0) {
                    if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0x39 - 27] != 0
                        || RectDirty[CurrentScreen][0x1e] != 0) {
                        ((EQ_Image*)(g_0x00795840))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][30]), one);
                        RectDirty[CurrentScreen][0x1e] = 0;
                    }

                    if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0x39 - 15] != 0
                        || List0ScrollDragging != 0) {
                        ((EQ_Image*)(g_0x007957a8))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][42]), one);
                    }

                    if (PressedAction == 0x28) {
                        ((EQ_Image*)(g_0x007957a0))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][40]), one);
                    }

                    if (PressedAction == 0x29) {
                        ((EQ_Image*)(g_0x007957a4))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][41]), one);
                    }

                    if (ReleasedAction == 0x28) {
                        drawPartial(g_pMain3->OverlayHandle, (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][40]),
                                     (int)(ScreenRects[CurrentScreen][40]), one);
                    }

                    if (ReleasedAction == 0x29) {
                        drawPartial(g_pMain3->OverlayHandle, (int)(// 0x0046a173
                                     ScreenRects[CurrentScreen][41]),
                                     (int)(ScreenRects[CurrentScreen][41]), one);
                    }

                    drawSkills(); // 0x004800f5
                } else {
                    short offense, encumb, maxHP, defense;
                    int sum1, sum3;
                    offense = CalcOffense(); // 0x00471236
                    sk = g_pCharInfo->cur_encumbrance(); // 0x004bbb78
                    strThunk2 = (g_pCharInfo->*us.m)();
                    encumb = g_pCharInfo->Cur_HP(0); // 0x004b912f
                    maxHP = g_pCharInfo->Max_HP(0); // 0x004b92ec
                    defense = CalcDefense(); // 0x004712bc
                    stv.sta = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Sta)();   // 0x004bb127 (re-typed: the caller's short result kept)
                    stv.str = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Str)();   // 0x004bafcb (re-typed: the caller's short result kept)
                    stv.agi = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Agi)();   // 0x004bb5d8 (re-typed: the caller's short result kept)
                    stv.dex = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Dex)();   // 0x004bb34e (re-typed: the caller's short result kept)
                    stv.intel = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Int)();   // 0x004bb484 (re-typed: the caller's short result kept)
                    stv.cha = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Cha)();   // 0x004bb255 (re-typed: the caller's short result kept)
                    stv.wis = (g_pCharInfo->*(short (EQ_Character::*)())&EQ_Character::Wis)();   // 0x004bb726 (re-typed: the caller's short result kept)
                    stv.svPoison = g_pCharInfo->save_poison(g_pCharInfo->Level); // 0x004bae34
                    stv.svMagic = g_pCharInfo->save_magic(g_pCharInfo->Level); // 0x004ba710
                    stv.svDisease = g_pCharInfo->save_disease(g_pCharInfo->Level); // 0x004bac4f
                    stv.svFire = g_pCharInfo->save_fire(g_pCharInfo->Level); // 0x004ba8c1
                    stv.svCold = g_pCharInfo->save_cold(g_pCharInfo->Level); // 0x004baa95

                    if (DrawnLevel == 0) {
                        DrawnLevel = g_pCharInfo->Level;
                        DrawnCurrentHp = encumb;
                        DrawnMaxHp = maxHP;
                        DrawnDefense = defense;
                        DrawnOffense = offense;
                        DrawnSta = stv.sta;
                        DrawnStr = stv.str;
                        DrawnAgi = stv.agi;
                        DrawnDex = stv.dex;
                        DrawnInt = stv.intel;
                        DrawnCha = stv.cha;
                        DrawnWis = stv.wis;
                        DrawnSavePoison = stv.svPoison;
                        DrawnSaveMagic = stv.svMagic;
                        DrawnSaveDisease = stv.svDisease;
                        DrawnSaveFire = stv.svFire;
                        DrawnSaveCold = stv.svCold;
                        DrawnEncumbrance = sk;
                        DrawnStrThunk = strThunk2;
                    }

                    if (DrawnLevel != g_pCharInfo->Level) {
                        NeedsRedraw = one;
                    }
                    if (DrawnCurrentHp != encumb) {
                        NeedsRedraw = one;
                    }
                    if (DrawnMaxHp != maxHP) {
                        NeedsRedraw = one;
                    }
                    if (DrawnDefense != defense) {
                        NeedsRedraw = one;
                    }
                    if (DrawnOffense != offense) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSta != stv.sta) {
                        NeedsRedraw = one;
                    }
                    if (DrawnStr != stv.str) {
                        NeedsRedraw = one;
                    }
                    if (DrawnAgi != stv.agi) {
                        NeedsRedraw = one;
                    }
                    if (DrawnDex != stv.dex) {
                        NeedsRedraw = one;
                    }
                    if (DrawnInt != stv.intel) {
                        NeedsRedraw = one;
                    }
                    if (DrawnCha != stv.cha) {
                        NeedsRedraw = one;
                    }
                    if (DrawnWis != stv.wis) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSavePoison != stv.svPoison) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSaveMagic != stv.svMagic) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSaveDisease != stv.svDisease) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSaveFire != stv.svFire) {
                        NeedsRedraw = one;
                    }
                    if (DrawnSaveCold != stv.svCold) {
                        NeedsRedraw = one;
                    }
                    if (DrawnEncumbrance != sk) {
                        NeedsRedraw = one;
                    }
                    if (DrawnStrThunk != strThunk2) {
                        NeedsRedraw = one;
                    }

                    DrawnLevel = g_pCharInfo->Level;
                    DrawnCurrentHp = encumb;
                    DrawnMaxHp = maxHP;
                    DrawnDefense = defense;
                    DrawnOffense = offense;
                    DrawnSta = stv.sta;
                    DrawnStr = stv.str;
                    DrawnAgi = stv.agi;
                    DrawnDex = stv.dex;
                    DrawnInt = stv.intel;
                    DrawnCha = stv.cha;
                    DrawnWis = stv.wis;
                    DrawnSavePoison = stv.svPoison;
                    DrawnSaveMagic = stv.svMagic;
                    DrawnSaveDisease = stv.svDisease;
                    DrawnSaveFire = stv.svFire;
                    DrawnSaveCold = stv.svCold;
                    DrawnEncumbrance = sk;
                    DrawnStrThunk = strThunk2;

                    if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0x39 - 26] != 0
                        || RectDirty[CurrentScreen][0x1e + 1] != 0) {
                        ((EQ_Image*)(g_0x00795844))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][31]), one);
                        RectDirty[CurrentScreen][0x1e + 1] = 0;
                    }

                    if (NeedsFullRedraw == 0 && RectUnderCursor[CurrentScreen][0xc8 + 176] == 0
                        && RectDirty[CurrentScreen][0xc8 + 176] == 0) {
                        goto LAB_d3done;
                    }
                    RectDirty[CurrentScreen][0xc8 + 176] = 0;

                        if (g_pCharInfo->Deity == DEITY_MNPC) {
                            strcpy(numBuf, this->truncateTextToWidth(  // 0x005c63c0; 0x00470e08
                                g_pEverQuest->trimName(g_pCharInfo->Name), 0x4b, 0)); // 0x00537d39
                        } else {
                            sprintf(numBuf, g_0x005fc66c, g_pCharInfo->Name);  // 0x005c5f6c
                        }

                        g_pTextO->WriteTextHD(numBuf, 0xf, 0x29, 7, // 0x0049bf8c
                                                   g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", g_pCharInfo->Level);  // 0x005c5f6c; 0x005fb348
                        g_pTextO->WriteTextHD(numBuf, 0x3c, 0x43, 7, // 0x0049bf8c
                                                   g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD( // 0x0049bf8c
                            g_pEverQuest->GetClassDesc(g_pCharInfo->Class), // 0x0052d5f1
                            0x17, 0x52, 7, g_FontArial14, one);   // 0x0063d3b0

                        g_pTextO->WriteTextHD( // 0x0049bf8c
                            g_pEverQuest->GetDeityDesc(g_pCharInfo->Deity), // 0x0052ea51
                            0x17, 0x61, 7, g_FontArial14, one);   // 0x0063d3b0

                        sum3 = g_pCharInfo->TotalSpellAffects(0x45, one, 0) // 0x004c6b6d
                             + g_pCharInfo->TotalSpellAffects(0, one, 0); // 0x004c6b6d
                        sum1 = g_pCharInfo->TotalSpellAffects(0x37, one, 0) // 0x004c6b6d
                             + g_pCharInfo->TotalSpellAffects(one, one, 0); // 0x004c6b6d
                        stv.sum2 = g_pCharInfo->TotalSpellAffects(2, one, 0); // 0x004c6b6d

                        sprintf(numBuf, "%d/%d", encumb, maxHP);  // 0x005c5f6c; 0x005fb34c
                        colour = 7;
                        if (sum3 > 0) colour = 0xe;
                        else if (sum3 < 0) colour = 0xd;
                        g_pTextO->WriteTextHD(numBuf, 0x32, 0x70, // 0x0049bf8c
                            colour,
                            g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d/1000", defense);  // 0x005c5f6c; 0x00600c80
                        colour = 7;
                        if (sum1 > 0) colour = 0xe;
                        else if (sum1 < 0) colour = 0xd;
                        g_pTextO->WriteTextHD(numBuf, 0x32, 0x7b, // 0x0049bf8c
                            colour,
                            g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d/1000", offense);  // 0x005c5f6c; 0x00600c80
                        colour = 7;
                        if (stv.sum2 > 0) colour = 0xe;
                        else if (stv.sum2 < 0) colour = 0xd;
                        g_pTextO->WriteTextHD(numBuf, 0x32, 0x86, // 0x0049bf8c
                            colour,
                            g_FontArial14, one);   // 0x0063d3b0

                        doLevelGuage((int)g_pCharInfo->Experience); // 0x00484c35

                        sprintf(numBuf, "%d", stv.str);  // 0x005c5f6c; 0x005fb348
                        if (stv.str > g_pCharInfo->BaseSTR)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xe6, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.str < g_pCharInfo->BaseSTR)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xe6, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xe6, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.sta);  // 0x005c5f6c; 0x005fb348
                        if (stv.sta > g_pCharInfo->BaseSTA)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xf1, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.sta < g_pCharInfo->BaseSTA)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xf1, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xf1, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.agi);  // 0x005c5f6c; 0x005fb348
                        if (stv.agi > g_pCharInfo->BaseAGI)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xfc, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.agi < g_pCharInfo->BaseAGI)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xfc, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0xfc, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.dex);  // 0x005c5f6c; 0x005fb348
                        if (stv.dex > g_pCharInfo->BaseDEX)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x107, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.dex < g_pCharInfo->BaseDEX)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x107, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x107, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.wis);  // 0x005c5f6c; 0x005fb348
                        if (stv.wis > g_pCharInfo->BaseWIS)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x112, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.wis < g_pCharInfo->BaseWIS)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x112, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x112, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.intel);  // 0x005c5f6c; 0x005fb348
                        if (stv.intel > g_pCharInfo->BaseINT)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x11d, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.intel < g_pCharInfo->BaseINT)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x11d, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x11d, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.cha);  // 0x005c5f6c; 0x005fb348
                        if (stv.cha > g_pCharInfo->BaseCHA)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x128, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.cha < g_pCharInfo->BaseCHA)
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x128, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x46, 0x128, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.svPoison);  // 0x005c5f6c; 0x005fb348
                        if (stv.svPoison > g_pCharInfo->basesave_poison()) // 0x004badff
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x15a, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svPoison < g_pCharInfo->basesave_poison()) // 0x004badff
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x15a, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x15a, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.svMagic);  // 0x005c5f6c; 0x005fb348
                        if (stv.svMagic > g_pCharInfo->basesave_magic()) // 0x004ba6d7
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x165, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svMagic < g_pCharInfo->basesave_magic()) // 0x004ba6d7
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x165, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x165, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.svDisease);  // 0x005c5f6c; 0x005fb348
                        if (stv.svDisease > g_pCharInfo->basesave_disease()) // 0x004bac17
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x170, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svDisease < g_pCharInfo->basesave_disease()) // 0x004bac17
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x170, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x170, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.svFire);  // 0x005c5f6c; 0x005fb348
                        if (stv.svFire > g_pCharInfo->basesave_fire()) // 0x004ba884
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x17b, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svFire < g_pCharInfo->basesave_fire()) // 0x004ba884
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x17b, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x17b, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d", stv.svCold);  // 0x005c5f6c; 0x005fb348
                        if (stv.svCold > g_pCharInfo->basesave_cold()) // 0x004baa58
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x186, 0xe, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else if (stv.svCold < g_pCharInfo->basesave_cold()) // 0x004baa58
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x186, 0xd, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x55, 0x186, 7, // 0x0049bf8c
                                g_FontArial14, one);   // 0x0063d3b0

                        sprintf(numBuf, "%d/%d", sk, strThunk2);  // 0x005c5f6c; 0x005fb34c
                        if (sk > strThunk2)
                            g_pTextO->WriteTextHD(numBuf, 0x2d, 0x1ba, // 0x0049bf8c
                                0xd, g_FontArial14, one);   // 0x0063d3b0
                        else
                            g_pTextO->WriteTextHD(numBuf, 0x2d, 0x1ba, // 0x0049bf8c
                                7, g_FontArial14, one);   // 0x0063d3b0
LAB_d3done:;
                }
            }

            if (InspectActive == 0) {
                ig = 0x16;
                j = 0;
                cnt = 8;
                do {
                    if (RectDirty[CurrentScreen][0xc8 + ig - 200] != 0
                        || RectUnderCursor[CurrentScreen][0xc8 + ig - 200] != 0
                        || NeedsFullRedraw != 0) {
                        RectDirty[CurrentScreen][0xc8 + ig - 200] = 0;

                        if ((EQ_Equipment*)g_pCharInfo->Inventory[j + 22] != 0) {
                            if (((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->IconID >= 0x1f4
                                && ((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->IconID <= 0xbba) {
                                ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][ig]), one);
                            } else {
                                ((EQ_Image*)(g_0x00795f98))->draw(
                                    (tagRECT*)(ScreenRects[CurrentScreen][ig]), one);
                            }

                            if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[j + 22]))) {   // 0x004f0bd4
                                SetRect(&rcA,
                                        ScreenRects[CurrentScreen][ig][2] - 0xf,
                                        ScreenRects[CurrentScreen][ig][3] - 0xb,
                                        ScreenRects[CurrentScreen][ig][2],
                                        ScreenRects[CurrentScreen][ig][3]);
                                ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                                sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                    (((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->StackCount - 1)
                                        / ((EQ_Equipment*)g_pCharInfo->Inventory[j + 22])->MaxCharges + 1);
                                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][ig][2] - 0xa,
                                    ScreenRects[CurrentScreen][ig][3] - 6,
                                    0xa, g_FontArial10, one);   // 0x0063d3a8
                            }
                        }
                    }
                    ig++;
                    j++;
                } while (--cnt);
            }

            if (MerchantOpen != 0 && LootOpen == 0 && SelectedItem != 0) {
                tx4 = 0x16;
                j = 0;
                cnt = 8;
                do {
                    if (*SelectedItem != 0
                        && *SelectedItem == (EQ_Equipment*)g_pCharInfo->Inventory[j + 22]) {
                        if (FrameFlip == 0) {
                            ItemBlink ^= one;
                        }

                        if (ItemBlink != 0) {
                            SetRect(&rcA, 0x167, 0x8a, 0x196, 0xb9);
                        } else {
                            SetRect(&rcA, 0x167, 0xb9, 0x196, 0xe8);
                        }

                        SetRect(&rcB,
                                ScreenRects[CurrentScreen][tx4][0] - 3,
                                ScreenRects[CurrentScreen][tx4][1] - 3,
                                0x280, 0x1e0);
                        drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                    }
                    tx4++;
                    j++;
                } while (--cnt);
            }

            if (InspectActive != 0) {
                ((EQ_Image*)(g_0x00795918))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 23]), one);
                ((EQ_Image*)(g_0x0079591c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 24]), one);
                ((EQ_Image*)(g_0x00795920))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 25]), one);
                ((EQ_Image*)(g_0x00795924))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 26]), one);

                i = one;

                cnt = 0x15;
                do {
                    if (InspectItemIcons[i] >= 0x1f4) {
                        ((EQ_Image*)(g_0x0079541c[InspectItemIcons[i]]))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][i]), one);
                    }
                    i++;

                } while (--cnt);
                break;
            }

            if (DetailedInventoryOpen != 0) {
                ((EQ_Image*)(g_0x00795918))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 23]), one);

                i4 = one;
                jd5 = 0;
                cnt = 5;
                do {
                    EQ_Equipment* ent = (EQ_Equipment*)g_pCharInfo->Inventory[jd5 + 1];
                    if (ent != 0) {
                        ((EQ_Image*)(g_0x0079541c[ent->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][i4]), one);
                    }
                    i4++;
                    jd5++;
                } while (--cnt);

                ((EQ_Image*)(g_0x0079591c))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 24]), one);

                if ((EQ_Equipment*)g_pCharInfo->Inventory[7] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[7])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][7]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[9] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[9])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][9]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[10] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[10])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][10]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[12] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[12])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][12]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[15] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[15])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][15]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[16] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[16])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][16]), one);
                }

                ((EQ_Image*)(g_0x00795920))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 25]), one);

                if ((EQ_Equipment*)g_pCharInfo->Inventory[6] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[6])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][6]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[8] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[8])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][8]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[17] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[17])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][17]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[18] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[18])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][18]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[19] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[19])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][19]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[20] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[20])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][20]), one);
                }

                ((EQ_Image*)(g_0x00795924))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 26]), one);

                if ((EQ_Equipment*)g_pCharInfo->Inventory[13] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[13])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][13]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[14] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[14])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][14]), one);
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[11] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[11])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][11]), one);

                    if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[11]))) {   // 0x004f0bd4
                        SetRect(&rcA,
                                ScreenRects[CurrentScreen][11][2] - 0xf,
                                ScreenRects[CurrentScreen][11][3] - 0xb,
                                ScreenRects[CurrentScreen][11][2],
                                ScreenRects[CurrentScreen][11][3]);
                        ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                        sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                            (((EQ_Equipment*)g_pCharInfo->Inventory[11])->StackCount - 1)
                                / ((EQ_Equipment*)g_pCharInfo->Inventory[11])->MaxCharges + 1);
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][11][2] - 0xa,
                            ScreenRects[CurrentScreen][11][3] - 6,
                            0xa, g_FontArial10, one);   // 0x0063d3a8
                    }
                }

                if ((EQ_Equipment*)g_pCharInfo->Inventory[21] != 0) {
                    ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[21])->IconID]))->draw((tagRECT*)(ScreenRects[CurrentScreen][21]), one);

                    if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[21]))) {   // 0x004f0bd4
                        SetRect(&rcA,
                                ScreenRects[CurrentScreen][21][2] - 0xf,
                                ScreenRects[CurrentScreen][21][3] - 0xb,
                                ScreenRects[CurrentScreen][21][2],
                                ScreenRects[CurrentScreen][21][3]);
                        ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                        sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                            (((EQ_Equipment*)g_pCharInfo->Inventory[21])->StackCount - 1)
                                / ((EQ_Equipment*)g_pCharInfo->Inventory[21])->MaxCharges + 1);
                        g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                            ScreenRects[CurrentScreen][21][2] - 0xa,
                            ScreenRects[CurrentScreen][21][3] - 6,
                            0xa, g_FontArial10, one);   // 0x0063d3a8
                    }
                }

                SetRect(&rcA, 0xbc, 0x188, 0x1ea, 0x1c4);
                drawPartial(g_pTextIO->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][102]), one);

                sprintf(numBuf, "%d", g_pCharInfo->Platinum);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][35][0] + 0xa,
                    ScreenRects[CurrentScreen][35][1] + 0x14,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                sprintf(numBuf, "%d", g_pCharInfo->Gold);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][36][0] + 0xa,
                    ScreenRects[CurrentScreen][36][1] + 0x14,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                sprintf(numBuf, "%d", g_pCharInfo->Silver);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][37][0] + 0xa,
                    ScreenRects[CurrentScreen][37][1] + 0x14,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                sprintf(numBuf, "%d", g_pCharInfo->Copper);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][38][0] + 0xa,
                    ScreenRects[CurrentScreen][38][1] + 0x14,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                if (MerchantOpen != 0 && SelectedItem != 0) {
                    i = one;
                    j = 0;
                    cnt = 0x15;
                    do {
                        if (*SelectedItem != 0
                            && *SelectedItem == (EQ_Equipment*)g_pCharInfo->Inventory[j + 1]) {
                            if (FrameFlip == 0) {
                                ItemBlink ^= one;
                            }

                            if (ItemBlink != 0) {
                                SetRect(&rcA, 0x167, 0x8a, 0x196, 0xb9);
                            } else {
                                SetRect(&rcA, 0x167, 0xb9, 0x196, 0xe8);
                            }

                            SetRect(&rcB,
                                    ScreenRects[CurrentScreen][i][0] - 3,
                                    ScreenRects[CurrentScreen][i][1] - 3,
                                    0x280, 0x1e0);
                            drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                        }
                        i++;
                        j++;
                    } while (--cnt);
                }
            }
            break;

        case 5:
            strcpy(nameBuf, "main draw 12");  // 0x005c63c0; 0x006002d4
            ((EQ_Image*)(g_0x00795978))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 28]), one);

            if (NeedsFullRedraw != 0) {
                ((EQ_Image*)(g_0x007959ac))->draw((tagRECT*)(ScreenRects[CurrentScreen][0x163 + 31]), one);
            } else if (RectUnderCursor[CurrentScreen][0xc8 + 186] != 0
                       || RectDirty[CurrentScreen][0xc8 + 186] != 0) {
                RectDirty[CurrentScreen][0xc8 + 186] = 0;

                cly = g_pDragItem->PreviousRect[1];
                clx = g_pDragItem->PreviousRect[0];

                clj = clx - ScreenRects[CurrentScreen][0x163 + 31][0];
                if (clj < 0) {
                    clj = 0;
                    clx = ScreenRects[CurrentScreen][0x163 + 31][0];
                }

                clw = g_pDragItem->PreviousRect[2]
                    - ScreenRects[CurrentScreen][0x163 + 31][0] + 1;
                if (clw > ScreenRects[CurrentScreen][0x163 + 31][2]
                        - ScreenRects[CurrentScreen][0x163 + 31][0])
                    clw = ScreenRects[CurrentScreen][0x163 + 31][2]
                        - ScreenRects[CurrentScreen][0x163 + 31][0];

                ck = cly - ScreenRects[CurrentScreen][0x163 + 31][1];
                if (ck < 0) {
                    ck = 0;
                    cly = ScreenRects[CurrentScreen][0x163 + 31][1];
                }

                clh = g_pDragItem->PreviousRect[3]
                    - ScreenRects[CurrentScreen][0x163 + 31][1] + 1;
                if (clh > ScreenRects[CurrentScreen][0x163 + 31][3]
                        - ScreenRects[CurrentScreen][0x163 + 31][1])
                    clh = ScreenRects[CurrentScreen][0x163 + 31][3]
                        - ScreenRects[CurrentScreen][0x163 + 31][1];

                clj = clj + g_0x007959ac->field_4.left;
                if (clj > g_0x007959ac->field_4.right)
                    clj = g_0x007959ac->field_4.right;

                clw = clw + g_0x007959ac->field_4.left;
                if (clw > g_0x007959ac->field_4.right)
                    clw = g_0x007959ac->field_4.right;

                ck = ck + g_0x007959ac->field_4.top;
                if (ck > g_0x007959ac->field_4.bottom)
                    ck = g_0x007959ac->field_4.bottom;

                clh = clh + g_0x007959ac->field_4.top;
                if (clh > g_0x007959ac->field_4.bottom)
                    clh = g_0x007959ac->field_4.bottom;

                if (clw > clj && clh > ck) {
                    SetRect(&rcA, clj, ck, clw, clh);
                    SetRect(&rcB, clx, cly, clx + 1, cly + 1);
                    drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                }
            }

            if (PressedAction >= 0)
            switch (PressedAction) {
            case 0x35:
                SetRect(&rcA, 0, 0x154, 0x20, 0x173);
                drawPartial(g_pMain15->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][53]), one);
                break;
            case 0x36:
                SetRect(&rcA, 0x20, 0x154, 0x41, 0x173);
                drawPartial(g_pMain15->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][54]), one);
                break;
            case 0x38:
                ((EQ_Image*)(g_0x00795928))->draw((tagRECT*)(ScreenRects[CurrentScreen][56]), one);
                break;
            case 0x37:
                ((EQ_Image*)(g_0x00795980))->draw((tagRECT*)(ScreenRects[CurrentScreen][55]), one);
                break;
            }

            if (PressedAction != 0x38) {
                if (RectUnderCursor[CurrentScreen][0x39 - 1] != 0 || ReleasedAction == 0x38) {
                    SetRect(&rcA, 0x9d, 0x1c3, 0xcc, 0x1d5);
                    drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][56]), one);
                }
            }

            drawMemVial(); // 0x004712ef
            drawLearnVial(); // 0x00471517

            if (SpellbookTurnTime != 0) {
                v = g_pDisplay->GameTimeMs - SpellbookTurnTime;

                if (SpellbookTurnForward != 0) {
                    if (v < 0x64) {
                        ((EQ_Image*)(g_0x007959a0))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 36]), one);
                    } else if (v < 0xc8) {
                        ((EQ_Image*)(g_0x0079599c))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 35]), one);
                    } else if (v < 0x12c) {
                        ((EQ_Image*)(g_0x00795998))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 34]), one);
                    } else if (v < 0x190) {
                        ((EQ_Image*)(g_0x00795994))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 33]), one);
                    }
                } else {
                    if (v < 0x64) {
                        ((EQ_Image*)(g_0x00795994))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 33]), one);
                    } else if (v < 0xc8) {
                        ((EQ_Image*)(g_0x00795998))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 34]), one);
                    } else if (v < 0x12c) {
                        ((EQ_Image*)(g_0x0079599c))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 35]), one);
                    } else if (v < 0x190) {
                        ((EQ_Image*)(g_0x007959a0))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 36]), one);
                    }
                }

                if (v >= 0x190) {
                    SpellbookTurnTime = 0;

                    switch (SpellbookPage % 3) {
                    case 0:
                        ((EQ_Image*)(g_0x00795990))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 37]), one);
                        break;
                    case 1:
                        ((EQ_Image*)(g_0x007959a4))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 38]), one);
                        break;
                    case 2:
                        ((EQ_Image*)(g_0x007959a8))->draw(
                            (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 39]), one);
                        break;
                    }
                }
            } else {
                switch (SpellbookPage % 3) {
                case 0:
                    ((EQ_Image*)(g_0x00795990))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 37]), one);
                    break;
                case 1:
                    ((EQ_Image*)(g_0x007959a4))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 38]), one);
                    break;
                case 2:
                    ((EQ_Image*)(g_0x007959a8))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0x163 + 39]), one);
                    break;
                }

                n = 0;
                cly = 0;
                do {
                    SpellbookSlotIndex = SpellbookPage * 0xa + n;
                    if (SpellbookSlotIndex <= 0xfa) {
                        if (g_pCharInfo->SpellBook[SpellbookSlotIndex] != -1) {
                            gidx = g_pCharInfo->SpellBook[SpellbookSlotIndex];
                            if (gidx >= 0 && gidx < 0xfa0)
                                spell = g_pSpellManager->Spells[gidx];
                            else
                                spell = g_pSpellManager->DefaultSpell;
                            DrawImage((tagRECT*)(ScreenRects[CurrentScreen][cly + 43]), spell->BookIcon);

                            widx = 0;
                            cnt2w = 0;

                            gidx = g_pCharInfo->SpellBook[SpellbookSlotIndex];
                            if (gidx >= 0 && gidx < 0xfa0)
                                spell = g_pSpellManager->Spells[gidx];
                            else
                                spell = g_pSpellManager->DefaultSpell;
                            bnd = strlen(spell->Name);  // 0x005c69d0

                            gidx = g_pCharInfo->SpellBook[SpellbookSlotIndex];
                            if (gidx >= 0 && gidx < 0xfa0)
                                spell = g_pSpellManager->Spells[gidx];
                            else
                                spell = g_pSpellManager->DefaultSpell;
                            strcpy(wrapBuf, spell->Name);  // 0x005c63c0

                            wline = 0;

                            if ((short)bnd > 0 && (short)widx < (short)bnd) {
                            while (1) {
                                if ((short)bnd <= 0)
                                    break;

                                if (cnt2w > 0x3c) {
                                    wbrk = 0;
                                    wpos = widx;
                                    wp = (short)wpos;
                                    while (wp > (short)widx - 0xf) {
                                        if ((short)wbrk == 0 && wrapBuf[wp] == ' ')
                                            wbrk = wpos + 1;
                                        wpos--;
                                        wp = (short)wpos;
                                    }
                                    if ((short)wbrk == 0)
                                        wbrk = widx;

                                    strcpy(numBuf, g_0x0062ffe0);  // 0x005c63c0
                                    strncpy(numBuf, wrapBuf, (short)wbrk);  // 0x005c6f90
                                    numBuf[(short)wbrk] = 0;
                                    strcpy(wrapBuf, &wrapBuf[(short)wbrk]);  // 0x005c63c0

                                    c2 = 0;
                                    cnt2w = 0;
                                    widx = 0;
                                    bnd = strlen(wrapBuf);  // 0x005c69d0

                                    len = (short)strlen(numBuf);  // 0x005c69d0
                                    if (len > 0) {
                                        textp = numBuf;
                                        loopCount = len;
                                        do {
                                            if (*textp > 0)
                                                c2 = c2 + g_0x00809448[*textp].field_0;
                                            textp++;
                                        } while (--loopCount);
                                    }

                                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                        ScreenRects[CurrentScreen][cly + 43][0] - c2 / 2 + 0x14,
                                        ScreenRects[CurrentScreen][cly + 43][1] + (short)wline * 8 + 0x28,
                                        0, g_FontArial12, one);   // 0x0063d3ac
                                    wline++;
                                }

                                if (wrapBuf[(short)widx] > 0)
                                    cnt2w = cnt2w + g_0x00809448[wrapBuf[(short)widx]].field_0;
                                widx++;
                                if ((short)widx >= (short)bnd)
                                    break;
                            }
                            }

                            if (strlen(wrapBuf) > 0) {  // 0x005c69d0
                                c2 = 0;
                                len = (short)strlen(wrapBuf);  // 0x005c69d0
                                if (len > 0) {
                                    textp = wrapBuf;
                                    jw = len;
                                    do {
                                        if (*textp > 0)
                                            c2 = c2 + g_0x00809448[*textp].field_0;
                                        textp++;
                                    } while (--jw);
                                }

                                g_pTextO->WriteTextHD(wrapBuf, // 0x0049bf8c
                                    ScreenRects[CurrentScreen][cly + 43][0] - c2 / 2 + 0x14,
                                    ScreenRects[CurrentScreen][cly + 43][1] + (short)wline * 8 + 0x28,
                                    0, g_FontArial12, one);   // 0x0063d3ac
                            }
                        }
                    }

                    if (SelectedSpellbookSlot >= 0 && SelectedSpellbookSlot == SpellbookSlotIndex) {
                        if (FrameFlip == 0) {
                            ItemBlink ^= one;
                        }

                        if (ItemBlink != 0) {
                            SetRect(&rcA, 0x167, 0x8a, 0x196, 0xb9);
                        } else {
                            SetRect(&rcA, 0x167, 0xb9, 0x196, 0xe8);
                        }

                        SetRect(&rcB,
                                ScreenRects[CurrentScreen][cly + 43][0] - 3,
                                ScreenRects[CurrentScreen][cly + 43][1] - 3,
                                0x280, 0x1e0);

                        drawPartial(g_pMain9->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                    }
                    n++;
                    cly++;
                } while (n < 0xa);

                sprintf(numBuf, "%d", SpellbookPage * 2 + 1);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, 0xf4, 0xe6, 0, g_FontArial12, one); // 0x0063d3ac; 0x0049bf8c
                sprintf(numBuf, "%d", SpellbookPage * 2 + 2);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, 0x18c, 0xe6, 0, g_FontArial12, one); // 0x0063d3ac; 0x0049bf8c
            }

            if (Meditating != 0) {
                ((EQ_Image*)(g_0x00795980))->draw((tagRECT*)(ScreenRects[CurrentScreen][55]), one);
            }

            jb = 0;
            cnt = 8;
            do {
                if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0xc8 + jb - 178] != 0) {
                    if ((EQ_Equipment*)g_pCharInfo->Inventory[jb + 22] != 0) {
                        ((EQ_Image*)(g_0x0079541c[((EQ_Equipment*)g_pCharInfo->Inventory[jb + 22])->IconID]))->draw(
                                (tagRECT*)(ScreenRects[CurrentScreen][jb + 22]), one);

                        if (IsStackable((EQ_Item*)((EQ_Equipment*)g_pCharInfo->Inventory[jb + 22]))) {   // 0x004f0bd4
                            SetRect(&rcA,
                                    ScreenRects[CurrentScreen][jb + 22][2] - 0xf,
                                    ScreenRects[CurrentScreen][jb + 22][3] - 0xb,
                                    ScreenRects[CurrentScreen][jb + 22][2],
                                    ScreenRects[CurrentScreen][jb + 22][3]);
                            ((EQ_Image*)(g_0x00795964))->draw((tagRECT*)(&rcA), one);

                            sprintf(numBuf, "%d",  // 0x005c5f6c; 0x005fb348
                                (((EQ_Equipment*)g_pCharInfo->Inventory[jb + 22])->StackCount - 1)
                                    / ((EQ_Equipment*)g_pCharInfo->Inventory[jb + 22])->MaxCharges + 1);
                            g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                                ScreenRects[CurrentScreen][jb + 22][2] - 0xa,
                                ScreenRects[CurrentScreen][jb + 22][3] - 6,
                                0xa, g_FontArial10, one);   // 0x0063d3a8
                        }
                    }
                }
                jb++;
            } while (--cnt);

            if (MenuPage != 0 || TrackSelectionOpen != 0) {
                break;
            }

            doCharIconAnim(); // 0x0047f6ee
            SetRect(&rcA, 0xc, 0x101, 0x50, 0x112);
            ((EQ_Image*)(g_0x007957c8))->draw((tagRECT*)(&rcA), one);
            break;

        case 6:
            if (GmTeachableScrollDragging != 0 || GmKnownScrollDragging != 0) {
                NeedsRedraw = one;
            }

            strcpy(nameBuf, "main draw 13");  // 0x005c63c0; 0x006002c4

            if (NeedsFullRedraw == 0 && RectUnderCursor[CurrentScreen][0xc8 - 177] != 0) {
                g_pTextIO->NeedsRedraw = one;
            }

            if (NeedsFullRedraw != 0) {
                g_pTextIO->NeedsRedraw = one;
                ((EQ_Image*)(g_0x00795a18))->draw((tagRECT*)(ScreenRects[CurrentScreen][0]), one);

                strcpy(numBuf,  // 0x005c63c0
                    g_pEverQuest->trimName(g_pGMSpawn->Name)); // 0x00537d39
                strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][2][0] + 5, 0xe,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                sprintf(numBuf, "%d", g_pCharInfo->PracticePoints);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, 0x38, 0x181, 7, // 0x0049bf8c
                                           g_FontArial14, one);   // 0x0063d3b0

                ((EQ_Image*)(g_0x00795a1c))->draw((tagRECT*)(ScreenRects[CurrentScreen][1]), one);

                strcpy(numBuf,  // 0x005c63c0
                    g_pEverQuest->trimName(g_pSelf->Name)); // 0x00537d39
                strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                    ScreenRects[CurrentScreen][12][0] + 5, 0xe,
                    0xa, g_FontArial14, one);   // 0x0063d3b0

                sprintf(numBuf, "%d", g_pCharInfo->Level);  // 0x005c5f6c; 0x005fb348
                g_pTextO->WriteTextHD(numBuf, 0x253, 0x26, 7, // 0x0049bf8c
                                           g_FontArial14, one);   // 0x0063d3b0

                doLevelGuage((int)g_pCharInfo->Experience); // 0x00484c35
            } else {
                if (RectUnderCursor[CurrentScreen][0xc8 - 200] != 0
                    || RectDirty[CurrentScreen][0xc8 - 200] != 0) {
                    RectDirty[CurrentScreen][0xc8 - 200] = 0;

                    cly = g_pDragItem->PreviousRect[1];
                    clx = g_pDragItem->PreviousRect[0];

                    clj = clx - ScreenRects[CurrentScreen][0][0];
                    if (clj < 0) {
                        clj = 0;
                        clx = ScreenRects[CurrentScreen][0][0];
                    }

                    clw = g_pDragItem->PreviousRect[2]
                        - ScreenRects[CurrentScreen][0][0];
                    if (clw > ScreenRects[CurrentScreen][0][2]
                            - ScreenRects[CurrentScreen][0][0])
                        clw = ScreenRects[CurrentScreen][0][2]
                            - ScreenRects[CurrentScreen][0][0];

                    ck = cly - ScreenRects[CurrentScreen][0][1];
                    if (ck < 0) {
                        ck = 0;
                        cly = ScreenRects[CurrentScreen][0][1];
                    }

                    clh = g_pDragItem->PreviousRect[3]
                        - ScreenRects[CurrentScreen][0][1];
                    if (clh > ScreenRects[CurrentScreen][0][3]
                            - ScreenRects[CurrentScreen][0][1])
                        clh = ScreenRects[CurrentScreen][0][3]
                            - ScreenRects[CurrentScreen][0][1];

                    clj = clj + g_0x00795a18->field_4.left;
                    if (clj > g_0x00795a18->field_4.right)
                        clj = g_0x00795a18->field_4.right;

                    clw = clw + g_0x00795a18->field_4.left;
                    if (clw > g_0x00795a18->field_4.right)
                        clw = g_0x00795a18->field_4.right;

                    ck = ck + g_0x00795a18->field_4.top;
                    if (ck > g_0x00795a18->field_4.bottom)
                        ck = g_0x00795a18->field_4.bottom;

                    clh = clh + g_0x00795a18->field_4.top;
                    if (clh > g_0x00795a18->field_4.bottom)
                        clh = g_0x00795a18->field_4.bottom;

                    if (clw > clj && clh > ck) {
                        SetRect(&rcA, clj, ck, clw, clh);
                        SetRect(&rcB, clx, cly, clx + 1, cly + 1);
                        drawPartial(g_pMain7->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                    }

                    strcpy(numBuf,  // 0x005c63c0
                        g_pEverQuest->trimName(g_pGMSpawn->Name)); // 0x00537d39
                    strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][2][0] + 5, 0xe,
                        0xa, g_FontArial14, one);   // 0x0063d3b0

                    sprintf(numBuf, "%d", g_pCharInfo->PracticePoints);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x38, 0x181, 7, // 0x0049bf8c
                                               g_FontArial14, one);   // 0x0063d3b0
                }

                if (RectUnderCursor[CurrentScreen][0xc8 - 199] != 0
                    || RectDirty[CurrentScreen][0xc8 - 199] != 0) {
                    RectDirty[CurrentScreen][0xc8 - 199] = 0;

                    cly = g_pDragItem->PreviousRect[1];
                    clx = g_pDragItem->PreviousRect[0];

                    clj = clx - ScreenRects[CurrentScreen][1][0];
                    if (clj < 0) {
                        clj = 0;
                        clx = ScreenRects[CurrentScreen][1][0];
                    }

                    clw = g_pDragItem->PreviousRect[2]
                        - ScreenRects[CurrentScreen][1][0];
                    if (clw > ScreenRects[CurrentScreen][1][2]
                            - ScreenRects[CurrentScreen][1][0])
                        clw = ScreenRects[CurrentScreen][1][2]
                            - ScreenRects[CurrentScreen][1][0];

                    ck = cly - ScreenRects[CurrentScreen][1][1];
                    if (ck < 0) {
                        ck = 0;
                        cly = ScreenRects[CurrentScreen][1][1];
                    }

                    clh = g_pDragItem->PreviousRect[3]
                        - ScreenRects[CurrentScreen][1][1];
                    if (clh > ScreenRects[CurrentScreen][1][3]
                            - ScreenRects[CurrentScreen][1][1])
                        clh = ScreenRects[CurrentScreen][1][3]
                            - ScreenRects[CurrentScreen][1][1];

                    clj = clj + g_0x00795a1c->field_4.left;
                    if (clj > g_0x00795a1c->field_4.right)
                        clj = g_0x00795a1c->field_4.right;

                    clw = clw + g_0x00795a1c->field_4.left;
                    if (clw > g_0x00795a1c->field_4.right)
                        clw = g_0x00795a1c->field_4.right;

                    ck = ck + g_0x00795a1c->field_4.top;
                    if (ck > g_0x00795a1c->field_4.bottom)
                        ck = g_0x00795a1c->field_4.bottom;

                    clh = clh + g_0x00795a1c->field_4.top;
                    if (clh > g_0x00795a1c->field_4.bottom)
                        clh = g_0x00795a1c->field_4.bottom;

                    if (clw > clj && clh > ck) {
                        SetRect(&rcA, clj, ck, clw, clh);
                        SetRect(&rcB, clx, cly, clx + 1, cly + 1);
                        drawPartial(g_pMain7->OverlayHandle, (int)(&rcA), (int)(&rcB), one); // 0x0046a173
                    }

                    strcpy(numBuf,  // 0x005c63c0
                        g_pEverQuest->trimName(g_pSelf->Name)); // 0x00537d39
                    strcpy(numBuf, this->truncateTextToWidth(numBuf, 0x5a, 0));  // 0x005c63c0; 0x00470e08
                    g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                        ScreenRects[CurrentScreen][12][0] + 5, 0xe,
                        0xa, g_FontArial14, one);   // 0x0063d3b0

                    sprintf(numBuf, "%d", g_pCharInfo->Level);  // 0x005c5f6c; 0x005fb348
                    g_pTextO->WriteTextHD(numBuf, 0x253, 0x26, 7, // 0x0049bf8c
                                               g_FontArial14, one);   // 0x0063d3b0
                }
            }

            if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0xc8 - 187] != 0) {
                doLevelGuage((int)g_pCharInfo->Experience); // 0x00484c35
            }

            if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0xc8 - 179] != 0
                || GmTeachableScrollDragging != 0 || RectDirty[CurrentScreen][0x1e - 9] != 0) {
                ((EQ_Image*)(g_0x007957a8))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][21]), one);
                RectDirty[CurrentScreen][0x1e - 9] = 0;
            }

            if (NeedsFullRedraw != 0 || RectUnderCursor[CurrentScreen][0xc8 - 178] != 0
                || GmKnownScrollDragging != 0 || RectDirty[CurrentScreen][0x1e - 9] != 0) {
                ((EQ_Image*)(g_0x007957a8))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][22]), one);
                RectDirty[CurrentScreen][0x1e - 8] = 0;
            }

            if (PressedAction >= 0 && PressedAction != ReleasedAction) {
                switch (PressedAction) {
                case 8:
                    ((EQ_Image*)(g_0x00795a38))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][8]), one);
                    break;
                case 9:
                    ((EQ_Image*)(g_0x00795928))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][9]), one);
                    break;
                case 0xa:
                    ((EQ_Image*)(g_0x007957a0))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][10]), one);
                    break;
                case 0xb:
                    ((EQ_Image*)(g_0x007957a4))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][11]), one);
                    break;
                case 0x13:
                    ((EQ_Image*)(g_0x007957a0))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][19]), one);
                    break;
                case 0x14:
                    ((EQ_Image*)(g_0x007957a4))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][20]), one);
                    break;
                }
            } else {
                switch (ReleasedAction) {
                case 8:
                    SetRect(&rcA, 0x198, 0x19d, 0x1fc, 0x1ae);
                    drawPartial(g_pMain7->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][8]), one);
                    break;
                case 9:
                    SetRect(&rcA, 0x1b6, 0x1bb, 0x1e4, 0x1cc);
                    drawPartial(g_pMain7->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][9]), one);
                    break;
                case 0xa:
                    SetRect(&rcA, 0x1ef, 0x21, 0x1f9, 0x32);
                    drawPartial(g_pMain7->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][10]), one);
                    break;
                case 0xb:
                    SetRect(&rcA, 0x1ef, 0x154, 0x1f9, 0x165);
                    drawPartial(g_pMain7->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][11]), one);
                    break;
                case 0x13:
                    SetRect(&rcA, 0x267, 0x8a, 0x271, 0x9b);
                    drawPartial(g_pMain7->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][19]), one);
                    break;
                case 0x14:
                    SetRect(&rcA, 0x267, 0x1bd, 0x271, 0x1ce);
                    drawPartial(g_pMain7->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][20]), one);
                    break;
                }
            }

            drawSkillsGm(); // 0x00480e35
            drawSkillsMe(); // 0x00481dbd

            SetRect(&rcA, 0xbc, 0x188, 0x1ea, 0x1c4);
            drawPartial(g_pTextIO->OverlayHandle, (int)(&rcA), (int)(ScreenRects[4][102]), one); // 0x0046a173

            sprintf(numBuf, "%d", g_pCharInfo->Platinum);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                ScreenRects[4][35][0] + 0xa, ScreenRects[4][35][1] + 0x14,
                0xa, g_FontArial14, one);   // 0x0063d3b0

            sprintf(numBuf, "%d", g_pCharInfo->Gold);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                ScreenRects[4][36][0] + 0xa, ScreenRects[4][36][1] + 0x14,
                0xa, g_FontArial14, one);   // 0x0063d3b0

            sprintf(numBuf, "%d", g_pCharInfo->Silver);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                ScreenRects[4][37][0] + 0xa, ScreenRects[4][37][1] + 0x14,
                0xa, g_FontArial14, one);   // 0x0063d3b0

            sprintf(numBuf, "%d", g_pCharInfo->Copper);  // 0x005c5f6c; 0x005fb348
            g_pTextO->WriteTextHD(numBuf, // 0x0049bf8c
                ScreenRects[4][38][0] + 0xa, ScreenRects[4][38][1] + 0x14,
                0xa, g_FontArial14, one);   // 0x0063d3b0
            break;

        case 8:
            SetRect(&rcA, 0, 0, 0x280, 0x1e0);
            drawPartial(g_pMain13->OverlayHandle, (int)(&rcA), (int)(&rcA), one); // 0x0046a173

            if (IsFeedbackReport == 0) {
                if (PressedAction != 0 && g_Feedback.canDuplicate == 0) {   // 0x007f6b64
                    SetRect(&rcA, 4, 0xa, 0x33, 0x1c);
                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][0]), one);
                    g_pTextO->WriteTextHD("cannot", // 0x0049bf8c; 0x006002bc
                        ScreenRects[CurrentScreen][0][0] + 0xa,
                        ScreenRects[CurrentScreen][0][1],
                        0, g_FontArial12, one);   // 0x0063d3ac
                    g_pTextO->WriteTextHD("duplicate", // 0x0049bf8c; 0x006002ac
                        ScreenRects[CurrentScreen][0][0] + 5,
                        ScreenRects[CurrentScreen][0][1] + 7,
                        0, g_FontArial12, one);   // 0x0063d3ac
                } else {
                    ((EQ_Image*)(g_0x007957dc))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][0]), one);
                    g_pTextO->WriteTextHD("can", // 0x0049bf8c; 0x006002b8
                        ScreenRects[CurrentScreen][0][0] + 0xf,
                        ScreenRects[CurrentScreen][0][1],
                        0xa, g_FontArial12, one);   // 0x0063d3ac
                    g_pTextO->WriteTextHD("duplicate", // 0x0049bf8c; 0x006002ac
                        ScreenRects[CurrentScreen][0][0] + 5,
                        ScreenRects[CurrentScreen][0][1] + 7,
                        0xa, g_FontArial12, one);   // 0x0063d3ac
                }

                if (PressedAction != (short)one && g_Feedback.isCrash == 0) {   // 0x007f6b65
                    SetRect(&rcA, 4, 0xa, 0x33, 0x1c);
                    drawPartial(g_pMain2->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                                 ScreenRects[CurrentScreen][1]), one);
                    g_pTextO->WriteTextHD("non-crash", // 0x0049bf8c; 0x006002a0
                        ScreenRects[CurrentScreen][1][0] + 5,
                        ScreenRects[CurrentScreen][1][1],
                        0, g_FontArial12, one);   // 0x0063d3ac
                    g_pTextO->WriteTextHD("bug", // 0x0049bf8c; 0x00600294
                        ScreenRects[CurrentScreen][1][0] + 0xf,
                        ScreenRects[CurrentScreen][1][1] + 7,
                        0, g_FontArial12, one);   // 0x0063d3ac
                } else {
                    ((EQ_Image*)(g_0x007957dc))->draw(
                        (tagRECT*)(ScreenRects[CurrentScreen][1]), one);
                    g_pTextO->WriteTextHD("crash", // 0x0049bf8c; 0x00600298
                        ScreenRects[CurrentScreen][1][0] + 0xa,
                        ScreenRects[CurrentScreen][1][1],
                        0xa, g_FontArial12, one);   // 0x0063d3ac
                    g_pTextO->WriteTextHD("bug", // 0x0049bf8c; 0x00600294
                        ScreenRects[CurrentScreen][1][0] + 0xf,
                        ScreenRects[CurrentScreen][1][1] + 7,
                        0xa, g_FontArial12, one);   // 0x0063d3ac
                }
            }

            if (PressedAction == 2) {
                SetRect(&rcA, 0xde, 0xbe, 0x10d, 0xd0);
                drawPartial(g_pTextIO->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][2]), one);
            } else {
                SetRect(&rcA, 6, 0x84, 0x35, 0x96);
                drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][2]), one);
            }

            if (PressedAction == 3) {
                SetRect(&rcA, 0xde, 0xab, 0x10d, 0xbd);
                drawPartial(g_pTextIO->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][3]), one);
            } else {
                SetRect(&rcA, 0x16a, 0x84, 0x199, 0x96);
                drawPartial(g_pMain5->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][3]), one);
            }

            g_0x0079856c = 0;

            if (g_pCharInfo->Deity == DEITY_MNPC) {
                sprintf(numBuf, "NAME: %s",  // 0x005c5f6c; 0x00600288
                    this->truncateTextToWidth(   // 0x00470e08
                        g_pEverQuest->trimName(g_pCharInfo->Name), // 0x00537d39
                        0x4b, 0));
            } else {
                sprintf(numBuf, "NAME: %s", g_pCharInfo->Name);  // 0x005c5f6c; 0x00600288
            }

            g_pTextO->WriteTextHD(numBuf, 0x1e, 0x177, 0xa, // 0x0049bf8c
                                       g_FontArial14, one);   // 0x0063d3b0

            if (IsFeedbackReport == 0) {
                g_pTextO->WriteTextHD("BUG DESCRIPTION", 0x109, 0x28, 0xa, // 0x0049bf8c; 0x00600278
                                           g_FontArial16, one);   // 0x0063d3b8
            } else {
                g_pTextO->WriteTextHD("FEEDBACK DESCRIPTION", 0xf5, 0x28, 0xa, // 0x0049bf8c; 0x00600260
                                           g_FontArial16, one);   // 0x0063d3b8
            }

            strcpy(wrapBuf2, g_Feedback.message);  // 0x007F6B66; 0x005c63c0
            wlen = strlen(wrapBuf2);  // 0x005c69d0
            wline = 0;
            widx = 0;
            cnt2x = 0;

            if ((short)wlen > 0 && (short)widx < (short)wlen) {
            while (1) {
                if ((short)wlen <= 0)
                    break;

                if (cnt2x > 0x21c) {
                    wbrk = 0;
                    wpos = widx;
                    wp = (short)wpos;
                    while (wp > (short)widx - 0xa) {
                        if ((short)wbrk == 0 && wrapBuf2[wp] == ' ')
                            wbrk = wpos + 1;
                        wpos--;
                        wp = (short)wpos;
                    }
                    if ((short)wbrk == 0)
                        wbrk = widx;

                    strcpy(numBuf, g_0x0062ffe0);  // 0x005c63c0
                    strncpy(numBuf, wrapBuf2, (short)wbrk);  // 0x005c6f90
                    numBuf[(short)wbrk] = 0;
                    strcpy(wrapBuf2, &wrapBuf2[(short)wbrk]);  // 0x005c63c0

                    cnt2x = 0;
                    widx = 0;
                    wlen = strlen(wrapBuf2);  // 0x005c69d0

                    g_pTextO->WriteTextHD(numBuf, 0x28, (short)wline * 0xf + 0x50, 0xa, // 0x0049bf8c
                                               g_FontArial14, one);   // 0x0063d3b0
                    wline++;
                }

                if (wrapBuf2[(short)widx] > 0)
                    cnt2x = cnt2x + g_0x0080944c[wrapBuf2[(short)widx]].field_0;
                widx++;
                if ((short)widx >= (short)wlen)
                    break;
            }
            }

            if (strlen(wrapBuf2) > 0)  // 0x005c69d0
                g_pTextO->WriteTextHD(wrapBuf2, 0x28, (short)wline * 0xf + 0x50, 0xa, // 0x0049bf8c
                                           g_FontArial14, one);   // 0x0063d3b0
            break;

        case 9:
            SetRect(&rcA, 0, 0, 0x280, 0x1e0);
            drawPartial(g_pMain16->OverlayHandle, (int)(&rcA), (int)(&rcA), one); // 0x0046a173

            SetRect(&rcA, 0xe7, 0xa, 0x1c6, 0x25);
            SetRect(&rcB, 0x7b, 0, 0x15b, 0x1c);
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcB), (int)(&rcA), one); // 0x0046a173

            g_pTextO->WriteTextHD("MESSAGE BOARD", 0x10a, 0xf, 0xa, // 0x0049bf8c; 0x00600250
                                       g_FontArial20, one);   // 0x0063d3bc

            if (PressedAction == 0 || BoardSortColumn == 0) {
                SetRect(&rcA, one, 0x74, 0x66, 0x86);
            } else {
                SetRect(&rcA, 0x67, 0x74, 0xcc, 0x86);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][0]), one);

            if (PressedAction == one || BoardSortColumn == one) {
                SetRect(&rcA, one, 0x87, 0x66, 0x99);
            } else {
                SetRect(&rcA, 0x67, 0x87, 0xcc, 0x99);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][1]), one);

            if (PressedAction == 2 || BoardSortColumn == 2) {
                SetRect(&rcA, one, 0x9a, 0x66, 0xac);
            } else {
                SetRect(&rcA, 0x67, 0x9a, 0xcc, 0xac);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][2]), one);

            if (PressedAction == 3 || BoardSortColumn == 3) {
                SetRect(&rcA, one, 0xad, 0x66, 0xbf);
            } else {
                SetRect(&rcA, 0x67, 0xad, 0xcc, 0xbf);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][3]), one);

            if (PressedAction == 4) {
                ((EQ_Image*)(g_0x007957a0))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][4]), one);
            } else {
                drawPartial(g_pMain17->OverlayHandle, (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][4]),
                             (int)(ScreenRects[CurrentScreen][4]), one);
            }

            if (PressedAction == 5) {
                ((EQ_Image*)(g_0x007957a4))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][5]), one);
            } else {
                drawPartial(g_pMain17->OverlayHandle, (int)(// 0x0046a173
                             ScreenRects[CurrentScreen][5]),
                             (int)(ScreenRects[CurrentScreen][5]), one);
            }

            ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(ScreenRects[CurrentScreen][6]), one);

            if (PressedAction == 7) {
                SetRect(&rcA, one, 0, 0x3d, 0x1c);
            } else {
                SetRect(&rcA, 0x3e, 0, 0x7a, 0x1c);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][7]), one);

            if (BoardPostIsMine != 0) {
                if (PressedAction == 8) {
                    SetRect(&rcA, one, 0x1d, 0x3d, 0x39);
                } else {
                    SetRect(&rcA, 0x7b, 0x1d, 0xb7, 0x39);
                }
            } else {
                SetRect(&rcA, 0x3e, 0x1d, 0x7a, 0x39);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][8]), one);

            if (PressedAction == 9 || BoardCategory == 9) {
                SetRect(&rcA, one, 0xc0, 0x66, 0xd2);
            } else {
                SetRect(&rcA, 0x67, 0xc0, 0xcc, 0xd2);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][9]), one);

            if (PressedAction == 0xa || BoardCategory == 0xa) {
                SetRect(&rcA, one, 0xf9, 0x66, 0x10b);
            } else {
                SetRect(&rcA, 0x67, 0xf9, 0xcc, 0x10b);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][10]), one);

            if (PressedAction == 0xb || BoardCategory == 0xb) {
                SetRect(&rcA, one, 0xd3, 0x66, 0xe5);
            } else {
                SetRect(&rcA, 0x67, 0xd3, 0xcc, 0xe5);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][11]), one);

            if (PressedAction == 0xc || BoardCategory == 0xc) {
                SetRect(&rcA, one, 0x10c, 0x66, 0x11e);
            } else {
                SetRect(&rcA, 0x67, 0x10c, 0xcc, 0x11e);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][12]), one);

            if (PressedAction == 0xd || BoardCategory == 0xd) {
                SetRect(&rcA, one, 0xe6, 0x66, 0xf8);
            } else {
                SetRect(&rcA, 0x67, 0xe6, 0xcc, 0xf8);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][13]), one);

            if (PressedAction == 0xe || BoardCategory == 0xe) {
                SetRect(&rcA, one, 0x11f, 0x66, 0x131);
            } else {
                SetRect(&rcA, 0x67, 0x11f, 0xcc, 0x131);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][14]), one);

            if (PressedAction == 0xf) {
                SetRect(&rcA, one, 0x57, 0x3d, 0x73);
            } else {
                SetRect(&rcA, 0x3e, 0x57, 0x7a, 0x73);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][15]), one);

            if (BoardRequestPending != 0) {
                g_pTextO->WriteTextHD("Retrieving messages.  Please wait...", 0x41, // 0x0049bf8c; 0x00600228
                    ScreenRects[CurrentScreen][16][1] + 5,
                    0, g_FontArial14, one);   // 0x0063d3b0
                return;
            }

            n = 0;
            do {
                if (BoardEntries[n] != 0) {
                    strcpy(numBuf, g_0x0062ffe0);  // 0x005c63c0
                    numBuf[0] = ((char*)BoardEntries[n])[0xc];
                    numBuf[1] = ((char*)BoardEntries[n])[0xd];
                    numBuf[2] = '/';
                    numBuf[3] = ((char*)BoardEntries[n])[0xe];
                    numBuf[4] = ((char*)BoardEntries[n])[0xf];
                    numBuf[5] = '/';
                    numBuf[6] = ((char*)BoardEntries[n])[0xa];
                    numBuf[7] = ((char*)BoardEntries[n])[0xb];
                    numBuf[8] = ' ';
                    numBuf[9] = ((char*)BoardEntries[n])[0x10];
                    numBuf[0xa] = ((char*)BoardEntries[n])[0x11];
                    numBuf[0xb] = ':';
                    numBuf[0xc] = ((char*)BoardEntries[n])[0x12];
                    numBuf[0xd] = ((char*)BoardEntries[n])[0x13];
                    numBuf[0xe] = 'g';
                    numBuf[0xf] = 'h';
                    numBuf[0x10] = 0;

                    if (BoardSelectedIndex == n) {
                        sk = 4;
                    } else {
                        sk = 0;
                    }

                    g_pTextO->WriteTextHD(numBuf, 0x41, // 0x0049bf8c
                        ScreenRects[CurrentScreen][n + 16][1] + 5,
                        sk, g_FontArial14, one);   // 0x0063d3b0

                    g_pTextO->WriteTextHD((char*)BoardEntries[n] + 0x1a, 0xa0, // 0x0049bf8c
                        ScreenRects[CurrentScreen][n + 16][1] + 5,
                        sk, g_FontArial14, one);   // 0x0063d3b0

                    g_pTextO->WriteTextHD( // 0x0049bf8c
                        g_pEverQuest->GetLangDesc( // 0x0052d997
                            (unsigned char)((char*)BoardEntries[n])[0x38]),
                        0xe6, ScreenRects[CurrentScreen][n + 16][1] + 5,
                        sk, g_FontArial14, one);   // 0x0063d3b0

                    g_pTextO->WriteTextHD((char*)BoardEntries[n] + 0x39, 0x14a, // 0x0049bf8c
                        ScreenRects[CurrentScreen][n + 16][1] + 5,
                        sk, g_FontArial14, one);   // 0x0063d3b0
                }
                n++;
            } while (n < 0x12);
            break;

        case 10:
            SetRect(&rcA, 0, 0, 0x280, 0x1e0);
            drawPartial(g_pMain16->OverlayHandle, (int)(&rcA), (int)(&rcA), one); // 0x0046a173

            if (PressedAction == 0) {
                SetRect(&rcA, 0xf5, 0x1d, 0x131, 0x39);
            } else {
                SetRect(&rcA, 0xb8, 0x1d, 0xf4, 0x39);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][0]), one);

            if (BoardPostIsMine != 0) {
                if (PressedAction == one) {
                    SetRect(&rcA, one, 0x1d, 0x3d, 0x39);
                } else {
                    SetRect(&rcA, 0x7b, 0x1d, 0xb7, 0x39);
                }
            } else {
                SetRect(&rcA, 0x3e, 0x1d, 0x7a, 0x39);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][1]), one);

            if (PressedAction == 2) {
                SetRect(&rcA, one, 0x3a, 0x3d, 0x56);
            } else {
                SetRect(&rcA, 0x3e, 0x3a, 0x7a, 0x56);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][2]), one);

            if (BoardEntries[BoardSelectedIndex] == 0) {
                break;
            }

            strcpy(numBuf, g_0x0062ffe0);  // 0x005c63c0
            numBuf[0] = ((char*)BoardEntries[BoardSelectedIndex])[0xc];
            numBuf[1] = ((char*)BoardEntries[BoardSelectedIndex])[0xd];
            numBuf[2] = '/';
            numBuf[3] = ((char*)BoardEntries[BoardSelectedIndex])[0xe];
            numBuf[4] = ((char*)BoardEntries[BoardSelectedIndex])[0xf];
            numBuf[5] = '/';
            numBuf[6] = ((char*)BoardEntries[BoardSelectedIndex])[0xa];
            numBuf[7] = ((char*)BoardEntries[BoardSelectedIndex])[0xb];
            numBuf[8] = ' ';
            numBuf[9] = ((char*)BoardEntries[BoardSelectedIndex])[0x10];
            numBuf[0xa] = ((char*)BoardEntries[BoardSelectedIndex])[0x11];
            numBuf[0xb] = ':';
            numBuf[0xc] = ((char*)BoardEntries[BoardSelectedIndex])[0x12];
            numBuf[0xd] = ((char*)BoardEntries[BoardSelectedIndex])[0x13];
            numBuf[0xe] = 'g';
            numBuf[0xf] = 'h';
            numBuf[0x10] = 0;

            g_pTextO->WriteTextHD(numBuf, 0x4b, 0x5a, 0, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

            g_pTextO->WriteTextHD((char*)BoardEntries[BoardSelectedIndex] + 0x39, 0x4b, 0x78, 0, // 0x0049bf8c
                                       g_FontArial14, one);   // 0x0063d3b0

            drawBBtext(); // 0x00494c23

            g_pTextO->WriteTextHD((char*)BoardEntries[BoardSelectedIndex] + 0x1a, 0x12c, 0x14f, 0, // 0x0049bf8c
                                       g_FontArial14, one);   // 0x0063d3b0
            break;

        case 11:
            SetRect(&rcA, 0, 0, 0x280, 0x1e0);
            drawPartial(g_pMain16->OverlayHandle, (int)(&rcA), (int)(&rcA), one); // 0x0046a173

            if (PressedAction == 0) {
                SetRect(&rcA, one, 0, 0x3d, 0x1c);
            } else {
                SetRect(&rcA, 0x3e, 0, 0x7a, 0x1c);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][0]), one);

            if (BoardPostIsMine != 0) {
                if (PressedAction == one) {
                    SetRect(&rcA, one, 0x1d, 0x3d, 0x39);
                } else {
                    SetRect(&rcA, 0x7b, 0x1d, 0xb7, 0x39);
                }
            } else {
                SetRect(&rcA, 0x3e, 0x1d, 0x7a, 0x39);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][1]), one);

            if (PressedAction == 2) {
                SetRect(&rcA, one, 0x9a, 0x66, 0xac);
            } else {
                SetRect(&rcA, 0x67, 0x9a, 0xcc, 0xac);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][2]), one);

            strcpy(numBuf, g_pEverQuest->GetLangDesc(SkillList[DefaultLanguage]));  // 0x005c63c0; 0x0052d997

            sk = 0;
            len = (short)strlen(numBuf);  // 0x005c69d0
            if (len > 0) {
                for (c = 0; c < len; c++) {
                    if (numBuf[c] > 0)
                        sk = sk + g_0x00809458[numBuf[c]].width;
                }
            }

            sk = 0x14c - (sk >> 1);
            if (sk < 0) {
                sk = 0;
            }

            SetRect(&rcA, 0xe7, 0x1b1, 0x280, 0x1e0);
            SetRect(&rcB, 0x7b, 0, 0x15b, 0x1c);
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcB), (int)(&rcA), one); // 0x0046a173

            g_pTextO->WriteTextHD(numBuf, sk, 0x1b6, 0xa, g_FontArial20, one); // 0x0063d3bc; 0x0049bf8c

            if (PressedAction == 3) {
                SetRect(&rcA, one, 0x3a, 0x3d, 0x56);
            } else {
                SetRect(&rcA, 0x3e, 0x3a, 0x7a, 0x56);
            }
            drawPartial(g_pMain17->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][3]), one);

            sprintf(numBuf, "%d", g_pEQWorldData->Year);  // 0x005c5f6c; 0x005fb348
            strcpy(tmpBuf, &numBuf[2]);  // 0x005c63c0
            sprintf(numBuf, "%02d/%02d/%s %02d:%02dgh", g_pEQWorldData->Month,  // 0x005c5f6c; 0x0060020c
                         g_pEQWorldData->Day, tmpBuf,
                         g_pEQWorldData->Hour, g_pEQWorldData->Minute);
            g_pTextO->WriteTextHD(numBuf, 0x4b, 0x5a, 0, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c

            strcpy(numBuf, BoardSubject);  // 0x005c63c0
            strcat(numBuf, "_");  // 0x005c63d0; 0x00600208 "_"
            if (BoardEditingSubject != 0)
                g_pTextO->WriteTextHD(numBuf, 0x4b, 0x78, 4, // 0x0049bf8c
                                           g_FontArial14, one);   // 0x0063d3b0
            else
                g_pTextO->WriteTextHD(numBuf, 0x4b, 0x78, 0, // 0x0049bf8c
                                           g_FontArial14, one);   // 0x0063d3b0

            drawBBtext(); // 0x00494c23
            g_pTextO->WriteTextHD(g_pCharInfo->Name, 0x12c, 0x14f, 0, // 0x0049bf8c
                                       g_FontArial14, one);   // 0x0063d3b0
            break;

        case 12:
            sk = (short)ManualTopLine + 0x12;
            if (sk > ManualLineCount) {
                sk = ManualLineCount;
            }

            SetRect(&rcA, 0, 0, 0x280, 0x1e0);
            drawPartial(g_pMain13->OverlayHandle, (int)(&rcA), (int)(&rcA), one); // 0x0046a173

            g_pTextO->WriteTextHD("HELP", 0x118, 0x1e, 0xa, // 0x0049bf8c; 0x00600200
                                       g_FontArial20, one);   // 0x0063d3bc

            strThunk3 = 0;
            if ((short)ManualTopLine < sk) {
                textp = ManualLines[(short)ManualTopLine];
                cnt = sk - (short)ManualTopLine;
                do {
                    g_pTextO->WriteTextHD(textp, 0x28, strThunk3 * 0xf + 0x46, // 0x0049bf8c
                                               0xa, g_FontArial12, one);   // 0x0063d3ac
                    strThunk3++;
                    textp = textp + 0x80;
                } while (--cnt);
            }

            SetRect(&rcA, 0x9d, 0x1c3, 0xcc, 0x1d5);
            drawPartial(g_pMain3->OverlayHandle, (int)(&rcA), (int)(// 0x0046a173
                         ScreenRects[CurrentScreen][0]), one);

            if (PressedAction == 0) {
                ((EQ_Image*)(g_0x00795928))->draw(
                    (tagRECT*)(ScreenRects[CurrentScreen][0]), one);
            }
            break;
        }
    }
}
