// 0x00470e08 EQ_Main_truncateTextToWidth
// Our code's name. Mac's and PPC's formatText(const char*, short, short) is kept as a note: ours says what it does (it
// copies the text into TruncatedText until the given pixel width is reached in the given font).

#include <string.h>  // strlen (the real C runtime header)
#include "EQ_Main.h"
extern "C" int* g_0x00809444;
extern "C" int* g_0x00809448;
extern "C" int* g_0x0080944c;
extern "C" int* g_0x00809454;


char* EQ_Main::truncateTextToWidth(const char* text, short maxWidth, short fontId)   // 0x00470e08 (const char*, short, short: Mac's and PPC's formatText; was char*, short, int)
{
    int currentWidth = 0;

    TruncatedText[0] = 0;
    char* result = &TruncatedText[0];

    if (text != 0 && *text != 0 && maxWidth >= 0) {
        int* widths;
        short ftId = fontId;
        if (ftId != 10 && ftId != 12 && ftId != 14 && ftId != 16) {
            ftId = 14;
        }

        switch ((int)ftId) {
        case 10: widths = g_0x00809444; break;
        case 12: widths = g_0x00809448; break;
        case 16: widths = g_0x00809454; break;
        default: widths = g_0x0080944c; break;
        }

        short charIndex = 0;

        short textLen = strlen(text);  // 0x005c69d0
        while (charIndex < textLen) {
            if (currentWidth >= maxWidth) break;
            TruncatedText[charIndex] = text[charIndex];
            int* w = *(int* volatile*)&widths;
            currentWidth += w[(signed char)text[charIndex]];
            charIndex++;
        }
        TruncatedText[charIndex] = 0;
    }

    return result;
}
