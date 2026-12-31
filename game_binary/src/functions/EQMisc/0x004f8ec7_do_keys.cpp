#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "Packets.h"   // the constants this file now names
extern "C" char string_KEY[];   // 0x0060c99c
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void send_message(int, int, int, int, int);   // 0x0054e51a
class EQPlayer;   // Mac / PPC parameter type of do_keys
// 0x004f8ec7
void do_keys(EQPlayer*, char*) {
    send_message((int)&g_world, OP_Key, (int)string_KEY, 0x4, 0x1);   // 0x0054e51a; 0x0060c99c
}
