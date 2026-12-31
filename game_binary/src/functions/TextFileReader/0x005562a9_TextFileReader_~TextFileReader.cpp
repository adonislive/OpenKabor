
// 0x005562a9 TextFileReader::~TextFileReader
#include <stdio.h>  // fclose (the real C runtime header)
#include "TextFileReader.h"   // the class
TextFileReader::~TextFileReader() {   // 0x005562a9
    if (fileHandle) { fclose(fileHandle); }  // 0x005c72c1
}
