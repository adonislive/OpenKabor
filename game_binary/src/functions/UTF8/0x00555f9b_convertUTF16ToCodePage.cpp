
// 0x00555f9b convertUTF16ToCodePage
// cdecl, 4 params, calls WideCharToMultiByte via IAT

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned int CodePage,
    unsigned long dwFlags,
    const short* lpWideCharStr,
    int cchWideChar,
    char* lpMultiByteStr,
    int cbMultiByte,
    const char* lpDefaultChar,
    int* lpUsedDefaultChar
);

extern "C" void __cdecl convertUTF16ToCodePage(unsigned int codePage, const short* wideCharStr, char* multiByteStr, int bufferSize)   // 0x00555f9b
{
    WideCharToMultiByte(codePage, 0, wideCharStr, -1, multiByteStr, bufferSize, 0, 0);
}
