#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "HostList.h"
#include "Utf8.h"

// 0x10030320 HostList::ReadConfigFile (the Mac client's name) -- reads eqhost.txt: the addresses, each "name:port", under [Registration Servers] and
// [Login Servers], and picks by chance which one of each comes first. A # makes the rest of its line a comment. Mistakes of the DLL: a section without
// an address divides by zero; an address with the "}" right after it is left out; more than 32 addresses in one section run past the end of their list,
// and one of 0x400 characters or more over text; an address without a port gets one from what stood on the stack, because _wtol gets a null pointer
void HostList::ReadConfigFile()
{
    char text[0x400];
    srand(time(0));
    releaseConfigFileContent();
    config_fp = fopen("eqhost.txt", "r");   // 0x1028cdcc
    if (config_fp == 0 || config_fp == (FILE *)-1) {   // 0x1028cdcc
        config_fp = 0;   // 0x1028cdcc
        return;
    }
    fseek(config_fp, 0, SEEK_END);   // 0x1028cdcc
    int size = ftell(config_fp) + 2;   // 0x1028cdcc
    rewind(config_fp);   // 0x1028cdcc
    config_mem = (char *)malloc(size);   // 0x1028cdd0
    if (config_mem == 0) {   // 0x1028cdd0
        fclose(config_fp);   // 0x1028cdcc
        config_fp = 0;   // 0x1028cdcc
        return;
    }
    memset(config_mem, 0, size);   // 0x1028cdd0
    int length = 0;
    while (!feof(config_fp)) {   // 0x1028cdcc
        char c = fgetc(config_fp);   // 0x1028cdcc
        if (c == '#') {
            while (c != '\n' && !feof(config_fp))   // 0x1028cdcc
                c = fgetc(config_fp);   // 0x1028cdcc
        }
        config_mem[length++] = c;   // 0x1028cdd0
    }
    fclose(config_fp);   // 0x1028cdcc
    const char *at = findSectionContentStart("[Registration Servers]");
    if (at != 0) {
        do {
            at = ExtractConfigString(at, text);
            if (at != 0 && strlen(text) != 0) {
                registrationAddresses[registrationCount] = _wcsdup(IncommingConvert(text));
                wcstok(registrationAddresses[registrationCount], L":");
                registrationPorts[registrationCount] = _wtol(wcstok(0, L"\0"));   // no separators: all that is left
                registrationCount++;
            }
        } while (at != 0);
        registrationStart = rand() % registrationCount;
    }
    at = findSectionContentStart("[Login Servers]");
    if (at != 0) {
        do {
            at = ExtractConfigString(at, text);
            if (at != 0 && strlen(text) != 0) {
                loginAddresses[loginCount] = _wcsdup(IncommingConvert(text));
                wcstok(loginAddresses[loginCount], L":");
                loginPorts[loginCount] = _wtol(wcstok(0, L"\0"));
                loginCount++;
            }
        } while (at != 0);
        loginStart = rand() % loginCount;
    }
}
