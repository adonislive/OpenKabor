#include <stdio.h>  // fgets, fopen, sscanf, sprintf (the real C runtime header)
#include <string.h>  // strncmp, strlen (the real C runtime header)
extern char g_0x00805cb4; // error_string buffer
// 0x00550f9a StringTable::load(char const*, int)
// member function, ECX=this, RET 8 (2 stack params), EBP frame, callee-saved EBX/ESI/EDI
// on the shared StringTable.h (was local `StringTableEntry` / `StringTable` structs and the
// signature (int a2, unsigned char a3); the loop counter reuses the first parameter's slot, now through a cast).

#include "StringTable.h"

void __cdecl EmptyFunction(void);   // definer's C++ declaration (?EmptyFunction@@YAXXZ) // 0x0043777e
extern "C" int   __cdecl UTF8_valid(char*);                     // 0x00555a94


int StringTable::load(char const* file, int flags)   // 0x00550f9a
{
    int lang;
    int firstInt;
    int count;
    char* buf;

    int fp = ((int)fopen((const char *)((int)file), "r"));  // 0x005c7486; 0x005fdec4
    if (fp == 0) {
        sprintf(&g_0x00805cb4, "StringTable ERROR: could not open to save file %s\n", file);  // 0x005c5f6c; 0x006230cc
        ((void (__cdecl*)(char*))EmptyFunction)(&g_0x00805cb4);   // 0x0043777e; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
        return 1;
    }
    buf = (char*)::operator new(0x1064);  // 0x005c675d
    ((int)fgets(buf, 0x1000, (FILE *)(fp)));  // 0x005c9649
    if (strncmp("EQST", buf, (size_t)(strlen("EQST"))) != 0) {  // 0x005c87b0; 0x005c69d0; 0x00623148
        sprintf(&g_0x00805cb4, "StringTable ERROR: file %s not recognized as EQST file\n", file);  // 0x005c5f6c; 0x00623110
        ((void (__cdecl*)(char*))EmptyFunction)(&g_0x00805cb4);   // 0x0043777e; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
        return 5;
    }
    sscanf(buf, "%*4s%d", &lang);  // 0x005c6729; 0x00623108
    ((int)fgets(buf, 0x1000, (FILE *)(fp)));  // 0x005c9649
    if (sscanf(buf, "%d %d", &firstInt, &count) != 2) {  // 0x005c6729; 0x00623100
        sprintf(&g_0x00805cb4, "StringTable ERROR: could not open to save file %s\n", file);  // 0x005c5f6c; 0x006230cc
        ((void (__cdecl*)(char*))EmptyFunction)(&g_0x00805cb4);   // 0x0043777e; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
        return 2;
    }
    ::operator delete(buf);  // 0x005c63b3
    Unknown0x0c = firstInt;
    *(int*)&file = 0;
    if (count > 0) {
        do {
            StringItem* item = new StringItem;   // StringItem::StringItem 0x00554f14
            if (item->load((struct _iobuf*)fp, lang) != 0) {   // 0x00550dcf
                sprintf(&g_0x00805cb4, "StringTable ERROR: could not parse Item %d\n", *(int*)&file);  // 0x005c5f6c; 0x006230a0
                ((void (__cdecl*)(char*))EmptyFunction)(&g_0x00805cb4);   // 0x0043777e; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
                if (item) {
                    item->~StringItem();   // 0x00550dc5
                    ::operator delete(item);  // 0x005c63b3
                }
            } else {
                if ((flags & 1) && UTF8_valid(item->String) == 0) {   // 0x00555a94
                    sprintf(&g_0x00805cb4, "StringTable ERROR: string not UTF8 valid (%d)\n", item->ID);  // 0x005c5f6c; 0x00623070
                    ((void (__cdecl*)(char*))EmptyFunction)(&g_0x00805cb4);   // 0x0043777e; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
                    if (item) {
                        item->~StringItem();   // 0x00550dc5
                        ::operator delete(item);  // 0x005c63b3
                    }
                } else if (flags & 2) {
                    addItem(item);   // 0x0055113f
                } else {
                    checkAlloc();   // 0x00550ea6
                    StringItems[Count] = item;
                    Count++;
                }
            }
            (*(int*)&file)++;
        } while (*(int*)&file < count);
    }
    return 0;
}
