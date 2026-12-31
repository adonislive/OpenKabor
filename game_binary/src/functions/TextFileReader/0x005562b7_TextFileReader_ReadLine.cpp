
// 0x005562b7 TextFileReader::ReadLine
#include <string.h>  // strlen (the real C runtime header)
struct _iobuf {
    char* _ptr;
    int _cnt;
    char* _base;
    int _flag;
    int _file;
    int _charbuf;
    int _bufsiz;
    char* _tmpfname;
};
typedef struct _iobuf FILE;
typedef unsigned short wchar_t;

extern "C" wchar_t* __cdecl fgetws(wchar_t*, int, FILE*);  // 0x005ca716 _fgetws (the library_names.h prototype)
extern "C" char* __cdecl fgets(char*, int, FILE*);  // 0x005c9649 _fgets (the library_names.h prototype)
extern "C" int __cdecl UTF16_convertToUTF8(unsigned short*, char*, int);   // 0x00555f23


#include "TextFileReader.h"
int TextFileReader::ReadLine()   // 0x005562b7
{
    unsigned short wbuf[0x4000];
    FILE* f = fileHandle;
    bufferPtr = buffer;
    buffer[0] = 0;
    if (!f || (f->_flag & 0x10)) {
        return -1;
    }
    if (isUnicode) {
        wbuf[0] = 0;
        fgetws(wbuf, 0x4000, f);  // 0x005ca716
        UTF16_convertToUTF8(wbuf, buffer, 0x10000);   // 0x00555f23
    } else {
        fgets(buffer, 0x10000, f);  // 0x005c9649
    }
    return strlen(buffer);  // 0x005c69d0
}
