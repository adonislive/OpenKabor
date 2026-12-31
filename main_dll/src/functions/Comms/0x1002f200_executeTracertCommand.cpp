#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "Comms.h"

// 0x1002f200 -- starts tracert to the server that the message names; what it writes goes to tracert.txt, and handleTracertCompletion sends it later.
// Mistakes of the DLL: if that file can't be made, it frees tracertStartup and uses it all the same; a name of 88 characters or more in the message
// overruns command; the handle of tracert's thread stays open; and cb gets the size of the pointer (no harm, Windows 11 doesn't look at it)
void __cdecl executeTracertCommand(void *message)
{
    char command[100];
    SECURITY_ATTRIBUTES security;

    memset(command, 0, sizeof(command));
    unpack_begin(message);
    strncpy(tracertFirstText, unpack_string(), 20);   // 0x101eb1dc
    strncpy(tracertServer, unpack_string(), 128);   // 0x1026cc38
    strncpy(tracertText, unpack_string(), 128);   // 0x1022c844
    sprintf(command, OutgoingConvert(eqText.strings[TRACERT_EXE]), tracertServer);   // 0x1007ff60, 0x1026cc38

    tracertStartup = new STARTUPINFOA;   // 0x1028cd98
    security.nLength = sizeof(security);
    security.lpSecurityDescriptor = 0;
    security.bInheritHandle = TRUE;
    tracertStartup->lpTitle = 0;   // 0x1028cd98
    tracertStartup->cbReserved2 = 0;   // 0x1028cd98
    tracertStartup->lpReserved2 = 0;   // 0x1028cd98
    tracertStartup->lpReserved = 0;   // 0x1028cd98
    tracertStartup->dwFlags = STARTF_USESTDHANDLES;   // 0x1028cd98
    tracertStartup->lpDesktop = 0;   // 0x1028cd98
    tracertStartup->dwX = 0;   // 0x1028cd98
    tracertStartup->dwY = 0;   // 0x1028cd98
    tracertStartup->dwXSize = 0;   // 0x1028cd98
    tracertStartup->dwYSize = 0;   // 0x1028cd98
    tracertStartup->dwXCountChars = 0;   // 0x1028cd98
    tracertStartup->dwYCountChars = 0;   // 0x1028cd98
    tracertStartup->dwFillAttribute = 0;   // 0x1028cd98
    tracertStartup->wShowWindow = 0;   // 0x1028cd98
    tracertStartup->hStdInput = 0;   // 0x1028cd98
    tracertStartup->hStdError = 0;   // 0x1028cd98
    tracertStartup->hStdOutput = CreateFileA(".\\tracert.txt", GENERIC_READ | GENERIC_WRITE, 0, &security, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL,   // 0x1028cd98
        0);
    tracertStartup->cb = sizeof(tracertStartup);   // 0x1028cd98; the size of the pointer: 4
    if (tracertStartup->hStdOutput == INVALID_HANDLE_VALUE) {   // 0x1028cd98
        swprintf(sisaScratchBuffer, L"Create File failed: errorcode %d\n", GetLastError());   // 0x101eb590
        pack_begin(SISAMSG_TRACERT);
        pack_string(tracertFirstText);   // 0x101eb1dc
        pack_string(tracertServer);   // 0x1026cc38
        pack_string(tracertText);   // 0x1022c844
        pack_string(OutgoingConvert(sisaScratchBuffer));   // 0x101eb590
        connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
        delete tracertStartup;   // 0x1028cd98
    }

    tracertProcessInfo = new PROCESS_INFORMATION;   // 0x1028cd94
    if (!CreateProcessA(0, command, 0, 0, TRUE, CREATE_NO_WINDOW, 0, 0, tracertStartup, tracertProcessInfo)) {   // 0x1028cd98, 0x1028cd94
        swprintf(sisaScratchBuffer, L"Tracert failed: errorcode %d\n", GetLastError());   // 0x101eb590
        pack_begin(SISAMSG_TRACERT);
        pack_string(tracertFirstText);   // 0x101eb1dc
        pack_string(tracertServer);   // 0x1026cc38
        pack_string(tracertText);   // 0x1022c844
        pack_string(OutgoingConvert(sisaScratchBuffer));   // 0x101eb590
        connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
    } else {
        swprintf(sisaScratchBuffer, L"Tracert to server %s executing.\n<r>Loading Please Wait...", IncommingConvert(tracertServer));   // 0x101eb590, 0x1026cc38
        pack_begin(SISAMSG_TRACERT);
        pack_string(tracertFirstText);   // 0x101eb1dc
        pack_string(tracertServer);   // 0x1026cc38
        pack_string(tracertText);   // 0x1022c844
        pack_string(OutgoingConvert(sisaScratchBuffer));   // 0x101eb590
        connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4
        tracertHandle = tracertProcessInfo->hProcess;   // 0x1028cd9c, 0x1028cd94
    }
    delete tracertProcessInfo;   // 0x1028cd94
}
