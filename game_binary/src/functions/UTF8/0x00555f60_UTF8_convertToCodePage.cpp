
// 0x00555f60 UTF8_convertToCodePage

extern "C" void UTF8_convertToUTF16(char*, void*, int);  // 0x00555e6a
extern "C" int convertUTF16ToCodePage(unsigned int, void*, char*, int);  // 0x00555f9b

int __cdecl UTF8_convertToCodePage(unsigned int codePage, char* src, char* dest, int maxChars)   // 0x00555f60
{
    void* wideCharStr;
    int result;

    wideCharStr = ::operator new(maxChars * 2);  // 0x005c675d
    UTF8_convertToUTF16(src, wideCharStr, maxChars);   // 0x00555e6a
    result = convertUTF16ToCodePage(codePage, wideCharStr, dest, maxChars);   // 0x00555f9b
    ::operator delete(wideCharStr);  // 0x005c63b3
    return result;
}
