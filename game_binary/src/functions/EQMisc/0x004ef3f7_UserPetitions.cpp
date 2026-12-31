
// 0x004ef3f7 UserPetitions
// __cdecl, 1 stack param (char*), RET 0
// ESI = text (cached), 3 strlen calls, send_message 0x0054e51a
// return 1 success, 0 fail via PUSH 1/POP EAX and XOR EAX,EAX

#include <string.h>  // strlen (the real C runtime header)
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" void send_message(int*, int, const char*, int, int);   // 0x0054e51a
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

int __cdecl UserPetitions(char* text)   // 0x004ef3f7
{
    if (text) {
        strlen(text);  // 0x005c69d0
        if ((unsigned int)strlen(text) <= 0x3FF) {  // 0x005c69d0
            int len = strlen(text);  // 0x005c69d0
            send_message(&g_world, OP_Petition, text, len + 1, 1);   // 0x0054e51a
            return 1;
        }
    }
    return 0;
}
