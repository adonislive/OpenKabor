#include "CSoulmarkWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"

// 0x00433e1d CSoulmarkWnd_Inquire
// Mac (__ZN12CSoulmarkWnd7InquireEPcS0_) and MMOBUGS's list (EQClasses.h:4134, protected; EQClasses.cpp:2648); not found
// in PPC's strings. Ours: Update(char*, char*). The overload of Inquire(char*) 0x00433f34: it asks the server for that
// player's marks (message 0x41D0, send_message 0x0054e51a), stores the name and PID, and clears the window (Clear
// 0x00433cfb). Caller: Activate 0x0043366a.
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void __cdecl send_message(char* w, int, char*, int, int);  // 0x0054e51a; send_message
extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "Packets.h"   // soulMarkReqMsg, message 0x41D0 out
void CSoulmarkWnd::Inquire(char* soulmarkName, char* targetPID)   // 0x00433e1d
{
    soulMarkReqMsg packet;   // message 0x41D0: ask for this player's soulmarks
    strcpy(packet.gmName, g_pSelf->Name);  // 0x005c63c0
    packet.gmstationNum[0] = 0;
    strcpy(packet.name, soulmarkName);  // 0x005c63c0
    strcpy(packet.stationNum, targetPID);  // 0x005c63c0
    strcpy(NameBuffer, soulmarkName);  // 0x005c63c0
    strcpy(PidBuffer, targetPID);  // 0x005c63c0
    Clear(); // 0x00433cfb
    send_message(&g_world, OP_SoulMarkUpdate, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
