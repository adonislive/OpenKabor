#include <string.h>  // strlen (the real C runtime header)
extern int g_0x006256e8; // uiWindowWidth
extern int g_0x0063b38c; // line width accumulator
// 0x0049ba35 EQ_TextIO_add_text
// Mac (__ZN9EQ_TextIO8add_textEPcsi) and PPC (add_text__9EQ_TextIOFPcsi) name it, the same signature; ours was
// ProcessTextWithWordWrapping. It adds a chat text: it stores it as a raw line (AddNewRawTextLine 0x0049bd27) and wraps
// it into display lines (0x0049bba5). Callers: dsp_chat 0x00537f99 and UpdateBufferFromRawTextLines 0x0049bca4.
// __thiscall, 3 stack params, RET 0xc

extern "C" int* g_0x00809448;   // ARIAL12
extern "C" int* g_0x0080944c;   // ARIAL14
extern "C" int* g_0x00809450;   // ARIAL15
extern "C" int* g_0x00809454;   // ARIAL16
extern "C" int* g_0x00809458;   // ARIAL20


#include "EQ_TextIO.h"
#include "EQMisc.h"   // g_ScreenMode

void EQ_TextIO::add_text(char* textBuffer, short textColor, int shouldPreprocess)   // 0x0049ba35
{
    NeedsRedraw = 1;
    g_0x0063b38c = 0;
    if (textBuffer != 0) {
        if (shouldPreprocess != 0) {
            AddNewRawTextLine(textBuffer, textColor); // 0x0049bd27
        }
        short textLength = (short)strlen(textBuffer);  // 0x005c69d0
        int currentPos = 0;
        int* fontWidthTable = g_0x0080944c;  // ARIAL14 default
        if (g_ScreenMode == 2) {
            switch (g_ChatFontSize) {
            case 0: fontWidthTable = g_0x00809448; break;
            case 1: fontWidthTable = g_0x0080944c; break;
            case 2: fontWidthTable = g_0x00809450; break;
            case 3: fontWidthTable = g_0x00809454; break;
            case 4: fontWidthTable = g_0x00809458; break;
            case 5: fontWidthTable = g_0x00809458; break;
            }
        }
        char* currentText = textBuffer;
        int isNewLine;
        while ((short)(currentPos + (int)((char*)&currentPos - (char*)&currentPos)) < textLength) {
            {
                if (textLength <= 0) return;
                int lineLimit;
                if (currentText == textBuffer) {
                    lineLimit = g_0x006256e8;
                    isNewLine = 0;
                } else {
                    isNewLine = 1;
                    lineLimit = g_0x006256e8 - fontWidthTable[0x20] * 4;
                }
                if (g_0x0063b38c > lineLimit) {
                    int searchIndex = *(short*)&currentPos;
                    short breakPos;
                    int bound = (breakPos = 0, searchIndex - 10);
                    if (searchIndex > bound) {
                        do {
                            if (searchIndex > -1 && breakPos == 0 &&
                                *(char*)(searchIndex + (int)currentText) == ' ') {
                                breakPos = (short)(searchIndex + 1);
                            }
                            searchIndex--;
                        } while (bound < searchIndex);
                        if (breakPos == 0) {
                            searchIndex = *(volatile int*)&currentPos;
                        breakPos = (short)(searchIndex - 1);
                        }
                    } else {
                        searchIndex = *(volatile int*)&currentPos;
                        breakPos = (short)(searchIndex - 1);
                    }
                    new_line(currentText, breakPos, isNewLine, textColor, shouldPreprocess); // 0x0049bba5
                    g_0x0063b38c = 0;
                    *(int*)((char*)&currentPos + ((char*)&currentPos - (char*)&currentPos)) = 0;
                    currentText = currentText + breakPos;
                    textLength = (short)strlen(currentText);  // 0x005c69d0
                }
                char character = currentText[(short)currentPos];
                if (character > 0) {
                    g_0x0063b38c += fontWidthTable[character];
                }
                currentPos = currentPos + 1;
            }
        }
        if (textLength > 0) {
            new_line(currentText, textLength, isNewLine, textColor, shouldPreprocess); // 0x0049bba5
        }
    }
}
