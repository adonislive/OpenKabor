// ConfigFile.h -- the reader of the DLL's bracketed text files (0x1002b490..0x1002baf1): eqfecfg.cfg, the only one it also writes ("[LANGUAGE]{ 1 }"),
// drivers.txt and luclindefaults.txt. The class name is the DLL's own (type record 0x10059058). ExtractConfigString is named after HostList's,
// which has the same code; the names of the other members and functions are ours.
#ifndef CONFIGFILE_H
#define CONFIGFILE_H

#include <stdio.h>

class ConfigFile {                  // 0x3c bytes
public:
    ConfigFile(const char *name, int readOnly) throw();   // throw(): without it 0x1002b8c0 gets longer than the DLL has it
    virtual ~ConfigFile();          // +0x00: the vtable's only slot (0x100514e8)
    const wchar_t *getConfigText(const char *key);
    int getConfigValue(const char *key);
    int updateConfigValue(const char *key, int value);
    char *findConfigKeyValue(const char *key);
    int parseConfigValue(const char *text);
    const char *ExtractConfigString(const char *text, char *value);
    void cleanupConfigBuffer();

    int language;                       // +0x04: the chosen language: 1, 2, 4, 8 or 16. LocalizedText 0x10031b20 takes it from [LANGUAGE]
    FILE *file;                         // +0x08
    int readOnly;                       // +0x0c: when 0, the destructor writes the text back
    char *text;                         // +0x10: the whole file
    char *newText;                      // +0x14: its replacement while it changes
    char name[0x20];                    // +0x18
    int size;                           // +0x38: the file's length; text can be shorter, with zeros after it
};

extern ConfigFile *configFile;          // 0x101e8934: the reader of eqfecfg.cfg, for getConfigFileReader

ConfigFile * __cdecl getConfigFileReader(bool open, const char *name);

// outside this module
wchar_t * __cdecl IncommingConvert(const char *text);

#endif
