#include <windows.h>
#include <time.h>
#include <wchar.h>
#include "HostList.h"
#include "Comms.h"
#include "UI.h"
#include "rdplib.h"

// the same as sendNetworkCommand, but inline: the bytes need it
static inline void sendCommand(int command)
{
    connection_send(sisa_server, (const char *)&command, 2, 1, 1);   // 0x1028ccbc
}

// 0x1002cbf0 SisaServerConnect (the Mac client's name) -- connects to a login server and compares versions. When the server doesn't answer within 30
// seconds or breaks off, the next login server gets its turn, until all have had one; also when the first was a registration server. Keys and clicks
// are lost meanwhile. Returns false with error 1 (no connection) or 2 (another version: the DLL has to be patched). Mistakes of the DLL: the memory of
// the events that are lost is never freed, nor is the message of a server that breaks off when another one gets its turn; and a server's version of
// 0x40 characters or more runs over sisa_version_string
bool __cdecl SisaServerConnect(const wchar_t *address, int port, int *error)
{
    if (rdp_connect(sisa_rdp, &sisa_server, OutgoingConvert(address), port, RDP_CONNECTION_FEATURE_KEEPALIVE) != 0) {   // 0x1022c948, 0x1028ccbc
        *error = 1;
        return false;
    }
    sendCommand(SISAMSG_CONNECT);
    logMessage("Send CONNECT");

    msg_arrival_t *message = 0;
    int start = time(0);
    while (time(0) < start + 30) {
        message = receiveMessage(sisa_rdp, 10);   // 0x1022c948
        if (message != 0)
            break;
        if (screenSurface != 0)   // 0x1005e1b0
            event_get();
    }
    if (message == 0) {
        closeNetworkConnection();
        if (host.SetLoginHost(0) != 0) {   // 0x101eb1f0
            *error = 1;
            return false;
        }
    } else if (connection_connected(msg_arrival_get_sender(message)) == 0) {
        closeNetworkConnection();
        if (host.SetLoginHost(0) != 0) {   // 0x101eb1f0
            *error = 1;
            fast_free(message);
            return false;
        }
    } else {
        char *data = msg_arrival_get_data(message);
        if (data != 0 && *(short *)data == SISAMSG_CONNECT) {
            unpack_begin(data);
            wcscpy(sisa_version_string, IncommingConvert(unpack_string()));   // 0x101eb510
            if (wcscmp(sisa_version_string, L"12-4-2002 1800") != 0) {   // 0x101eb510
                closeNetworkConnection();
                *error = 2;
                fast_free(message);
                return false;
            }
            *error = 0;
            fast_free(message);
            return true;
        }
        closeNetworkConnection();
        *error = 1;
        fast_free(message);
        return false;
    }
    Sleep(1000);
    return SisaServerConnect(sisa_address, sisa_port, error);   // 0x1028ccc4, 0x1028cd64
}
