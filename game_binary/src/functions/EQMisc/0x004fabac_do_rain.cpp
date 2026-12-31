#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQWorldData.h"
#include <string.h>  // _strnicmp (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
// 0x004fabac do_rain

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

#include "EQGfx_Dx8.h"   // t3dGetPointerFromDictionary, t3dDestroyParticleCloud, t3dDefineParticleCloud

#include "EQMisc.h"
#include "Packets.h"   // weatherChgMsg
extern "C" int __cdecl UTF8_strnicmp(char*, char*, int);   // 0x00555db4
extern "C" void __cdecl send_message(void*, int, char*, int, int);   // 0x0054e51a


#include "StringTable.h"

#include "CEverQuest.h"



// 0x004fabac
void do_rain(EQPlayer* isSystemCall, char* commandArg)   // 0x004fabac (was g_0x004fabac taking int, char* -- Mac / PPC: do_rain(EQPlayer*, char*))
{
    int rainIntensity;
    unsigned char color[4];   // r, g, b
    float maxPos[3];
    float minPos[3];
    float rotation[3];
    float velocity[3];
    weatherChgMsg packet;   // the 0x418A message
    char firstWord[40];

    minPos[0] = -225.0f;   // minX
    minPos[1] = -225.0f;   // minY
    minPos[2] = 250.0f;    // minZ
    maxPos[0] = 225.0f;    // maxX
    maxPos[1] = 225.0f;   // maxY
    velocity[2] = -2.0f;     // velocityZ
    maxPos[2] = 250.0f;   // maxHeight
    rainIntensity = 0;
    velocity[0] = 0.0f;      // velocityX
    color[2] = 0x80;  // blue
    color[1] = 0x80;  // green
    velocity[1] = 0.0f;      // velocityY
    color[0] = 0x80;  // red
    rotation[0] = 0.0f;      // rotX
    rotation[1] = 0.0f;      // rotY
    rotation[2] = 0.0f;      // rotZ

    g_pEverQuest->GrabFirstWord(commandArg, firstWord); // 0x00545aae

    if (is_number((char*)(firstWord)) != 0) {
        rainIntensity = atoi(firstWord);  // 0x005c67f6
    } else {
        if (UTF8_strnicmp(firstWord,   // 0x00555db4
                         g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x007f9490; 0x00550efe
            rainIntensity = 1;
        }
    }

    if (isSystemCall != 0 && passed_solo == 0 && passed_tutorial == 0) {
        packet.rain = 1;
        packet.snow = 0;
        if (_strnicmp(firstWord,  // 0x005d6660
                         g_pStringTable->getString(STR_OFF, 0), 3) != 0 // 0x007f9490; 0x00550efe
            && rainIntensity != 0) {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ASKING_ZONESERVER_TO_TURN_RAIN_ON, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            packet.duration = 0x17 - g_pEQWorldData->Hour;
            packet.severity = 1;
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_ASKING_ZONESERVER_TO_TURN_RAIN_OFF, 0)); // 0x007f9490; 0x00550efe ; 0x005380fd
            packet.duration = 0;
            packet.severity = 0;
        }
        send_message(&g_world, OP_Weather2, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
    } else if (UTF8_strnicmp(firstWord,   // 0x00555db4
                             g_pStringTable->getString(STR_KILL, 0), 4) == 0) { // 0x007f9490; 0x00550efe
        if (g_pDisplay->RainActive != 0) {
            g_pDisplay->StopWeather(1, 0); // 0x004ac00d
            t3dDestroyParticleCloud(g_pDisplay->World, &g_pDisplay->RainCloud);   // 0x007f995c
            t3dDestroyParticleCloud(g_pDisplay->World, &g_pDisplay->RainWCloud);   // 0x007f995c
            t3dDestroyParticleCloud(g_pDisplay->World, &g_pDisplay->RainSCloud);   // 0x007f995c
            g_pDisplay->RainActive = 0;
        }
    } else if (UTF8_strnicmp(firstWord,   // 0x00555db4
                             g_pStringTable->getString(STR_OFF, 0), 3) == 0 // 0x007f9490; 0x00550efe
               || rainIntensity == 0) {
        if (g_pDisplay->RainActive != 0) {
            g_pDisplay->StopWeather(1, 1); // 0x004ac00d
        }
    } else if (g_pDisplay->RainActive == 0) {
        g_pDisplay->StartWeather(1, 1); // 0x004abf73
        int handle = t3dDefineParticleCloud(   // 0x007f97e0
            g_pDisplay->World,
            "RAINS_CLOUD", 1, 0x2100, 1000,   // 0x0060cb58
            0.0f, 0, 0, 0, 0, 0,
            &minPos[0], &maxPos[0], &rotation[0],
            0.0f, 0.0f, 200,
            100.0f, -1, 1.0f, &color[0], 0);
        g_pDisplay->RainSCloudDefinition= handle;
        int rainRingSprite = t3dGetPointerFromDictionary(g_pDisplay->World, "I_RAINRINGSPRITE");   // 0x007f9a24; 0x0060cb44
        g_pDisplay->RainRingSprite= rainRingSprite;
        int handle2 = t3dDefineParticleCloud(   // 0x007f97e0
            g_pDisplay->World,
            "RAINW_CLOUD", 4, 0x2100, 1000,   // 0x0060cb38
            0.0f, 0, 0, 0, 0, 0,
            &minPos[0], &maxPos[0], &rotation[0],
            0.0f, 0.0f, 500,
            100.0f, -1, 3.0f, (unsigned char*)0,
            g_pDisplay->RainRingSprite);
        g_pDisplay->RainWCloudDefinition= handle2;
        int handle3 = t3dDefineParticleCloud(   // 0x007f97e0
            g_pDisplay->World,
            "RAIN_CLOUD", 2, 0x203a, 1000,   // 0x0060cb2c
            0.0f, 0, 0, 0, 0, 0,
            &minPos[0], &maxPos[0], &velocity[0],
            0.0f, 0.0f, 2000,
            100.0f, 3, 1.0f, (unsigned char*)0, 0);
        g_pDisplay->RainCloudDefinition= handle3;
    }
}
