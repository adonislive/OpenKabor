// 0x00557510 registerVoiceCommand: registers one phrase of the "EQ Commands" voice menu with its key code (our earlier name registerKeyBinding)

#include <string.h>  // strcpy, strlen (the real C runtime header)
typedef int HRESULT;


struct VoiceEngineVtbl;
struct VoiceEngine { VoiceEngineVtbl* vtbl; };
struct VoiceEngineVtbl {
    void* pad00[9];
    HRESULT (__stdcall *Register)(VoiceEngine* thiz, int mode, void* data, int size, int* handle);
};
extern "C" VoiceEngine* g_0x008063d8;                      // VoiceRecognitionEngine

HRESULT __cdecl registerVoiceCommand(unsigned int keyCode, char* actionName)   // 0x00557510
{
    char vendorName[8] = "Generic";   // 0x00624950
    char productName[12] = "EQ Commands";   // 0x00624944

    unsigned int actionSize = (strlen(actionName) + 4) & 0xfffffffc;  // 0x005c69d0
    unsigned int vendorSize = (strlen(vendorName) + 4) & 0xfffffffc;  // 0x005c69d0
    unsigned int prodSize = (strlen(productName) + 4) & 0xfffffffc;  // 0x005c69d0
    unsigned int totalSize = prodSize + vendorSize + 0x24 + actionSize;

    unsigned int* data = (unsigned int*)::operator new(totalSize);  // 0x005c675d

    *data = totalSize;
    data[1] = 0;
    data[2] = keyCode;
    unsigned int actionOffset = actionSize + 0x24;
    unsigned int offset = vendorSize + actionOffset;
    data[5] = offset;
    data[3] = 0x24;
    data[4] = actionOffset;
    data[7] = offset + prodSize;
    data[6] = 0;
    data[8] = 0;

    strcpy((char*)(data) + 0x24, actionName);  // 0x005c63c0
    strcpy((char*)(*(volatile unsigned int*)(data + 4) + (unsigned int)data), vendorName);  // 0x005c63c0
    strcpy((char*)(*(volatile unsigned int*)(data + 5) + (unsigned int)data), productName);  // 0x005c63c0

    int handle = 0;
    HRESULT result = (HRESULT)0x80004005;
    if (g_0x008063d8 != 0) {
        result = g_0x008063d8->vtbl->Register(
            g_0x008063d8, 1, data, totalSize, &handle);
    }
    ::operator delete(data);  // 0x005c63b3
    return result;
}
