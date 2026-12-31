// 0x00522341 EQUtil_FormatCharacterName
// Mac __ZN6EQUtil14FormatCharNameEPcS0_i, PPC FormatCharName__6EQUtilFPcPci: EQUtil's member FormatCharName, spelled out here as
// a C free function.
int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16);   // definer's C++ declaration; 0x00555e08
extern "C" unsigned short __cdecl towupper(unsigned short);  // 0x005c77a2 _towupper (the library_names.h prototype, wchar_t = unsigned short)
extern "C" int __cdecl UTF16_convertCharToUTF8(int, char*, int);   // 0x00555ea9
extern "C" void __cdecl UTF8_strlwr(char*, char*, int);   // 0x005560ad
extern "C" char* __cdecl strcat(char*, char*);

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)
typedef void* (__cdecl* memset_call_t)(void*, int, unsigned int);   // the library memset (0x005c6810) called through a cast, so the intrinsic above does not inline it

#pragma optimize("y", off)

extern "C" char* __cdecl EQUtil_FormatCharacterName(char* inputName, char* outputBuffer, int bufferSize)   // 0x00522341
{
    char local[64];
    int maxLen = bufferSize;

    ((memset_call_t)memset)(outputBuffer, 0, bufferSize);  // 0x005c6810
    inputName = inputName;
    int srcConsumed = UTF8_convertCharToUTF16(inputName, (unsigned short*)(&bufferSize));   // 0x00555e08
    bufferSize = ((int (__cdecl*)(int))towupper)(bufferSize);  // 0x005c77a2; the stand-in's int (int) kept; cast kept on purpose (measured): without it the code differs
    maxLen--;
    bufferSize = bufferSize;
    int destWritten = UTF16_convertCharToUTF8(bufferSize, outputBuffer, maxLen);   // 0x00555ea9
    if (destWritten == 0) {
        *outputBuffer = 0;
    } else {
        local[0] = 0;
        memset(&local[1], 0, sizeof(local) - 1);
        outputBuffer += destWritten;
        UTF8_strlwr(inputName + srcConsumed, local, sizeof(local) - destWritten);   // 0x005560ad
        strcat(outputBuffer, local);
    }
    return outputBuffer;
}

#pragma optimize("", on)
