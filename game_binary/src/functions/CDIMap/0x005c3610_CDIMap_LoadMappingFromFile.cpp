
// 0x005c3610 CDIMap::LoadMappingFromFile (MMOBUGS EQClasses.h:1428, Mac): opens the file (fopen 0x005c7486, "rt"); when that fails it creates it ("wt") and
// writes the first two 256-byte key tables (0x0062c170, 0x0062c270) to it; otherwise it reads them back, and the third (0x0080a1dc)
// unless the file is at its end (feof), then closes it (fclose 0x005c72c1)

#include <stdio.h>  // fclose, fopen, fread, fwrite (the real C runtime header)

extern "C" char g_0x0062c170;  // buffer 1
extern "C" char g_0x0062c270;  // buffer 2
extern "C" char g_0x0080a1dc;  // buffer 3


#pragma optimize("t", on)

#include "CDIMap.h"
void CDIMap::LoadMappingFromFile(char* fileName)   // 0x005c3610
{
    FILE* f = fopen(fileName, "rt");  // 0x005c7486; 0x00601fe0
    if (f == 0) {
        f = fopen(fileName, "wt");  // 0x005c7486; 0x005fe6d4
        if (f != 0) {
            fwrite(&g_0x0062c170, 0x100, 1, f);  // 0x005c7499
            fwrite(&g_0x0062c270, 0x100, 1, f);  // 0x005c7499
            fclose(f);  // 0x005c72c1
        }
        return;
    }
    fread(&g_0x0062c170, 0x100, 1, f);  // 0x005c733e
    fread(&g_0x0062c270, 0x100, 1, f);  // 0x005c733e
    if (!feof(f)) {
        fread(&g_0x0080a1dc, 0x100, 1, f);  // 0x005c733e
    }
    fclose(f);  // 0x005c72c1
}
