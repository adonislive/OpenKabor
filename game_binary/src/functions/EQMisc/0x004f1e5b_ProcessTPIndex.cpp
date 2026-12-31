#include <stdlib.h>  // exit (the real C runtime header)
#include <stdio.h>  // fclose, fopen (the real C runtime header)
#include <string.h>  // strcat (the real C runtime header)

// 0x004f1e5b ProcessTPIndex: reads <zone>_tp.txt into teleport_table, one entry per line
// 292B function with EBP frame, conditional ESI save (loop only),
// EDI = zero cache + count, EBX = file handle, file IO + parse loop

extern "C" char* __cdecl strcpy(char*, const char*);
int __cdecl readline(FILE* fileHandle, char* buffer);   // definer's C++ declaration; 0x004f1e1b
extern "C" __declspec(noreturn) void __cdecl exit(int);  // 0x005c8e8b; exit
extern "C" int __cdecl getint_field(char*);                              // 0x004f1dc9
extern "C" double __cdecl getfp_field(char*);                              // 0x004f1df2
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);


#include "EQMisc.h"   // tp_coords, teleport_table, num_tp_coords

extern "C" void __cdecl ProcessTPIndex(const char* zoneIndex)   // 0x004f1e5b
{
    char path[256];
    char lineBuffer[2048];
    int file;
    int eof = 0;
    tp_coords* entry;

    strcpy(path, zoneIndex);
    strcat(path, "_tp.txt");  // 0x005c63d0; 0x0060c6d0
    file = ((int)fopen(path, "rt"));  // 0x005c7486; 0x00601fe0

    if (!file) {
        Sleep(1000);
    } else {
        if (readline((FILE *)(file), lineBuffer) <= 0) {   // 0x004f1e1b
            Sleep(5000);
            fclose((FILE *)(file));  // 0x005c72c1
            exit(0);  // 0x005c8e8b
        }

        int count = 0;
        entry = teleport_table;
        do {
            if (readline((FILE *)(file), lineBuffer) > 0) {   // 0x004f1e1b
                entry->index = (short)getint_field(lineBuffer);   // 0x004f1dc9
                entry->x = (float)getfp_field(lineBuffer);   // 0x004f1df2
                entry->y = (float)getfp_field(lineBuffer);   // 0x004f1df2
                entry->z = (float)getfp_field(lineBuffer);   // 0x004f1df2
                entry->hdg = (float)getfp_field(lineBuffer);   // 0x004f1df2
                entry->zoneid = getint_field(lineBuffer);   // 0x004f1dc9
                count++;
                entry++;
            } else {
                eof = 1;
            }
        } while (eof == 0);

        fclose((FILE *)(file));  // 0x005c72c1
        num_tp_coords = count;
    }
}
