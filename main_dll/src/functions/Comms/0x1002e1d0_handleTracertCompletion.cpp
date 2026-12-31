#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include "Comms.h"

// 0x1002e1d0 -- tracert is done: sends what it wrote to tracert.txt and deletes the file. exitCode isn't used. Mistake of the DLL: the first line is
// sent twice
void __cdecl handleTracertCompletion(int exitCode, const char *server, const char *firstText)
{
    wchar_t line[82];
    FILE *file;

    CloseHandle(tracertStartup->hStdOutput);   // 0x1028cd98
    file = fopen("tracert.txt", "r");
    if (file != 0) {
        fgetws(line, 81, file);
        wcscpy(sisaScratchBuffer, line);   // 0x101eb590
        while (!feof(file)) {
            wcscat(sisaScratchBuffer, line);   // 0x101eb590
            fgetws(line, 81, file);
        }
        fclose(file);
    } else {
        wcscpy(sisaScratchBuffer, L"Failed to open tracert.txt");   // 0x101eb590
    }

    pack_begin(SISAMSG_TRACERT_RESULT);
    pack_string(firstText);
    pack_string(server);
    pack_string(tracertText);   // 0x1022c844
    pack_string(OutgoingConvert(sisaScratchBuffer));   // 0x101eb590
    connection_send(sisa_server, pack_data, pack_offset, 1, 1);   // 0x1028ccbc, 0x1028cde0, 0x10292de4

    if (tracertHandle != 0)   // 0x1028cd9c
        CloseHandle(tracertHandle);   // 0x1028cd9c
    tracertHandle = 0;   // 0x1028cd9c
    DeleteFileA("tracert.txt");
    file = fopen("tracert.txt", "w");
    if (file != 0)
        fclose(file);
    DeleteFileA("tracert.txt");
    delete tracertStartup;   // 0x1028cd98
}
