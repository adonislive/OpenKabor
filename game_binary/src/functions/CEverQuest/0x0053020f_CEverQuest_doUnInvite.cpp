// 0x0053020f CEverQuest::doUnInvite
// member function, ECX=this (kept in ESI), RET 4 (1 stack arg), EBP frame
// Switch on joinStatus::answer, cases 1..5


#include "CEverQuest.h"
#include "StringTable.h"   // the constants this file now names

#pragma optimize("y", off)
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "Packets.h"   // joinStatus, message 0x4041 in
// inviteData is message 0x4041 (Packets.h's joinStatus), read through the typed local js. The parameter stays char*: a typed
// one needs a forward declaration in CEverQuest.h, which renumbers MainThread's and EventThread's $T labels that
// link_facts/scope_tables.txt pins (a reviewed edit, as ReportDeath's was).
void CEverQuest::doUnInvite(char* inviteData)   // 0x0053020f
{
    joinStatus* js = (joinStatus*)inviteData;
    char buf[512];
    switch (js->answer) {
    case 1: build_token_string_PARAM((char*)(buf), (int)(STR_IS_CURRENTLY_CONSIDERING_JOINING_ANOTHER_GROUP), js->name, 0, 0, 0, 0, 0, 0, 0, 0); break;
    case 2: build_token_string_PARAM((char*)(buf), (int)(STR_ALREADY_IN_GROUP), js->name, 0, 0, 0, 0, 0, 0, 0, 0); break;
    case 3: build_token_string_PARAM((char*)(buf), (int)(STR_REJECTS_YOUR_OFFER_TO_JOIN_THE), js->name, 0, 0, 0, 0, 0, 0, 0, 0); break;
    case 4: build_token_string_PARAM((char*)(buf), (int)(STR_IS_CONSIDERING_JOINING_ANOTHER_RAID), js->name, 0, 0, 0, 0, 0, 0, 0, 0); break;
    case 5: build_token_string_PARAM((char*)(buf), (int)(STR_ALREADY_IN_GRP_RAID), js->name, 0, 0, 0, 0, 0, 0, 0, 0); break;
    default: return;
    }
    this->dsp_chat(buf); // 0x005380fd
}
#pragma optimize("y", on)
