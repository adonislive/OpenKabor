#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "HostList.h"
#include "Comms.h"
#include "rdplib.h"

// 0x1002c930 SisaOpenCommsDomain (the DLL's own log texts) -- starts the network library for one server, given as "address:port", and keeps both. Returns
// true when the library runs, also when it ran already. Writes its steps to debug.txt. Mistakes of the DLL: an address without a port isn't noticed:
// _wtol gets a null pointer and makes the port from what stood on the stack; and an address of 0x50 characters or more runs over sisa_address (the chat's
// address comes from the server)
bool __cdecl SisaOpenCommsDomain(const wchar_t *address)
{
    if (sisa_comms_open != true) {   // 0x1028cd78; the bytes need "!= true"
        wcscpy(sisaScratchBuffer, address);   // 0x101eb590
        wcscpy(sisa_address, wcstok(sisaScratchBuffer, L":"));   // 0x1028ccc4, 0x101eb590
        sisa_port = _wtol(wcstok(0, emptyWideText));   // 0x1028cd64, 0x1005e12c
        wcscpy(g_0x101eb410, emptyWideText);   // 0x1005e12c
        fast_malloc_init(0x2800);
        sisa_rdp_alive = true;   // 0x1028ccb8
        FILE *log = fopen("debug.txt", "w+");
        fprintf(log, "SisaOpenCommsDomain rdp_create begin");
        int error = rdp_create(&sisa_rdp, 0, 1, RDP_CREATE_REQUIRE_IPV4 | RDP_CREATE_USE_CRC);   // 0x1022c948
        fprintf(log, "SisaOpenCommsDomain rdp_create end");
        if (error != 0) {
            fast_malloc_destroy();
            sisa_comms_open = false;   // 0x1028cd78
            fprintf(log, "SisaOpenCommsDomain rdp_create failed");
            fclose(log);
            return false;
        }
        fprintf(log, "SisaOpenCommsDomain rdp_create success");
        fclose(log);
        sisa_comms_open = true;   // 0x1028cd78
    }
    return true;
}
