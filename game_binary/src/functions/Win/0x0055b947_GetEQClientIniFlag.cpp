// 0x0055b947 GetEQClientIniFlag
// int GetEQClientIniFlag(char* sectionName, char* keyName, char* defaultValue) (Mac, PPC)

extern "C" {
__declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*); // 0x005e3218 GetPrivateProfileStringA
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA
}

int __cdecl GetEQClientIniFlag(char* sectionName, char* keyName, char* defaultValue)   // 0x0055b947
{
    char iniBuffer[256];
    int flagValue = 0;

    GetPrivateProfileStringA(sectionName, keyName, "*NULL*", iniBuffer, 0x20, ".\\eqclient.ini"); // 0x005e3218; 0x005fbec0; 0x005fb6d8

    char c = iniBuffer[0];
    if (c == '*') {
        if (defaultValue != 0) {
            char d = *defaultValue;
            if (d == 'T' || d == 't' || d == '1')
                flagValue = 1;
            WritePrivateProfileStringA(sectionName, keyName, defaultValue, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8
        }
    }
    else if (c == 'T' || c == 't' || c == '1') {
        flagValue = 1;
    }
    else {
        flagValue = 0;
    }
    return flagValue;
}
