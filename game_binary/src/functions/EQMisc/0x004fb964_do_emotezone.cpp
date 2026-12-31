#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // the message records this file sends
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

// 0x004fb964 /emotezone

extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" void __cdecl send_message(int, int, char*, int, int);   // 0x0054e51a

class EQPlayer;   // Mac / PPC parameter type of do_emotezone
// 0x004fb964
void do_emotezone(EQPlayer* unused, char* emote_message)
{
    GMEmoteZone_Struct emote;   // message 0x41E3
    strcpy(emote.text, emote_message);
    emote.text[0x1ff] = 0;
    send_message((int)&g_world, OP_GMEmoteZone, (char*)&emote, sizeof(emote), 1);   // 0x0054e51a
}
