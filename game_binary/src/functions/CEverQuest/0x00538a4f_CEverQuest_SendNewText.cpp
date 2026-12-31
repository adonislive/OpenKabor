#include "EQ_TextIO.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned int __cdecl strlen(const char*);          // 0x005c69d0 _strlen (the library_names.h prototype)
extern "C" int __cdecl strcmp(const char *, const char *);     // 0x005c6940 _strcmp (the library_names.h prototype)
extern "C" int __cdecl _stricmp(const char *, const char *);   // 0x005ca3d0 __stricmp (the library_names.h prototype)
extern "C" void __cdecl strcpy(char*, ...);                    // 0x005c63c0 _strcpy: the stand-in's variadic type kept under the real name -- the real prototype (also through a variadic cast) merges two calls' pops, 662 B vs 663 B
extern int g_0x0079975c; // best guess: g_zoneWeatherType
// 0x00538a4f CEverQuest::SendNewText
// variadic g_0x005c63c0 used DIRECT for message copy (flushes senderName defer); CAST to normal for other 7 calls

extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" unsigned char g_0x008092d8;
extern "C" char g_0x00798634;

extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

typedef void (__cdecl *StrcpyN)(char*, char*);


struct ChannelPacket1 {   // message 0x4107: Packets.h's ChannelMessage_Struct with room for the text (its message is variable-length); ChannelMessage_Struct's field names
    char targetname[64];
    char sender[64];
    short language;
    short chan_num;
    char unused_align132;
    char pad1;
    short skill_in_language;
    char message[2008];
    char trailingPad[37];
};

struct ChannelPacket2 {   // message 0x4133: Packets.h's snooptext with room for the text (its text is variable-length); snooptext's field names
    char snooper[64];
    char target[64];
    char source[64];
    short type;
    char text[2050];
};


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "EQ_Character.h"
#include "EQMisc.h"   // g_bNewUI
void CEverQuest::SendNewText(short channelType, char* targetName, char* messageText)   // 0x00538a4f
{
    char lastGroupMessage[2048];
    ChannelPacket2 pkt2;
    ChannelPacket1 pkt1;
    char isRepeat;
    char unused;

    if (g_bNewUI == 0 && g_pTextIO == 0) return;

    if (targetName == 0) {
        pkt1.targetname[0] = 0;
    } else {
        strcpy(pkt1.targetname, targetName);  // 0x005c63c0
    }

    char* senderName;
    if (channelType == 8
        && g_pTarget != 0
        && (char)g_pTarget->Type == 1
        && (char)g_pTarget->IsGameMaster == 0
        && g_pCharInfo->GetPCSpellAffect(0x4b, 0) != 0 // 0x004c69fe
        && g_pTarget != 0
        && (short)g_pTarget->PetOwnerSpawnId == (short)g_pSelf->SpawnId) {
        senderName = g_pTarget->Name;
    } else {
        senderName = g_pCharInfo->Name;
    }

    strcpy(pkt1.sender, senderName);  // 0x005c63c0
    strcpy(pkt1.message, messageText);  // 0x005c63c0
    unused = 0;
    DoPercentConvert(pkt1.message, 1 + (int)((char*)&unused - (char*)&unused));
    pkt1.chan_num = channelType;
    short lang = GetCurrentLanguage();
    pkt1.language = lang;
    pkt1.unused_align132 = 0;
    pkt1.skill_in_language = g_pCharInfo->Languages[lang];
    pkt1.skill_in_language -= (g_pCharInfo->Drunkness) >> 2;
    if (pkt1.skill_in_language < 0) pkt1.skill_in_language = 0;

    if ((char)g_pSelf->IsGameMaster) {
        pkt1.skill_in_language = 0x64;
    }
    if ((char)g_pSelf->IsGameMaster && g_0x0079975c != 0) {
        pkt1.skill_in_language |= (short)0xffff;
    }

    int len = strlen(pkt1.message) + 0x8d;  // 0x005c69d0
    send_message((int)&g_world, OP_ChannelMessage, (char*)&pkt1, (signed short)len, 1);   // 0x0054e51a

    isRepeat = 0;
    if (pkt1.chan_num == 2 && strcmp(pkt1.message, lastGroupMessage) == 0) {  // 0x005c6940
        isRepeat = 1;
    }
    strcpy(lastGroupMessage, pkt1.message);  // 0x005c63c0

    if (g_0x00798634 == 0) return;

    char* tname = &g_0x00798634;
    strcpy(pkt2.snooper, tname);  // 0x005c63c0
    ((StrcpyN)strcpy)(pkt2.source, g_pCharInfo->Name);  // 0x005c63c0; cast kept on purpose (measured): without it the code differs
    if (targetName == 0) {
        pkt2.target[0] = 0;
    } else {
        strcpy(pkt2.target, targetName);  // 0x005c63c0
    }
    strcpy(pkt2.text, pkt1.message);  // 0x005c63c0
    pkt2.type = channelType;
    int relayLen = strlen(pkt1.message) + 0xc7;  // 0x005c69d0
    if (isRepeat) return;
    if (_stricmp(pkt1.sender, tname) == 0 &&  // 0x005ca3d0
        _stricmp(pkt1.targetname, tname) == 0) return;  // 0x005ca3d0
    send_message((int)&g_world, OP_SnoopText, (char*)&pkt2, (signed short)relayLen, 1);   // 0x0054e51a
}
#pragma optimize("", on)
