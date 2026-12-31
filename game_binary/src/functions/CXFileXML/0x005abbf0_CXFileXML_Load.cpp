
// CXFileXML::Load (0x005abbf0) -- closes and frees what it had, opens the file and reads it whole into a new buffer (a UTF-8 BOM
// skipped); false when it cannot open, seek, allocate or read it all
// (Mac, MMOBUGS EQClasses.h:4729 bool Load(char*))
// Source shape: the BOM is read into char[3] (not 4), which keeps the read off a DWORD load
#include <stdio.h>  // fclose, fopen, fread, fseek, ftell (the real C runtime header)
#pragma optimize("t", on)
#include "CXFileXML.h"

bool CXFileXML::Load(char* filename)   // 0x005abbf0
{
    char hbuf[3];
    if (this->File != 0) {
        fclose(this->File);  // 0x005c72c1
        this->File = 0;
    }
    if (this->Buffer != 0) {
        ::operator delete(this->Buffer);  // 0x005c63b3
        this->Buffer = 0;
    }
    this->File = fopen(filename, "rb");  // 0x005c7486; 0x005fd168
    if (this->File == 0) return false;
    if (fseek(this->File, (long)(0), 2) != 0) return false;  // 0x005c7b34
    this->Size = ftell(this->File);  // 0x005c911d
    if (fseek(this->File, (long)(0), 0) != 0) return false;  // 0x005c7b34
    fread(hbuf, 1, 3, this->File);  // 0x005c733e
    if (hbuf[0] == (char)0xef && hbuf[1] == (char)0xbb && hbuf[2] == (char)0xbf) {
        this->Size -= 3;
    } else {
        fseek(this->File, (long)(0), 0);  // 0x005c7b34
    }
    this->Buffer = (char*)::operator new(this->Size);  // 0x005c675d
    if (this->Buffer == 0) return false;
    if (fread(this->Buffer, 1, this->Size, this->File) == this->Size)  // 0x005c733e
        return true;
    return false;
}
