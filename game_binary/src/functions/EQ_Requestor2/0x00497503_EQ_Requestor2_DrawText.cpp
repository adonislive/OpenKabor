#include <string.h>  // strcpy, strlen, strncpy (the real C runtime header)
#include "EQMisc.h"   // g_FontArial14
extern int g_0x0063d3b0; // best guess: EQ_POINTER_FONT_ARIAL14
// 0x00497503 -- w12.  THE ASSUMPTION THAT WAS WRONG ALL ALONG:
// "the [ebp-8] store at +0xd1 is a DEAD store that must be forced alive with an
//  out-of-bounds aliased array write, and `i = 0` is a separate statement at the END."
//
// The byte-exact sibling 0x004968ee refutes it: at 00496a00 it emits
//     004969fd  33 ff      xor edi,edi        ; width = 0
//     00496a00  89 7d fc   mov [ebp-4],edi    ; charIdx = 0   <- THE COUNTER RESET
// i.e. the counter reset is a STORE that reuses width's zero register, placed immediately
// after `width = 0` and BEFORE the strlen -- precisely where this function has +0xd1.
// So the "dead" store IS `i = 0`; it is spilled across the two calls, and +0x109
// `mov edx,esi` is c2 recovering i into its register from the still-live zero in ESI
// rather than reloading [ebp-8].  Drop the fake aliased store, put `i = 0` in the
// sibling's position, and the frame stays 0x208 because [ebp-8] is i's slot.
extern "C" char  g_0x0062ffe0;
extern "C" int*  g_0x0080944c;


#include "EQ_TextO.h"


#include "EQ_Requestor2.h"
void EQ_Requestor2::DrawText()   // 0x00497503
{
    char line[256];
    char text[256];
    short lineNum;

    lineNum = 0;
    strcpy(text, Text);  // 0x005c63c0
    short len = (short)strlen(text);  // 0x005c69d0
    int width = 0;
    short i = 0;
    while (i < len) {
        if (len <= 0) break;
        if (0x8e < width) {
            int j = (int)i;
            short breakPos = 0;
            int lo = j - 10;
            while (j > lo) {
                if (j > lo) {
                    if (breakPos == 0 && text[j] == ' ') {
                        breakPos = (short)(j + 1);
                    }
                }
                j = j - 1;
            }
            if (breakPos == 0) {
                breakPos = i;
            }
            strcpy(line, &g_0x0062ffe0);  // 0x005c63c0
            int count = (int)breakPos;
            strncpy(line, text, count);  // 0x005c6f90
            line[count] = '\0';
            strcpy(text, text + count);  // 0x005c63c0
            width = 0;
            i = 0;
            len = (short)strlen(text);  // 0x005c69d0
            g_pTextO->WriteTextHD(line, 0x97, lineNum * 0xf + 0x41, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
            lineNum = lineNum + 1;
        }
        char character = text[i];
        if ('\0' < character) {
            width = width + g_0x0080944c[character];
        }
        i = i + 1;
    }
    if (strlen(text) > 0) {  // 0x005c69d0
        strcpy(line, text);  // 0x005c63c0
        g_pTextO->WriteTextHD(line, 0x97, lineNum * 0xf + 0x41, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
    }
}
