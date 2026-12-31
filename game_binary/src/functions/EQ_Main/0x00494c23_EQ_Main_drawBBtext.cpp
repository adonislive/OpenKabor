#include <string.h>  // strcpy, strlen, strncpy, strcat (the real C runtime header)
#include "EQMisc.h"   // g_FontArial12
extern int g_0x0063d3ac; // FontArial12 (pass value)
// 0x00494c23 EQ_Main_drawBBtext
// Mac (__ZN7EQ_Main10drawBBtextEv) and PPC (drawBBtext__7EQ_MainFv) name it; ours: RenderTextWithWordWrap. It wraps
// and draws the bulletin board's body (BoardBody, counting BoardBodyLines). Caller: EQ_Main::draw 0x00454aa1 (twice).

extern "C" int g_0x0062ffe0;   // EmptyStringValue (string, pass &)
extern "C" int g_0x00809448;   // glyph width table base pointer


#include "EQ_TextO.h"
#include "EQ_Main.h"
static inline int lenchk_c23(short idx, short n) { return idx >= n; }

void EQ_Main::drawBBtext()   // 0x00494c23
{
    int lineCount;
    short charIndex;
    char remainingText[2048];
    char currentLine[2048];

    int currentLineWidth = 0;
    BoardBodyLines = 0;
    lineCount = 0;
    strcpy(remainingText, BoardBody);  // 0x005c63c0
    short textLength = (short)strlen(remainingText);  // 0x005c69d0
    charIndex = 0;
    switch (textLength > 0) {
    case 0:
        break;
    default:
        do {
            switch (textLength > 0) {
            case 0:
                goto loopdone;
            default:
            if (textLength > 0) {
            if (currentLineWidth > 400) {
                int searchIndex = charIndex;
                short spacePosition = 0;
                int limit = searchIndex - 10;
                if (searchIndex > limit) {
                    do {
                        if (spacePosition == 0 && remainingText[searchIndex] == ' ')
                            spacePosition = (short)(searchIndex + 1);
                        searchIndex--;
                    } while (limit < searchIndex);
                    if (spacePosition == 0)
                        goto lab_cad;
                }
                else {
                lab_cad:
                    spacePosition = charIndex;
                }
                strcpy(currentLine, (const char*)&g_0x0062ffe0);  // 0x005c63c0
                unsigned int copyLength = (unsigned int)spacePosition;
                strncpy(currentLine, remainingText, copyLength);  // 0x005c6f90
                currentLine[copyLength] = 0;
                strcpy(remainingText, remainingText + copyLength);  // 0x005c63c0
                currentLineWidth = 0;
                charIndex = 0;
                textLength = (short)strlen(remainingText);  // 0x005c69d0
                if (BoardEditingSubject == 0 && CurrentScreen != '\n')
                    g_pTextO->WriteTextHD(currentLine, 0x4b, ((short)lineCount + 10) * 0xf, 4, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
                else
                    g_pTextO->WriteTextHD(currentLine, 0x4b, ((short)lineCount + 10) * 0xf, 0, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
                lineCount++;
            }
            char character = remainingText[charIndex];
            if (character > 0) {
                currentLineWidth += *(int*)(g_0x00809448 + character * 4);
                charIndex = (short)(charIndex + 1);
            }
            else {
                charIndex = (short)(charIndex + 1);
            }
        }
        }
        } while (charIndex < textLength);
    loopdone: ;
    }
    if ((unsigned int)strlen(remainingText) > 0) {  // 0x005c69d0
        if (CurrentScreen == '\n') {
            strcpy(currentLine, remainingText);  // 0x005c63c0
        } else {
            strcpy(currentLine, remainingText);  // 0x005c63c0
            strcat(currentLine, "_");  // 0x005c63d0; 0x00600208 "_"
        }
        if (BoardEditingSubject == 0 && CurrentScreen != '\n')
            g_pTextO->WriteTextHD(currentLine, 0x4b, ((short)lineCount + 10) * 0xf, 4, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
        else
            g_pTextO->WriteTextHD(currentLine, 0x4b, ((short)lineCount + 10) * 0xf, 0, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
        lineCount++;
    }
    BoardBodyLines = (char)lineCount;
}
