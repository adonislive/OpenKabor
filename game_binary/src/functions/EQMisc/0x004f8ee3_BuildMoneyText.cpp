#include <stdlib.h>  // _itoa (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcat, memset (the real C runtime header)
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern int g_0x0060c9cc;
extern "C" int g_0x00799770; // best guess: languageId; C, decided for this address
extern int g_0x00806114;
// 0x004f8ee3 BuildMoneyText
// if/else-if with separate strcat calls (tail-merged).
// For `if(A||B) THEN; else ELSE;`, c2.dll /O1 makes THEN a multi-jump-target and
// places it OUT-OF-LINE (ELSE becomes fall-through, emitted first). To force THEN inline (matching
// a binary that has THEN first), split the OR: `if(A) THEN; else if(B) THEN; else ELSE;` with two
// identical THEN strcat calls -- c2.dll tail-merges them into ONE block, and the now-single-operand
// `else if(B)` test emits `if(!B) goto ELSE` (je), putting THEN inline. A single-operand `if(copper)`
// decision (as in the silver block here) already emits THEN inline; only the multi-operand OR flips it.
// Using a ternary `cond ? ", " : " and "` for a strcat arg forces BOTH string constants
// into registers (select-into-EAX), spilling a heavily-used pointer param to the stack. Using two
// separate strcat calls (if/else) lets the less-frequent constant rematerialize as a push-imm,
// keeping the param in a callee-saved register. Match the original's call COUNT, not just semantics.

extern "C" int g_0x00806154;
extern "C" int g_0x008060d4;
extern "C" int g_0x008060f4;

extern "C" {
}

void __cdecl BuildMoneyText(long plat, long gold, long silver, long copper, char* out)   // 0x004f8ee3
{
    char tmp[128];

    if (g_LocaleIndex != 0) {
        build_token_string_PARAM(out, (int)(STR_PLATINUM_GOLD_SILVER_AND_COPPER), (char*)(_itoa(plat, (char*)(&g_0x00806154), 10)), (char*)(_itoa(gold, (char*)(&g_0x008060d4), 10)), (char*)(_itoa(silver, (char*)(&g_0x008060f4), 10)), (char*)(_itoa(copper, (char*)(&g_0x00806114), 10)), 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x005d65ab */ /* 0x005d65ab */ /* 0x005d65ab */;
        return;
    }

    out[0] = 0;
    memset(tmp, 0, 0x80);  // 0x005c6810

    if (plat > 0)
        sprintf(out, "%1d platinum", plat);  // 0x005c5f6c; 0x0060c9d0

    if (gold > 0) {
        if (plat != 0) {
            if (silver != 0)
                strcat(out, (char*)&g_0x0060c9cc);  // 0x005c63d0
            else if (copper != 0)
                strcat(out, (char*)&g_0x0060c9cc);  // 0x005c63d0
            else
                strcat(out, " and ");  // 0x005c63d0; 0x0060c9c4
        }
        sprintf(tmp, "%1d gold", gold);  // 0x005c5f6c; 0x0060c9b8
        strcat(out, tmp);  // 0x005c63d0
    }

    if (silver > 0) {
        if (plat != 0 || gold != 0) {
            if (copper != 0)
                strcat(out, (char*)&g_0x0060c9cc);  // 0x005c63d0
            else if (plat != 0 || gold != 0)
                strcat(out, " and ");  // 0x005c63d0; 0x0060c9c4
        }
        sprintf(tmp, "%1d silver", silver);  // 0x005c5f6c; 0x0060c9ac
        strcat(out, tmp);  // 0x005c63d0
    }

    if (copper > 0) {
        if (plat != 0 || silver != 0 || gold != 0)
            strcat(out, " and ");  // 0x005c63d0; 0x0060c9c4
        sprintf(tmp, "%1d copper", copper);  // 0x005c5f6c; 0x0060c9a0
        strcat(out, tmp);  // 0x005c63d0
    }
}
