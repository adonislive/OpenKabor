
// 0x0055623a TextFileReader::TextFileReader

#include <stdio.h>  // fopen, fread, fseek (the real C runtime header)
#include "TextFileReader.h"   // the class (its data members are this constructor's layout)

// 0x0055623a
TextFileReader::TextFileReader(char* filename, char mode)   // was TextFileReader* TextFileReader::init(...) returning this
{
    buffer[0] = 0;
    isUnicode = 0;
    char* buf = &buffer[0];
    modeFlag = mode;
    bufferPtr = buf;
    fileHandle = fopen(filename, "rb");  // 0x005c7486; 0x005fd168
    if (fileHandle) {
        ((int)fread(buf, (size_t)(1), (size_t)(2), fileHandle));  // 0x005c733e
        if (buffer[0] == (char)0xFF && buffer[1] == (char)0xFE) {
            isUnicode = 1;
        } else {
            fseek(fileHandle, (long)(0), 0);  // 0x005c7b34
        }
    }
}
