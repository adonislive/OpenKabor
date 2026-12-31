
// 0x00437542 LoadStringFromUIIniFile
// MMOBUGS's eqgame.h:224 (__LoadStringFromUIIniFile, at this address), Mac (__Z23LoadStringFromUIIniFilePcS_S_S_i) and
// PPC (LoadStringFromUIIniFile__FPcPcPcPci) name it as our code does. One of the Suite_EQ module's free functions.
int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
int __cdecl ReadIniString(char* section, char* key, char* defaultValue, char* buffer, int size, char* f);   // definer's C++ declaration; 0x004374c6

extern "C" void __cdecl LoadStringFromUIIniFile(char* section, char* key, char* defaultValue, int buffer, int size)   // 0x00437542
{
    if (GetUIIniFilename()) {   // 0x00437481
        ReadIniString(section, key, defaultValue, (char*)(buffer), size, (char*)(GetUIIniFilename()));   // 0x004374c6; 0x00437481
    }
}
