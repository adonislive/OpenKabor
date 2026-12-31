#include "EQPlayer.h"
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
#include <string.h>  // strcpy, strlen, strncpy (the real C runtime header)
extern int g_0x0063d3ac; // FontArial12
// 0x00484eee EQ_Main_displayUserText
// Mac (__ZN7EQ_Main15displayUserTextEv) and PPC (displayUserText__7EQ_MainFv) name it; ours was DrawPlayerInfoText. It prints
// the inspected player's title, guild and the message that player wrote (g_InspectMessage for oneself, else InspectText),
// wrapped. Caller: draw 0x00454aa1 (twice).
// member function, ECX=this (this=ESI), void(void), 0x100c frame -> auto __chkstk

extern "C" int g_0x00809448;   // glyph width table (value = ptr)
extern "C" char g_0x0062ffe0;  // EmptyStringValue base
#include "Packets.h"   // guild_dat, the guild table's record
extern "C" char g_0x007f9c94[];  // guild_dat::name of the guild table's first record (the table is placed as two symbols; see GetPlayerGuildName 0x0054c7e1)


#include "EQ_TextO.h"
#include "EQ_Main.h"
#include "EQMisc.h"   // g_ScreenMode


void EQ_Main::displayUserText()   // 0x00484eee
{
    char descriptionBuffer[2048];
    char textBuffer[2048];
    int textPosX;
    int textPosY;
    int textLength;
    int currentLine;
    int charIndex;
    int lineWidth;

    int zero = 0;
    currentLine = zero;
    textPosX = 0x217;
    textPosY = 0xf0;
    if (g_ScreenMode == 2) {
        InitializeOverlayProperties_t* fd = &InventoryWin;
        textPosX = fd->X;
        textPosX += 0xa0;
        int* pd = &fd->Changed; *pd = zero;
        textPosY = fd->Y;
        fd->Changed = zero;
        textPosY += 0xb9;
    }
    if (InspectTitle[0] != 0) {
        strcpy(textBuffer, InspectTitle);  // 0x005c63c0
        if (strlen(textBuffer) > 0x10)  // 0x005c69d0
            textBuffer[0x10] &= 0;
        g_pTextO->WriteTextHD(textBuffer, textPosX, textPosY, 0xa, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
    }
    int inspected = (int)InspectTarget;
    if (inspected != 0) {
        short g = ((EQPlayer*)inspected)->GuildId;
        if (g >= 0) {
            strcpy(textBuffer, ((guild_dat*)(g_0x007f9c94 - 4))[g].name);  // 0x005c63c0
            if (strlen(textBuffer) > 0x10)  // 0x005c69d0
                textBuffer[0x10] &= 0;
            g_pTextO->WriteTextHD(textBuffer, textPosX, textPosY + 0xf, 0xa, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
        }
    }
    if (InspectSpawnId == (short)g_pSelf->SpawnId)
        strcpy(descriptionBuffer, g_InspectMessage);  // 0x007F69FA; 0x005c63c0
    else
        strcpy(descriptionBuffer, InspectText);  // 0x005c63c0
    textLength = (int)strlen(descriptionBuffer);  // 0x005c69d0
    lineWidth ^= lineWidth;
    charIndex = lineWidth;
    if ((short)textLength > lineWidth) {
        do {
            if ((short)textLength > 0) {
            if (lineWidth > 0x55) {
                int breakPos = (short)charIndex;
                short spacePos = 0;
                lineWidth = breakPos - 10;
                if (breakPos > lineWidth) {
                    do {
                        if (spacePos == 0 && descriptionBuffer[breakPos] == ' ')
                            spacePos = (short)(breakPos + 1);
                        breakPos = breakPos - 1;
                    } while (lineWidth < breakPos);
                    if (spacePos == 0)
                        spacePos = (short)charIndex;
                } else {
                    spacePos = (short)charIndex;
                }
                strcpy(textBuffer, &g_0x0062ffe0);  // 0x005c63c0
                int copyLength = spacePos;
                strncpy(textBuffer, descriptionBuffer, (unsigned int)copyLength);  // 0x005c6f90
                textBuffer[copyLength] &= 0;
                strcpy(descriptionBuffer, descriptionBuffer + copyLength);  // 0x005c63c0
                lineWidth = 0;
                charIndex = lineWidth;
                textLength = (int)strlen(descriptionBuffer);  // 0x005c69d0
                g_pTextO->WriteTextHD(textBuffer, textPosX, ((short)currentLine + 2) * 0xf + textPosY, 0xa, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
                currentLine = currentLine + 1;
            }
            char c = descriptionBuffer[(short)charIndex];
            if (c > 0)
                lineWidth += *(int*)(g_0x00809448 + c * 4);
            charIndex = charIndex + 1;
            } else {
                break;
            }
        } while ((short)charIndex < (short)textLength);
    }
    if (strlen(descriptionBuffer) > 0) {  // 0x005c69d0
        g_pTextO->WriteTextHD(descriptionBuffer, textPosX, ((short)currentLine + 2) * 0xf + textPosY, 0xa, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
        currentLine = currentLine + 1;
    }
    g_InspectLineCount = (short)currentLine;   // 0x007f69f8
}
