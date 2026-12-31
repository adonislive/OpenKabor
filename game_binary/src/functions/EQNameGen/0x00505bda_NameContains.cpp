
// 0x00505bda NameContains

#include <string.h>  // strcpy, strlen, strstr, _strlwr (the real C runtime header)
extern "C" {
}

extern "C" char __cdecl NameContains(char* name, char* part, unsigned char ignoreCase)   // 0x00505bda
{
    char partCopy[256];
    char nameCopy[256];
    char bVar = 0;

    if (name == 0 || part == 0)
        return 0;

    strlen(name);  // 0x005c69d0
    strlen(part);  // 0x005c69d0
    strcpy(nameCopy, name);  // 0x005c63c0
    strcpy(partCopy, part);  // 0x005c63c0

    char* p1;
    char* p2;
    if (ignoreCase != 0) {
        p1 = _strlwr(nameCopy);  // 0x005c9da4
        p2 = _strlwr(partCopy);  // 0x005c9da4
    } else {
        p1 = nameCopy;
        p2 = partCopy;
    }

    if (strstr(p1, p2) != 0)  // 0x005c7100
        bVar = 1;
    return bVar;
}
