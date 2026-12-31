int __cdecl WriteIniString(char* a, char* b, char* c, char* d);   // definer's C++ declaration; 0x004374af
char* __cdecl GetCustomIniFilename();   // definer's C++ declaration; 0x00437498

// 0x0043751e SaveToCustomIniFile
// Mac (__Z19SaveToCustomIniFilePcS_S_) and PPC (SaveToCustomIniFile__FPcPcPc) name it as our code does. One of the
// Suite_EQ module's free functions.
void __cdecl SaveToCustomIniFile(char* section, char* key, char* value) { if (GetCustomIniFilename()) { WriteIniString(section, key, value, GetCustomIniFilename()); } }   // 0x004374af; 0x00437498; 0x0043751e
