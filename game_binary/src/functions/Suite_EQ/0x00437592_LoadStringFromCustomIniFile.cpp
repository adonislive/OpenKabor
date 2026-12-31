
// 0x00437592 LoadStringFromCustomIniFile
// Mac (__Z27LoadStringFromCustomIniFilePcS_S_S_i) and PPC (LoadStringFromCustomIniFile__FPcPcPcPci) name it as our code
// does. One of the Suite_EQ module's free functions.
char* __cdecl GetCustomIniFilename();   // definer's C++ declaration; 0x00437498
int __cdecl ReadIniString(char* section, char* key, char* defaultValue, char* buffer, int size, char* f);   // definer's C++ declaration; 0x004374c6

extern "C" void __cdecl LoadStringFromCustomIniFile(char* section, char* key, char* defaultValue, int buffer, int size)   // 0x00437592
{
    if (GetCustomIniFilename()) {   // 0x00437498
        ReadIniString(section, key, defaultValue, (char*)(buffer), size, GetCustomIniFilename());   // 0x004374c6; 0x00437498
    }
}
