#include "CXStr.h"
// 0x00576cc0 CXStr::operator== (Mac / PPC operator==(const char*) const). The parameter stays unsigned char*: as const char* it makes
// CXMLSOMDocumentBase::ValidateSchemaDefinition 0x00590030 864 bytes, not 832 (single-file compile).
// member function, this in EDI, RET 4. SEH frame for the temporary CXStr in the wide path.
extern "C" int __cdecl wcscmp(const unsigned short *, const unsigned short *);  // 0x005cb4be _wcscmp (the library_names.h prototype, wchar_t = unsigned short)
extern "C" int __cdecl strcmp(const char*, const char*);
#pragma intrinsic(strcmp)

#pragma optimize("t", on)



int CXStr::operator==(unsigned char* compareStr) const   // 0x00576cc0
{
    int* r = (int*)rep;
    if (r == 0) {
        if (compareStr == 0)
            return 1;
        return *compareStr == 0;
    }

    int encoding = *(int*)((char*)r + 0xc);
    if (compareStr == 0) {
        if (encoding == 0)
            return *(char*)((char*)r + 0x14) == 0;
        if (encoding == 1)
            return *(short*)((char*)r + 0x14) == 0;
    } else {
        if (encoding == 0)
            return strcmp((char*)r + 0x14, (char*)compareStr) == 0;
        if (encoding == 1) {
            CXStr temp((const char*)compareStr);
            temp.SetEncoding(1); // 0x00577e50
            return wcscmp((const unsigned short*)((char*)rep + 0x14),  // 0x005cb4be
                                 (const unsigned short*)((char*)temp.rep + 0x14)) == 0;
        }
    }
    return 0;
}

#pragma optimize("", on)
