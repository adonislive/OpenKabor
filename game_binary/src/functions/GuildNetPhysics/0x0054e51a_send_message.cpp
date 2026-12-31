
// 0x0054e51a send_message
// __cdecl, 5 params, EBP frame, uses _alloca

#include <string.h>  // memcpy (the real C runtime header)
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void* __cdecl _alloca(unsigned int);
#pragma intrinsic(_alloca)
#pragma function(_alloca)

// connection_send 0x0055fe20 (rdplib.h)
// connection_get_remote_addr 0x0055ecc0 (rdplib.h)
extern "C" char* __stdcall inet_ntoa(int addr);   // 0x0056cf6c _inet_ntoa@4 (library_names.h:141; WSOCK32 linker stub; this file's parameter types kept)
extern "C" unsigned short __stdcall ntohs(unsigned short port);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)
// connection_close 0x0055eac0 (rdplib.h)

// Mac's argument types are taken here; its C++ name (__Z12send_messagePP12connection_tjPvjj) is not, and the callers' own
// declarations keep their argument types: a deliberate exception. 238 callers each declare send_message themselves,
// and none of their 663 calls passes a connection_t** (314 pass (int)&g_world, 241 &g_world, 63 (void*)&g_world); C linkage
// lets the declarations differ, and following these types would mean rewriting every declaration and casting every call.
extern "C" void __cdecl send_message(connection_t** connectionPtr, unsigned int opCode, void* messageData, unsigned int messageSize, unsigned int isReliable)   // 0x0054e51a
{
    if (*connectionPtr == 0)
        return;

    int reliable = 0;
    if (isReliable)
        reliable = 1;
    if (opCode == OP_ClientUpdate)
        reliable = 0;

    void* buffer = _alloca(messageSize + 4);

    memcpy(buffer, &opCode, 2);  // 0x005c6c50
    memcpy((char*)buffer + 2, messageData, messageSize);  // 0x005c6c50

    int result = connection_send(*connectionPtr, (const char*)buffer, messageSize + 2, 1, reliable);   // 0x0055fe20

    if (result == 0)
        return;

    if (reliable == 1 || result == 0xd || result == 0x10 || result == 6 || result == 0x11) {
        // label: the remote address (connection_t::tx_remote_addr) read as a sockaddr_in -- the address at +4, the port at +2;
        // rdplib.h keeps addresses as addr16 and defines no sockaddr_in (no <winsock.h>). The two results are not used.
        char* addr = (char*)connection_get_remote_addr((connection_t*)(*connectionPtr));   // 0x0055ecc0
        inet_ntoa(*(int*)(addr + 4));   // 0x0056cf6c
        ntohs(*(unsigned short*)(addr + 2));   // 0x0056cf66
        connection_close((connection_t*)*connectionPtr, 10000, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
        *connectionPtr = 0;
    }
}
