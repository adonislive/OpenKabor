#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

// 0x00433ea5 CSoulmarkWnd_AddMark
#include <string.h>  // strcpy (the real C runtime header)
extern "C" void __cdecl send_message(char*, int, char*, int, int);   // 0x0054e51a
extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "CSoulmarkWnd.h"
#include "Packets.h"   // sMark, message 0x41D2 out
void CSoulmarkWnd::AddMark(int markType, char* soulmarkName, char* targetPID, char* desc)   // 0x00433ea5
{
    sMark packet;   // message 0x41D2: a new soulmark on this player, from this GM
    strcpy(packet.Name, soulmarkName);  // 0x005c63c0
    strcpy(packet.stationNum, targetPID);  // 0x005c63c0
    strcpy(packet.gmName, g_pSelf->Name);  // 0x005c63c0
    packet.gmstationNum[0] = 0;
    packet.timeStamp = 0;
    packet.category = markType;
    strcpy(packet.text, desc);  // 0x005c63c0
    send_message(&g_world, OP_SoulMarkAdd, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
    Activate(); // 0x0043366a
}
