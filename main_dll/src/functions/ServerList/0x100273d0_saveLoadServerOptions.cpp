#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "ServerList.h"

// 0x100273d0 -- with save true writes chosenServer and serverSort to ss.opt, else reads them from there and empties kunarkStoreText.
// Mistake of the DLL: whether all of ss.opt could be read isn't tested; when the file is too short, what stood on the stack is taken for the rest
void __cdecl saveLoadServerOptions(bool save)
{
    ServerOptions options;

    if (save) {
        memset(&options, 0, sizeof(options));
        options.sort = serverSort;   // 0x100589cc
        wcscpy(options.chosenServer, chosenServer);   // 0x101e85b0
        FILE *file = fopen("ss.opt", "w");
        if (file != 0) {
            fwrite(&options, sizeof(options), 1, file);
            fclose(file);
        }
    } else {
        FILE *file = fopen("ss.opt", "r");
        if (file != 0) {
            fread(&options, sizeof(options), 1, file);
            fclose(file);
            serverSort = options.sort;   // 0x100589cc
            wcscpy(chosenServer, options.chosenServer);   // 0x101e85b0
            wcscpy(kunarkStoreText, emptyWideText);   // 0x100589d0, 0x1005e12c
        }
    }
}
