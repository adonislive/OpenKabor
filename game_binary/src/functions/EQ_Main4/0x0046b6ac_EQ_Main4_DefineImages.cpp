
// 0x0046b6ac EQ_Main4_DefineImages
// Mac (__ZN8EQ_Main412DefineImagesEv) and PPC (DefineImages__8EQ_Main4Fv) name it; ours was
// registerOverlayElementsByCharacterClass. It registers the overlay's images for the player's class, ids from 0x190.
// Caller: the constructor 0x0046b573.
// Twin recipe: 0x0044b668 EQ_CreateBS::DefineImages (dllimport SetRect)
// zero-start loops: strength-reduced induction (x = count*STEP) defeats first-iter peel
// non-zero-start loops: simple do-while (non-zero init stores directly, no peel)

#include "EQ_Overlay.h"
#include "EQ_PC.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);

#include "EQ_Main4.h"

void EQ_Main4::DefineImages()   // 0x0046b6ac
{
    RECT rect;
    int x;
    int count;
    unsigned char cls = g_pCharInfo->Class;

    if (cls == CLASS_WARRIOR) {
        for (count = 0; count * 0x46 < 0x276; count++) {
            x = count * 0x46;
            SetRect(&rect, x, 0, x + 0x46, 0xa2);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
        for (count = 0; count * 0x46 < 0x276; count++) {
            x = count * 0x46;
            SetRect(&rect, x, 0xa2, x + 0x46, 0x144);
            AddImage(count + 0x199, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_BEASTLORD) {
        for (count = 0; count * 0x47 < 0x238; count++) {
            x = count * 0x47;
            SetRect(&rect, x, 0, x + 0x47, 0xa2);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_ENCHANTER) {
        for (count = 0; count * 0x47 < 0x238; count++) {
            x = count * 0x47;
            SetRect(&rect, x, 0, x + 0x47, 0x5d);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_NECROMANCER) {
        for (count = 0; count * 0x47 < 0x27f; count++) {
            x = count * 0x47;
            SetRect(&rect, x, 0x5d, x + 0x47, 0xcb);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_SHADOWKNIGHT) {
        for (count = 0; count * 0x47 < 0x27f; count++) {
            x = count * 0x47;
            SetRect(&rect, x, 0xcb, x + 0x47, 0x143);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_PALADIN) {
        for (count = 0; count * 0x47 < 0x27f; count++) {
            x = count * 0x47;
            SetRect(&rect, x, 0x143, x + 0x47, 0x1bb);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_BARD) {
        for (count = 0; count * 0x46 < 0x1ea; count++) {
            x = count * 0x46;
            SetRect(&rect, x, 0x143, x + 0x46, 0x1c1);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_DRUID) {
        for (count = 0; count * 0x46 < 0x276; count++) {
            x = count * 0x46;
            SetRect(&rect, x, 0, x + 0x46, 0x72);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
        for (count = 0; count * 0x46 < 0x118; count++) {
            x = count * 0x46;
            SetRect(&rect, x, 0x72, x + 0x46, 0xe4);
            AddImage(count + 0x199, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_CLERIC) {
        x = 0x120; count = 0;
        do {
            SetRect(&rect, x, 0x72, x + 0x38, 0xef);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
            x += 0x46;
            count++;
        } while (x < 0x27e);
        x = 8; count = 0;
        do {
            SetRect(&rect, x, 0xef, x + 0x38, 0x16c);
            AddImage(count + 0x195, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
            x += 0x46;
            count++;
        } while (x < 0x238);
    }
    else if (cls == CLASS_MAGICIAN) {
        for (count = 0; count * 0x39 < 0x273; count++) {
            x = count * 0x39;
            SetRect(&rect, x, 0, x + 0x39, 0x70);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
        for (count = 0; count * 0x39 < 0x11d; count++) {
            x = count * 0x39;
            SetRect(&rect, x, 0x70, x + 0x39, 0xe0);
            AddImage(count + 0x19b, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_RANGER) {
        for (count = 0; count < 5; count++) {
            x = 0x12c + count * 0x3c;
            SetRect(&rect, x, 0x70, x + 0x3c, 0xf4);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
        for (count = 0; count * 0x3c < 0x12c; count++) {
            x = count * 0x3c;
            SetRect(&rect, x, 0xe0, x + 0x3c, 0x164);
            AddImage(count + 0x195, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_WIZARD) {
        for (count = 0; count < 6; count++) {
            x = 0x12c + count * 0x34;
            SetRect(&rect, x, 0xf4, x + 0x34, 0x164);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
        for (count = 0; count * 0x34 < 0x9c; count++) {
            x = count * 0x34;
            SetRect(&rect, x, 0x164, x + 0x34, 0x1d4);
            AddImage(count + 0x196, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_MONK) {
        for (count = 0; count * 0x3b < 0x24e; count++) {
            x = count * 0x3b;
            SetRect(&rect, x, 0, x + 0x3b, 0x96);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
        for (count = 0; count * 0x3b < 0xec; count++) {
            x = count * 0x3b;
            SetRect(&rect, x, 0x96, x + 0x3b, 0x12c);
            AddImage(count + 0x19a, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_ROGUE) {
        for (count = 0; count < 6; count++) {
            x = 0xec + count * 0x3c;
            SetRect(&rect, x, 0x96, x + 0x3c, 0x139);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
        for (count = 0; count * 0x3c < 0x78; count++) {
            x = count * 0x3c;
            SetRect(&rect, x, 0x12c, x + 0x3c, 0x1cf);
            AddImage(count + 0x196, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
    else if (cls == CLASS_SHAMAN) {
        for (count = 0; count < 6; count++) {
            x = 0xe8 + count * 0x44;
            SetRect(&rect, x, 0x139, x + 0x44, 0x1b8);
            AddImage(count + 0x190, OverlayHandle, (int*)(&rect)); // 0x0046a2e4
        }
    }
}
