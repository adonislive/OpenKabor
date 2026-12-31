#include <stdio.h>
#include <wchar.h>
#include "ServerList.h"
#include "TextStyles.h"

// 0x10026cc0 -- shows which expansion the account has, or how many of Kunark, Velious and Luclin when it has more than one of them. Case 1 never
// happens: 0x3e takes that bit away. Mistake of the DLL: The Planes of Power isn't counted, so with it and one of the three nothing is shown
void __cdecl showExpansionStatus()
{
    int count = 0;
    countExpansions(&count, 3);
    if (count > 1) {
        swprintf(expansionCountText, eqText.strings[NUM_EXPANSIONS_LABEL], count);   // 0x101de40c, 0x1007ff60
        text_draw(screenSurface, 0x74, 0x16a, TEXTCOLOR_RED, expansionCountText, TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x101de40c
        return;
    }
    switch (accountExpansions & 0x3e) {   // 0x101e6e20
    case 1:
        text_draw(screenSurface, 0x74, 0x16a, TEXTCOLOR_RED, emptyWideText, TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1005e12c
        break;
    case EXPANSION_KUNARK:
        text_draw(screenSurface, 0x74, 0x16a, TEXTCOLOR_RED, eqText.strings[KUNARK_ENABLED], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
        break;
    case EXPANSION_VELIOUS:
        text_draw(screenSurface, 0x74, 0x16a, TEXTCOLOR_RED, eqText.strings[VELIOUS_ENABLED], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
        break;
    case EXPANSION_LUCLIN:
        text_draw(screenSurface, 0x74, 0x16a, TEXTCOLOR_RED, eqText.strings[LUCLIN_ENABLED], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
        break;
    case EXPANSION_POP:
        text_draw(screenSurface, 0x74, 0x16a, TEXTCOLOR_RED, eqText.strings[POP_ENABLED], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
        break;
    }
}
