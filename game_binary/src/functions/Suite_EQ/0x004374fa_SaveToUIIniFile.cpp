int __cdecl WriteIniString(char* a, char* b, char* c, char* d);   // definer's C++ declaration; 0x004374af
int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481


// 0x004374fa SaveToUIIniFile
// MMOBUGS's eqgame.h:225 (__SaveToUIIniFile, at this address), Mac (__Z15SaveToUIIniFilePcS_S_) and PPC
// (SaveToUIIniFile__FPcPcPc) name it as our code does. One of the Suite_EQ module's free functions.
void __cdecl SaveToUIIniFile(char* section, char* key, char* value) { if (GetUIIniFilename()) { WriteIniString(section, key, value, (char*)GetUIIniFilename()); } }   // 0x004374af; 0x00437481; 0x004374fa
