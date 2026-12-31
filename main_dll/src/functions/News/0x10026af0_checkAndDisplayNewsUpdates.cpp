#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "News.h"
#include "ServerList.h"

// 0x10026af0 -- shows eqnews.txt if the file has changed; equchk.txt keeps the sum of its characters. When exeName contains "test", the function sets
// testServer and takes testeqnews.txt. The title picture is asked for without the language's prefix (0x1002c470), unlike in 0x10025300. Returns true
// when the server says to quit
bool __cdecl checkAndDisplayNewsUpdates()
{
    char name[0x20];
    wchar_t number[0x20];
    bool quit = false;

    wchar_t *rest;
    if (wcsstr(wcslwr(exeName), L"test")) {   // 0x1007fd28
        testServer = true;   // 0x101e8598
        strcpy(name, getLocalizedFileName("testeqnews.txt"));
        rest = loadTextFileAsWideString(name);
    } else {
        strcpy(name, getLocalizedFileName("eqnews.txt"));
        rest = loadTextFileAsWideString(name);
    }
    wchar_t *fileText = rest;
    if (rest == 0)
        return false;

    int sum = 0;
    for (; *rest; rest++)
        sum += *rest;
    freeMemoryIfNotNull(fileText);

    int lastSum = 0;
    FILE *file = fopen("equchk.txt", "r");
    if (file) {
        fread(number, 0x20, 1, file);
        lastSum = _wtol(number);
        fclose(file);
    }
    if (sum != lastSum) {
        if (displayTextFileConnected(name, eqText.strings[SISATEXT_NONEWS], L"txnews2.bmp", 1))   // 0x1007ff60
            quit = true;
        file = fopen("equchk.txt", "w");
        if (file) {
            _itow(sum, number, 10);
            fwrite(number, 0x20, 1, file);
            fclose(file);
        }
    }
    return quit;
}
