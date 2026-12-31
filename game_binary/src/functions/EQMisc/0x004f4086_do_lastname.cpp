#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004f4086 /lastname

#include <string.h>  // strcpy (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(void* world, int opcode, char* data, int size, int flag);  // 0x0054e51a; send_message

#include "CEverQuest.h"


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


#include "Packets.h"   // chngName

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_lastname
// 0x004f4086
void do_lastname(EQPlayer* unused, char* commandInput)
{
    char messageBuffer[256];
    chngName pkt;
    char firstNameBuffer[64];
    char lastNameBuffer[32];

    if (commandInput && *commandInput) {
        char* remainingInput =
            g_pEverQuest->GrabFirstWord(commandInput, firstNameBuffer); // 0x00545aae
        g_pEverQuest->GrabFirstWord(remainingInput, lastNameBuffer); // 0x00545aae
        strcpy(pkt.target, firstNameBuffer);  // 0x005c63c0
        strcpy(pkt.source, g_pSelf->Name);  // 0x005c63c0
        strcpy(pkt.newname, lastNameBuffer);  // 0x005c63c0
        pkt.changed = 0;
        send_message(&g_world, OP_GMLastName, (char*)&pkt, sizeof(pkt), 1);   // 0x0054e51a
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_HAVE_CHANGED_S_LAST_NAME), (char*)(firstNameBuffer), (char*)(lastNameBuffer), 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(messageBuffer, 0xd, 1); // 0x00537f99
    } else {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_FORMAT_LASTNAME_TARGETNAME_NEWLASTNAME, 0), 0xf, 1); // 0x007f9490; 0x00550efe
    }
}
#pragma optimize("y", on)
