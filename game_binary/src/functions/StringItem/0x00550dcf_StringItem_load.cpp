#include <stdio.h>  // fgets, sscanf (the real C runtime header)
#include <string.h>  // strcpy, strlen (the real C runtime header)

// 0x00550dcf StringItem::load(FILE*, int) -- eqmac / MMOBUGS name; label was "parseStringTableEntry"
// member function, ECX=this, 2 stack params (second unused), returns int
// ESI=this (from ECX), EDI=sscanf result
// Large stack alloc: 0x20C8 via __alloca_probe
// sscanf format: "%d%*c%[^\n"
// on the shared StringTable.h.

#include "StringTable.h"



int StringItem::load(struct _iobuf* file, int lang)   // 0x00550dcf
{
    char buf[4196];
    char textBuf[4196];

    ((int)fgets(buf, 0x1063, (FILE *)((int)file)));  // 0x005c9649
    int result = sscanf(buf, "%d%*c%[^\n\0]", &ID, textBuf);  // 0x005c6729; 0x0062305c
    ::operator delete((void*)String);  // 0x005c63b3
    int len = strlen(textBuf);  // 0x005c69d0
    String = (char*)::operator new(len + 1);  // 0x005c675d
    strcpy(String, textBuf);  // 0x005c63c0
    return result != 2;
}
