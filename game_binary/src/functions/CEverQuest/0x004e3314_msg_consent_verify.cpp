#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // ConsentResponse_Struct, message 0x40D5
#include "EQ_PC.h"

// 0x004e3314 msg_consent_verify
#include <string.h>  // _stricmp (the real C runtime header)
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

extern "C" void __cdecl msg_consent_verify(ConsentResponse_Struct* msg)   // 0x004e3314; message 0x40D5
{
    char buf[512];
    if (g_pCharInfo == 0)
        return;
    char* name = msg->ownername;
    if (_stricmp(g_pSelf->Name, name) == 0) {  // 0x005ca3d0
        if (msg->permission != 0) {
            build_token_string_PARAM((char*)(buf), (int)(STR_CONSENT_GIVEN), (char*)(msg->grantname), 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            build_token_string_PARAM((char*)(buf), (int)(STR_CONSENT_DENIED), (char*)(msg->grantname), 0, 0, 0, 0, 0, 0, 0, 0);
        }
    } else {
        if (g_pEverQuest->BeingIgnored(name) != 0) // 0x0053767e
            return;
        if (msg->permission != 0) {
            build_token_string_PARAM((char*)(buf), (int)(STR_YOU_HAVE_BEEN_GIVEN_PERMISSION_TO), name, 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            build_token_string_PARAM((char*)(buf), (int)(STR_CONSENT_BEEN_DENIED), name, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
}
