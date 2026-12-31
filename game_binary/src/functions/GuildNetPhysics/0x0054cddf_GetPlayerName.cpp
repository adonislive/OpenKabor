#include <string.h>  // strcpy (the real C runtime header)
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0054cddf GetPlayerName
// Source shape: the loop body's call is written the way the ORIGINAL source did:
// a real __declspec(dllimport) __stdcall Sleep (a literal call node) instead of a hand-cast indirect
// call through a loaded global (a non-literal call node) -- different /Os weight class.

int __cdecl wait_message(void);   // definer's C++ declaration; 0x0054cea7
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
// msg_arrival_get_data 0x00561580 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)

int __cdecl GetPlayerName(char* name)   // 0x0054cddf
{
    int result = 0;
    int retries;
    int msg = wait_message();   // 0x0054cea7
    if (msg != 0) goto have_msg;
    retries = 0;
    while (retries < 6) {
        msg = wait_message();   // 0x0054cea7
        if (msg != 0) goto have_msg;
        Sleep(1);
        ++retries;
    }
    goto timeout;

have_msg:
    if (*(short*)msg_arrival_get_data((msg_arrival_t*)msg) != (short)OP_EnterWorld)   // 0x00561580
    {
        fdebug("ERROR: Unexpected message:  %x\n", *(unsigned short*)msg_arrival_get_data((msg_arrival_t*)msg));   // 0x00564b10; 0x0061a964; 0x00561580 msg_arrival_get_data
    }
    else
    {
        result = 1;
        strcpy(name, msg_arrival_get_data((msg_arrival_t*)msg) + 2);  // 0x005c63c0; 0x00561580 msg_arrival_get_data
        fdebug("GetPlayerName. received char: %s\n", name);   // 0x00564b10; 0x0061a940
    }
    fast_free((void*)(msg));
    goto done;

timeout:
    fdebug("Arrival is still NULL, no response from server.\n");   // 0x00564b10; 0x0061a9b8
done:
    fdebug("GetPlayerName. returning character_selected = %d\n", result);   // 0x00564b10; 0x0061a984
    return result;
}
