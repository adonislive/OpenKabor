#include "CDisplay.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQWorldData.h"
// 0x004faf6c do_snow  __cdecl  (monster, weather command)

#include <stdlib.h>  // atoi (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (by address)
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)

// 0x7fxxxx funcptr globals -- dllimport recipe (SwapBody/renderDoll twins)
#include "EQGfx_Dx8.h"   // t3dGetPointerFromDictionary, t3dDestroyParticleCloud, t3dDefineParticleCloud

#include "EQMisc.h"
#include "Packets.h"   // weatherChgMsg
extern "C" int UTF8_strnicmp(char*, char*, int);// 0x00555db4; UTF8_strnicmp
extern "C" void send_message(int, int, void*, int, int);  // 0x0054e51a; send_message/OpCode

#include "CEverQuest.h"

#include "StringTable.h"
extern char strings_UnknownSpell[];   // 0x00608d8c (the block; uses below at offsets into it)
extern "C" char strings_SNOWCLOUD[];   // 0x0060cb64


// 0x004faf6c
void do_snow(EQPlayer* isForceToggle, char* commandArgs)   // 0x004faf6c (was g_0x004faf6c taking int, char* -- Mac / PPC: do_snow(EQPlayer*, char*))
{
    int snowIntensity;
    unsigned char sCloudColor[4];   // SnowSCloudDefinition's and SnowWCloudDefinition's
    unsigned char cloudColor[4];    // SnowCloudDefinition's
    float maxPos[3];
    float minPos[3];
    float rotation[3];
    float velocity[3];
    weatherChgMsg packet;   // the 0x418A message
    char firstWord[40];

    minPos[0] = -300.0f;
    minPos[1] = -300.0f;
    cloudColor[0] = 0xff;
    minPos[2] = 250.0f;
    cloudColor[1] = 0xff;
    cloudColor[2] = 0xff;
    maxPos[0] = 300.0f;
    maxPos[1] = 300.0f;
    sCloudColor[2] = 0xff;
    sCloudColor[1] = 0xff;
    maxPos[2] = 250.0f;
    sCloudColor[0] = 0xff;
    velocity[0] = 0.0f;
    velocity[1] = 0.0f;
    rotation[0] = 0.0f;
    velocity[2] = -1.0f;
    cloudColor[3] = 0;
    snowIntensity = 0;
    rotation[1] = 0.0f;
    rotation[2] = 0.0f;

    g_pEverQuest->GrabFirstWord(commandArgs, firstWord); // 0x00545aae

    if (is_number((char*)(firstWord)) != 0) {
        snowIntensity = atoi(firstWord);  // 0x005c67f6
    } else {
        if (UTF8_strnicmp(firstWord,   // 0x00555db4
                g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x007f9490; 0x00550efe
            snowIntensity = 1;
        }
    }

    if (isForceToggle != 0 && passed_solo == 0 && passed_tutorial == 0) {
        packet.rain = 0;
        packet.snow = 1;
        if (UTF8_strnicmp(firstWord,   // 0x00555db4
                g_pStringTable->getString(STR_OFF, 0), 3) == 0 // 0x007f9490; 0x00550efe
                || snowIntensity == 0) {
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_ASKING_ZONESERVER_TO_TURN_SNOW_OFF, 0)); // 0x007f9490; 0x00550efe
            packet.duration = 0;
            packet.severity = 0;
        } else {
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_ASKING_ZONESERVER_TO_TURN_SNOW_ON, 0)); // 0x007f9490; 0x00550efe
            packet.duration = 0x17 - g_pEQWorldData->Hour;
            packet.severity = 1;
        }
        send_message((int)&g_world, OP_Weather2, &packet, sizeof(packet), 1);   // 0x0054e51a
    } else {
        if (UTF8_strnicmp(firstWord,   // 0x00555db4
                g_pStringTable->getString(STR_KILL, 0), 4) == 0) { // 0x007f9490; 0x00550efe
            if (g_pDisplay->SnowActive != 0) {
                g_pDisplay->StopWeather(2, 0); // 0x004ac00d
                t3dDestroyParticleCloud(g_pDisplay->World, &g_pDisplay->SnowCloud);   // 0x007f995c
                t3dDestroyParticleCloud(g_pDisplay->World, &g_pDisplay->SnowWCloud);   // 0x007f995c
                t3dDestroyParticleCloud(g_pDisplay->World, &g_pDisplay->SnowSCloud);   // 0x007f995c
                g_pDisplay->SnowActive = 0;
            }
        } else {
            if (UTF8_strnicmp(firstWord,   // 0x00555db4
                    g_pStringTable->getString(STR_OFF, 0), 3) == 0 // 0x007f9490; 0x00550efe
                    || snowIntensity == 0) {
                if (g_pDisplay->SnowActive != 0) {
                    g_pDisplay->StopWeather(2, 1); // 0x004ac00d
                }
            } else {
                if (g_pDisplay->SnowActive == 0) {
                    g_pDisplay->StartWeather(2, 1); // 0x004abf73
                    g_pDisplay->SnowSCloudDefinition = t3dDefineParticleCloud(   // 0x007f97e0
                        g_pDisplay->World, strings_SNOWCLOUD + 24, 1, 0x2100, 1000,   // 0x0060cb7c
                        0.0f, 0, 0, 0, 0, 0,
                        minPos, maxPos, rotation, 0.0f, 0.0f, 500,
                        100.0f, -1, 1.0f, sCloudColor, 0);
                    g_pDisplay->SnowWCloudDefinition = t3dDefineParticleCloud(   // 0x007f97e0
                        g_pDisplay->World, strings_SNOWCLOUD + 12, 1, 0x2100, 1000,   // 0x0060cb70
                        0.0f, 0, 0, 0, 0, 0,
                        minPos, maxPos, rotation, 0.0f, 0.0f, 200,
                        100.0f, -1, 3.0f, sCloudColor, 0);
                    g_pDisplay->SnowSprite =
                        t3dGetPointerFromDictionary(g_pDisplay->World, strings_UnknownSpell + 80);   // 0x007f9a24; 0x00608ddc
                    g_pDisplay->SnowCloudDefinition = t3dDefineParticleCloud(   // 0x007f97e0
                        g_pDisplay->World, strings_SNOWCLOUD, 3, 0x20ba, 1500,   // 0x0060cb64
                        0.0f, 0, 0, 0, 0, 0,
                        minPos, maxPos, velocity, 0.0f, 0.0f, 15000,
                        50.0f, 5, 0.25f, cloudColor, g_pDisplay->SnowSprite);
                }
            }
        }
    }
}
