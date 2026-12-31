#include "EQ_PC.h"
#include "Packets.h"   // newSurname, message 0x41C4

// 0x004e46d5 msg_surname
// __cdecl (newSurname* msg) -> void


#include "StringTable.h"



class EQ_PC;
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8


extern "C" void msg_surname(const newSurname* msg)   // 0x004e46d5; message 0x41C4
{
    char messageBuffer[0x100];
    if (msg->status == 0) {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_SURNAME_REJECTED, 0), 0xf, 1);  // 0x007f9490; 0x00550efe ; 0x00537f99
    } else {
        build_token_string_PARAM((char*)(messageBuffer), (int)(STR_CONGRATULATIONS_YOUR_SURNAME_WAS_APPROVED), g_pCharInfo->Name, (char*)msg->lastName, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(messageBuffer, 0xf, 1);  // 0x00537f99
    }
}
