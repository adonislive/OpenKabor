#include <stdio.h>
#include <wchar.h>
#include "HostList.h"
#include "Comms.h"
#include "rdplib.h"

// 0x1002ca30 SisaOpenComms (the DLL's own log texts) -- takes the first registration server ("reg") or login server ("login") of eqhost.txt and
// starts the network library for it. Returns true when the library runs, also when it ran already; false for any other word. Writes its steps to
// debug.txt
bool __cdecl SisaOpenComms(const wchar_t *kind)
{
    if (sisa_comms_open == true)   // 0x1028cd78; the bytes need "== true"
        return true;
    fast_malloc_init(0x2800);
    if (wcscmp(kind, L"reg") == 0)
        host.SetRegistrationHost(1);   // 0x101eb1f0
    else if (wcscmp(kind, L"login") == 0)
        host.SetLoginHost(1);   // 0x101eb1f0
    else
        return false;
    sisa_rdp_alive = true;   // 0x1028ccb8
    FILE *log = fopen("debug.txt", "w+");
    fprintf(log, "SisaOpenComms rdp_create begin");
    short error = rdp_create(&sisa_rdp, 0, 1, RDP_CREATE_REQUIRE_IPV4 | RDP_CREATE_USE_CRC);   // 0x1022c948; the bytes need short
    fprintf(log, "SisaOpenComms rdp_create end");
    if (error != 0) {
        fast_malloc_destroy();
        sisa_comms_open = false;   // 0x1028cd78
        fprintf(log, "SisaOpenComms rdp_create failed");
        fclose(log);
        return false;
    }
    fprintf(log, "SisaOpenComms rdp_create success");
    fclose(log);
    sisa_comms_open = true;   // 0x1028cd78
    return true;
}
