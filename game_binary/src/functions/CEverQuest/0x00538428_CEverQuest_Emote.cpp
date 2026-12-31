#include "EQ_PC.h"
#include "Packets.h"   // the constants this file now names
#include "EQMisc.h"   // g_ChatDisabled
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0

// 0x00538428 CEverQuest::Emote
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

#include "CEverQuest.h"
#pragma pack(push, 2)
struct EmotePkt { short id; char text[1026]; };   // message 0x4015: Packets.h's idText with room for the text (idText's text is variable-length, so it can't be the local); idText's names
#pragma pack(pop)
extern "C" char strings_ASpellIcons[];   // 0x005fb6f4 (the block; uses below at offsets into it)
void CEverQuest::Emote()   // 0x00538428
{
    if g_ChatDisabled return;   // 0x007985f1
    char buf[512];
    sprintf(buf, strings_ASpellIcons + 16, InputBuffer);  // 0x005c5f6c; 0x005fb704
    DoPercentConvert(buf, 1);
    EmotePkt pkt;
    pkt.id = GetCurrentLanguage();
    strcpy(pkt.text, buf);  // 0x005c63c0
    send_message((int)&g_world, OP_Emote, &pkt, 0x402, 1);   // 0x0054e51a
    sprintf(buf, "%s %s",  // 0x005c5f6c; 0x005fc4c4
        g_pEverQuest->trimName(g_pCharInfo->Name), // 0x00537d39
        InputBuffer);
    dsp_chat(buf, 0x13a, 1);
}
