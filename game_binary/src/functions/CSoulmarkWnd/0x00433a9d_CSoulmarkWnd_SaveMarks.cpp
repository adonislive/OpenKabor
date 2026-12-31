#include "CSoulmarkWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"

// 0x00433a9d CSoulmarkWnd_SaveMarks
// PPC (SaveMarks__12CSoulmarkWndFv) and MMOBUGS's list (EQClasses.h:4122, EQClasses.cpp:2639); not found in Mac's
// strings. Ours: SendSoulmarkListToServer. It saves the window's 12 marks by sending them back to the server with the
// player's name (message 0x41D1, send_message 0x0054e51a). Callers: WndNotification 0x00433719 (two calls).
#include <string.h>  // memcpy, strcpy (the real C runtime header)
extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "Packets.h"   // soulMarkList, message 0x41D1 out
void CSoulmarkWnd::SaveMarks()   // 0x00433a9d
{
    soulMarkList packet;   // message 0x41D1: this window's soulmarks, sent back to the server
    strcpy(packet.name, g_pSelf->Name);  // 0x005c63c0
    memcpy(packet.marks, Marks, sizeof(packet.marks));  // 0x005c6c50
    send_message((int)&g_world, OP_SoulMarkList, (char*)&packet, sizeof(packet), 1);   // 0x0054e51a
}
