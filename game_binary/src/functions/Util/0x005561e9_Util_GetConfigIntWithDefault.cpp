
// 0x005561e9 Util_GetConfigIntWithDefault

#include <stdio.h>  // sprintf (the real C runtime header)
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileIntA(const char*, const char*, int, const char*);  // 0x005e3174 GetPrivateProfileIntA IAT
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);  // 0x005e3224 WritePrivateProfileStringA IAT

typedef int (__stdcall *GetPPIntFn)(const char*, const char*, int, const char*);
typedef int (__stdcall *WritePPSFn)(const char*, const char*, const char*, const char*);

int __cdecl Util_GetConfigIntWithDefault(const char* sectionName, const char* keyName, int defaultValue, const char* iniFilePath)   // 0x005561e9
{
    char valueBuffer[16];
    int sentinel = (int)0xff439eb2;
    int result = ((GetPPIntFn)((int)GetPrivateProfileIntA))(sectionName, keyName, sentinel, iniFilePath); // 0x005e3174; cast kept on purpose (measured): without it the expression is not a function (C2064)
    if (result == sentinel) {
        result = defaultValue;
        sprintf(valueBuffer, (const char*)"%d", result);  // 0x005c5f6c; 0x005fb348
        ((WritePPSFn)((int)WritePrivateProfileStringA))(sectionName, keyName, valueBuffer, iniFilePath); // 0x005e3224; cast kept on purpose (measured): without it the expression is not a function (C2064)
    }
    return result;
}
