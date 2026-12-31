#include <string.h>  // strcpy, strlen, strncpy (the real C runtime header)
#include "EQMisc.h"   // g_FontArial14
extern int g_0x0063d3b0; // best guess: EQ_POINTER_FONT_ARIAL14
extern "C" int g_0x0080944c;
extern "C" char g_0x0062ffe0;


#include "EQ_TextO.h"


#include "EQ_Requestor.h"
void EQ_Requestor::DrawText()   // 0x004968ee
{
    char segment[256];
    char line[256];
    int width = 0;
    struct { int threshold; int yBase; } sa;
    struct { int lineY; int xCoord; } sb;
    int lineNum = 0;
    int charIdx;
    short count;

    strcpy(line, Message);  // 0x005c63c0
    count = (short)strlen(line);  // 0x005c69d0
    if (RequestType == 0x14) {
        *(volatile int*)&charIdx = 0;
        sa.threshold = 0xac;
        sb.xCoord = (int)((float)DestRect[0] + 14.0f);   // 0x005e7978
    } else {
        *(volatile int*)&charIdx = 0;
        sa.threshold = 0x8e;
        sb.xCoord = (int)((float)DestRect[0] + 16.0f);   // 0x005e7974
    }
    sa.yBase = (int)((float)DestRect[1] + 12.0f);   // 0x005e44d0

    if (0 < count) {
        do {
            if (0 < count) {
            if (width > sa.threshold) {
                int index = (short)charIdx;
                short breakPos = 0;
                width = index - 10;
                if (index > width) {
                    do {
                        if (breakPos == 0 && line[index] == ' ')
                            breakPos = (short)(index + 1);
                        index = index - 1;
                    } while (width < index);
                    count = breakPos;
                    if (breakPos == 0)
                        goto LAB_setidx;
                } else {
LAB_setidx:
                    count = (short)charIdx;
                }
                strcpy(segment, &g_0x0062ffe0);  // 0x005c63c0
                strncpy(segment, line, (unsigned int)count);  // 0x005c6f90
                segment[count] = 0;
                strcpy(line, line + count);  // 0x005c63c0
                width = 0;
                charIdx = 0;
                count = (short)strlen(line);  // 0x005c69d0
                sb.lineY = (short)lineNum * 0xf;
                {
                    float fy = (float)sb.lineY;
                    int* pw = &sa.yBase;
                    g_pTextO->WriteTextHD(segment, sb.xCoord, (int)(fy + *pw), 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
                }
                lineNum = lineNum + 1;
            }
            if (line[(short)charIdx] > 0) {
                width = width + ((int*)g_0x0080944c)[line[(short)charIdx]];
            }
            charIdx = charIdx + 1;
            } else {
                break;
            }
        } while ((short)charIdx < count);
    }
    if (strlen(line) > 0) {  // 0x005c69d0
        {
            strcpy(segment, line);  // 0x005c63c0
            sb.lineY = (short)lineNum * 0xf;
            float fy = (float)sb.lineY;
            int* pw = &sa.yBase;
            g_pTextO->WriteTextHD(segment, sb.xCoord, (int)(fy + *pw), 10, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
        }
    }
}
