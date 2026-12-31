#include "ConfigFile.h"

// 0x1002b8c0 -- the one reader of eqfecfg.cfg: the first call makes it, and later calls don't look at name. With false for open it writes the file,
// frees the reader and returns 0
ConfigFile * __cdecl getConfigFileReader(bool open, const char *name)
{
    ConfigFile *reader = configFile;   // 0x101e8934

    if (reader == 0) {
        if (open)
            configFile = new ConfigFile(name, 0);   // 0x101e8934
    }
    else if (!open) {
        delete reader;
        configFile = 0;   // 0x101e8934
    }
    return configFile;   // 0x101e8934
}
