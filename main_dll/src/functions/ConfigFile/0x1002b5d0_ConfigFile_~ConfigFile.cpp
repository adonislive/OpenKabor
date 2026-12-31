#include <stdlib.h>
#include "ConfigFile.h"

// 0x1002b5d0 -- the destructor: writes the text back, unless the object was made with readOnly, and closes the file.
// Mistake of the DLL: size is the file's length, but in text each CR LF is one character; so eqfecfg.cfg gets a 0 byte more at its end for each of its
// lines, each time that it is closed. No harm: the next reading stops before them
// 0x1002b5b0, the deleting destructor, is made by the compiler in this file
ConfigFile::~ConfigFile()
{
    rewind(file);
    if (readOnly == 0)
        fwrite(text, 1, size, file);
    fclose(file);
    free(text);
    text = 0;
}
