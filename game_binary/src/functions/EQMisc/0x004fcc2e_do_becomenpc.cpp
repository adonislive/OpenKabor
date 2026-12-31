#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // _strnicmp, strlen (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
// 0x004fcc2e /becomenpc
// __cdecl command handler, EBX=zero cache, ESI=commandArgs/raceId, EDI=texture/World

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

int __cdecl find_utf8_character_start(char* p);   // find_utf8_character_start -- the definer's C++ declaration; 0x00556047
extern "C" int   UTF8_isdigit(char*, int);              // 0x00556124; UTF8_isdigit
extern "C" void  send_message(void*, int, void*, int, int);  // 0x0054e51a
void __cdecl do_height(EQPlayer* unused_a1, char* heightString);   // the definer's C++ declaration; 0x004f47b8

#include "CEverQuest.h"
#include "EQPMInfo.h"

#include "Packets.h"   // chngForm, BecomeNpcPacket
extern "C" char strings_YouCanOnlyChangePCs[];   // 0x0060cc28
extern "C" char strings_IsNowAbleToKillAnyoneOrBeKilledAsIfTheyW[];   // 0x0060cbbc


#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_becomenpc
// 0x004fcc2e
void do_becomenpc(EQPlayer* unused, char* commandArgs)
{
    char chatBuffer[512];
    char raceArg[64];
    char faceTextureArg[64];
    char textureArg[64];
    char headFeatureArg[64];
    char heightArg[64];
    char hairColorArg[64];
    char genderArg[64];
    BecomeNpcPacket becomeNpcPacket;
    chngForm packet;
    unsigned char hairColor = 0xff;
    unsigned char faceTexture = 0xff;
    unsigned char gender = GENDER_NEUTER;
    int texture = -1;

    if (passed_solo == 0 && passed_tutorial == 0) {
        if (*commandArgs == 0) {
            g_pEverQuest->dsp_chat(strings_YouCanOnlyChangePCs + 204); // 0x005380fd; 0x0060ccf4
            g_pEverQuest->dsp_chat(strings_YouCanOnlyChangePCs + 72); // 0x005380fd; 0x0060cc70
        } else {
            if (g_pTarget == 0) {
                g_pEverQuest->dsp_chat(strings_YouCanOnlyChangePCs + 28, 0xd, 1); // 0x00537f99; 0x0060cc44
            } else {
                short nameLength = (short)strlen(g_pTarget->Name);  // 0x005c69d0
                char* lastChar = ((char* (__cdecl*)(char*))find_utf8_character_start)(g_pTarget->Name + (nameLength - 1));   // 0x00556047 (called in this file's own char* (char*) form)
                if (g_pTarget->Type != 0 && UTF8_isdigit(lastChar, 0) != 0) {   // 0x00556124
                    g_pEverQuest->dsp_chat(strings_YouCanOnlyChangePCs, 0xd, 1); // 0x00537f99; 0x0060cc28
                    return;
                }
                {
                char* p;
                p = g_pEverQuest->GrabFirstWord(commandArgs, raceArg); // 0x00545aae
                p = g_pEverQuest->GrabFirstWord(p, genderArg); // 0x00545aae
                p = g_pEverQuest->GrabFirstWord(p, hairColorArg); // 0x00545aae
                p = g_pEverQuest->GrabFirstWord(p, faceTextureArg); // 0x00545aae
                p = g_pEverQuest->GrabFirstWord(p, textureArg); // 0x00545aae
                p = g_pEverQuest->GrabFirstWord(p, heightArg); // 0x00545aae
                g_pEverQuest->GrabFirstWord(p, headFeatureArg); // 0x00545aae

                int raceId = atoi(raceArg);  // 0x005c67f6
                if (genderArg[0] != 0) {
                    if (_strnicmp(genderArg, "M", (unsigned int)(1)) == 0) {  // 0x005d6660; 0x0060cc24
                        gender = GENDER_MALE;
                    } else if (_strnicmp(genderArg, "F", (unsigned int)(1)) == 0) {  // 0x005d6660; 0x0060cc20
                        gender = GENDER_FEMALE;
                    }
                }
                if (hairColorArg[0] != 0) {
                    hairColor = (unsigned char)atoi(hairColorArg);  // 0x005c67f6
                }
                if (faceTextureArg[0] != 0) {
                    faceTexture = (unsigned char)atoi(faceTextureArg);  // 0x005c67f6
                }
                if (textureArg[0] != 0) {
                    texture = atoi(textureArg);  // 0x005c67f6
                }

                packet.spawnid = g_pTarget->SpawnId;
                packet.beard = 0xff;
                packet.gender = gender;
                packet.texture = hairColor;
                packet.beardcolor = 0xff;
                packet.hairstyle = 0xff;
                packet.haircolor = 0xff;
                packet.size = 0xffffffff;
                packet.helmtexture = faceTexture;
                packet.race = (short)raceId;
                packet.face = (unsigned short)texture;

                send_message(&g_world, OP_Illusion, &packet, sizeof(packet), 1);   // 0x0054e51a

                char* raceDesc = g_pEverQuest->GetRaceDesc(raceId); // 0x0052db3a
                sprintf(chatBuffer, strings_IsNowAbleToKillAnyoneOrBeKilledAsIfTheyW + 72, g_pTarget->Name, raceDesc);  // 0x005c5f6c; 0x0060cc04
                g_pEverQuest->dsp_chat((char*)((int)chatBuffer), 0x111, 1); // 0x00537f99

                if (heightArg[0] != 0) {
                    do_height(g_pTarget, heightArg);   // 0x004f47b8
                }

                int hf;
                if (headFeatureArg[0] != 0) {
                    hf = atoi(headFeatureArg);  // 0x005c67f6
                } else {
                    hf = 0x41;
                }
                becomeNpcPacket.level = hf;
                g_pTarget->ActorInfo->BecomeNpcLevel = hf;
                becomeNpcPacket.spawn_id = g_pTarget->SpawnId;

                sprintf(chatBuffer, strings_IsNowAbleToKillAnyoneOrBeKilledAsIfTheyW, g_pTarget->Name);  // 0x005c5f6c; 0x0060cbbc
                g_pEverQuest->dsp_chat((char*)((int)chatBuffer), 0x111, 1); // 0x00537f99
                send_message(&g_world, OP_GMBecomeNPC, &becomeNpcPacket, sizeof(becomeNpcPacket), 1);   // 0x0054e51a
            }
            }
        }
    }
}
