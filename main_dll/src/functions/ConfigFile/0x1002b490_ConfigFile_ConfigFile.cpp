#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "ConfigFile.h"

// 0x1002b490 -- reads the whole file; makes an empty one when there is none. Takes the file's write protection off, even with readOnly. Doesn't set
// language
ConfigFile::ConfigFile(const char *name, int readOnly) throw()
{
    this->readOnly = readOnly;
    strcpy(this->name, name);
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    file = fopen(name, "r+");
    if (file != 0 && file != (FILE *)-1) {
        fseek(file, 0, SEEK_END);
        size = ftell(file);
        rewind(file);
        if (size == 0)
            size = 1;
        text = (char *)malloc(size + 1);
        memset(text, 0, size + 1);
        fread(text, size, 1, file);
    }
    else {
        file = fopen(name, "w+");
        size = 1;
        text = (char *)malloc(size + 1);
        memset(text, 0, size + 1);
    }
}
