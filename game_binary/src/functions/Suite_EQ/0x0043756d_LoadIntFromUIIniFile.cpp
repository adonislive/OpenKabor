
// 0x0043756d LoadIntFromUIIniFile
// Mac (__Z20LoadIntFromUIIniFilePcS_i) and PPC (LoadIntFromUIIniFile__FPcPci); ours: GetUIProfileInt. It reads an int
// from the UI ini file, the int sibling of LoadStringFromUIIniFile 0x00437542; 0 when there is no UI ini file name.
// One of the Suite_EQ module's free functions.
// cdecl, calls GetUIIniFilename 0x00437481 twice, then ReadProfileInt 0x004374e3
// Stack: sectionName, keyName, defaultValue (3 params)
// =====================================================
int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
int __cdecl ReadProfileInt(char* a, char* b, int c, char* d);   // definer's C++ declaration; 0x004374e3

extern "C" int __cdecl LoadIntFromUIIniFile(const char* section, const char* key, int defVal)   // 0x0043756d
{
    if (!GetUIIniFilename())   // 0x00437481
        return 0;
    return ReadProfileInt((char*)(section), (char*)(key), defVal, (char*)(GetUIIniFilename()));   // 0x004374e3; 0x00437481
}
