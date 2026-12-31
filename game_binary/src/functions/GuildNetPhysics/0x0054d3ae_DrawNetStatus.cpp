#include <stdio.h>  // sprintf (the real C runtime header)
#include "CDisplay.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0054d3ae DrawNetStatus


extern "C" __declspec(dllimport) int __stdcall timeGetTime();             // 0x005e32c8 GetTime (indirect)
extern const double g_0x005e8dd0;   // 0x005e8dd0 .rdata 45.0 (const: the binary holds it in .rdata; defined in GuildNetPhysics_data.cpp)
extern const double g_0x005e8dd8;   // 0x005e8dd8 .rdata 35.0 (const; defined in GuildNetPhysics_data.cpp)
extern const float g_0x005e8de0;   // 0x005e8de0 .rdata 0.015625f (const; defined in GuildNetPhysics_data.cpp)
#include "EQMisc.h"   // g_FontArial14
extern int g_0x0063d3b0; // FontArial14
#include "EQGfx_Dx8.h"   // t3dOverlayClear

// connection_get_perf_stats 0x0055ecd0 (rdplib.h)
extern "C" unsigned char countSetBits(unsigned __int64 data); // 0x0054d380; countSetBits
void __cdecl DrawPacketLossBar(int handle, unsigned short x, unsigned short y, unsigned int col, unsigned __int64 mask, int dir, unsigned int color);   // DrawPacketLossBar -- the definer's C++ declaration; 0x0054d1a8

// Mac's unsigned short xOffset and yOffset (__Z13DrawNetStatusP14T3D_tagOVERLAYttttP12connection_ttyj) were tried:
// the function came out 1 byte longer, 0 of 4; they stay int. The first argument stays int, as DrawPacketLossBar's (0x0054d1a8).
void __cdecl DrawNetStatus(int uiContext, int xOffset, int yOffset, unsigned short xPosition, unsigned short yPosition, connection_t* worldId, unsigned short inputRateIndex, unsigned __int64 packetData, unsigned int arg9)   // 0x0054d3ae
   // 1 unused trailing parameter(s): every caller passes 10 (cdecl, caller cleans up) -
{
    char textBuffer[80];
    perf_stats_t perfStats;
    unsigned int counter;
    unsigned int currentTimeMs;
    unsigned __int64 packetLossData;
    float dataPercent;

    if (uiContext != 0 && g_pDisplay != 0) {
        currentTimeMs = timeGetTime(); // 0x005e32c8
        connection_get_perf_stats((connection_t*)worldId, &perfStats);   // 0x0055ecd0
        unsigned int elapsed = currentTimeMs - perfStats.time_last_arrival;
        counter = *(unsigned int*)&perfStats.highest_seqnum_received;   // label: read with its padding word, as the original reads it (only its low 16 bits are used)
        packetLossData = perfStats.recent_seqnum_history;
        if (elapsed > perfStats.last_rt_time + 500) {
            unsigned int n = (elapsed - perfStats.last_rt_time) / 500;
            packetLossData <<= n;
            counter += n;
        }

        float lossPercent = (1.0f - countSetBits(packetLossData) * g_0x005e8de0) * 100.0f;   // 0x0054d380; 0x005e780c, 0x005e853c
        dataPercent = (1.0f - countSetBits(packetData) * g_0x005e8de0) * 100.0f;   // 0x0054d380; 0x005e780c, 0x005e853c
        t3dOverlayClear(uiContext, 0xff00ff);   // 0x007f9a80

        short textColor;
        if (perfStats.last_rt_time < 600)
            textColor = 0xe;
        else
            textColor = (short)(((perfStats.last_rt_time < 900) ? 2 : 0) + 0xd);

        sprintf(textBuffer, "%3d", perfStats.last_rt_time);  // 0x005c5f6c; 0x0061b128
        int textY = (short)yOffset + yPosition;
        int nextX = xOffset;
        CDisplay::WriteTextHD2(textBuffer, (short)nextX + xPosition, textY, textColor, g_FontArial14); // 0x0063d3b0; 0x004aa5aa

        short statusColor;
        if (lossPercent < g_0x005e8dd8) statusColor = 0xe;
        else if (lossPercent < g_0x005e8dd0) statusColor = 0xf;
        else statusColor = 0xd;
        int colorCode = statusColor;

        DrawPacketLossBar(uiContext, nextX, yOffset + 0xe, (unsigned short)counter % 8, packetLossData, 1, colorCode);   // 0x0054d1a8
        nextX += 0x20;
        sprintf(textBuffer, "%2.1f%%", (double)lossPercent);  // 0x005c5f6c; 0x0061b120
        CDisplay::WriteTextHD2(textBuffer, (short)nextX + xPosition, textY, colorCode, g_FontArial14); // 0x0063d3b0; 0x004aa5aa
        nextX += 0x20;

        if (currentTimeMs - perfStats.time_last_arrival < 15000) {
            if (dataPercent < g_0x005e8dd8) statusColor = 0xe;
            else if (dataPercent < g_0x005e8dd0) statusColor = 0xf;
            else statusColor = 0xd;
            sprintf(textBuffer, "%2.1f%%", (double)dataPercent);  // 0x005c5f6c; 0x0061b120
            colorCode = statusColor;
            CDisplay::WriteTextHD2(textBuffer, (short)nextX + xPosition, textY, colorCode, g_FontArial14); // 0x0063d3b0; 0x004aa5aa
            DrawPacketLossBar(uiContext, nextX, yOffset + 0xe, inputRateIndex % 8, packetData, -1, colorCode);   // 0x0054d1a8
            nextX += 0x20;
        }
        sprintf(textBuffer, "%3d", arg9);  // 0x005c5f6c; 0x0061b128
        CDisplay::WriteTextHD2(textBuffer, (short)nextX + xPosition, textY, colorCode, g_FontArial14); // 0x0063d3b0; 0x004aa5aa
    }
}
