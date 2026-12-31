// 0x0055785c InitializeVoiceCommands: creates the voice-command object and registers the "EQ Commands" menu's phrases (the exe's initVCmd; our earlier name InitializeVoiceRecognition)

#include <string.h>  // memset, memcmp (the real C runtime header)
extern const int g_0x005e7a58[];   // 0x005e7a58 (the block; uses below at offsets into it)
extern char strings_UnknownSpell[];   // 0x00608d8c (the block; uses below at offsets into it)
extern "C" char strings_FailedToRegisterInInitVCmdHRes[];   // 0x00624af8
extern "C" char strings_Assist[];   // 0x00624d4c
extern "C" char g_VCmdNotifySink[];   // 0x008063c0
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
typedef int HRESULT;

struct GUID16 { int d[4]; };

struct VCmd { short id; char text[66]; };
struct VBlock { VCmd cmd; char a[32]; char b[32]; };

struct IVoiceCmd;
struct IVoiceCmdVtbl {
    HRESULT (__stdcall *m00)(IVoiceCmd*, void*, void**);                   // +0  QueryInterface
    void* pad04;                                                          // +4
    void* pad08;                                                          // +8
    HRESULT (__stdcall *m0c)(IVoiceCmd*, char*, void*, GUID16, int, int); // +0xc
    void* pad10;                                                          // +0x10
    HRESULT (__stdcall *m14)(IVoiceCmd*, char*, void*, int, void*);       // +0x14
};
struct IVoiceCmd { IVoiceCmdVtbl* vtbl; };

struct IVoiceEngine;
struct IVoiceEngineVtbl {
    void* pad00;                                                          // +0
    void* pad04;                                                          // +4
    void* pad08;                                                          // +8
    HRESULT (__stdcall *m0c)(IVoiceEngine*, int*, int);                   // +0xc
};
struct IVoiceEngine { IVoiceEngineVtbl* vtbl; };

struct IQueried;
struct IQueriedVtbl {
    void* pad00;                                                          // +0
    void* pad04;                                                          // +4
    HRESULT (__stdcall *Release)(IQueried*);                              // +8
    char pad0c[0x44 - 0x0c];
    HRESULT (__stdcall *m44)(IQueried*, void*);                           // +0x44
};
struct IQueried { IQueriedVtbl* vtbl; };

struct IFormat;
struct IFormatVtbl {
    void* pad00;                                                          // +0
    void* pad04;                                                          // +4
    HRESULT (__stdcall *Release)(IFormat*);                              // +8
    HRESULT (__stdcall *m0c)(IFormat*, void*, int, void*);                // +0xc
};
struct IFormat { IFormatVtbl* vtbl; };

extern "C" IVoiceCmd* g_0x008063d4;       // VoiceCommandInterface
extern "C" IVoiceEngine* g_0x008063d8;    // VoiceRecognitionEngine
extern "C" GUID16 g_0x005e8058;           // GUID constant (by value)

extern "C" __declspec(dllimport) HRESULT __stdcall CoCreateInstance(void*, void*, int, void*, void**); // 0x005e3420 CoCreateInstance
extern "C" __declspec(dllimport) char* __stdcall lstrcpyA(char*, const char*); // 0x005e3170 lstrcpyA

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
HRESULT __cdecl registerVoiceCommand(unsigned int keyCode, char* actionName);   // the definer's C++ declaration; 0x00557510

int __cdecl InitializeVoiceCommands(int* format)   // 0x0055785c
{
    int zero = 0;
    char formatIn[912];
    char formatOut[912];
    VBlock vb;
    GUID16 guid;
    int found;
    void* queried;
    int hr;
    const char* es;

    int h = CoCreateInstance((void*)((char*)&g_0x005e8058 + 208), (void*)zero, 4, (void*)((char*)&g_0x005e8058 + 128), (void**)&g_0x008063d4); // 0x005e3420; 0x005e8128; 0x005e80d8
    if (h < zero) {
        EQTRACE(strings_Assist + 564, h);   // 0x00402314; 0x00624f80
        fdebug(strings_Assist + 564, h);   // 0x00564b10; 0x00624f80
        return h;
    }

    hr = g_0x008063d4->vtbl->m0c(g_0x008063d4, g_0x0062ffe0, (void*)g_VCmdNotifySink, g_0x005e8058, 3, zero);   // 0x0062ffe0; 0x008063c0
    if (hr >= zero) {

    lstrcpyA(vb.a, "EverQuest"); // 0x005e3170; 0x0060c7ac
    lstrcpyA(vb.b, "Main"); // 0x005e3170; 0x006044c0
    vb.cmd.id = 9;
    lstrcpyA(vb.cmd.text, strings_Assist + 552); // 0x005e3170; 0x00624f74

    hr = g_0x008063d4->vtbl->m14(g_0x008063d4, vb.a, (void*)&vb.cmd, 1, (void*)&g_0x008063d8);
    if (hr >= zero) {
        hr = 0;
        hr += (registerVoiceCommand(0xce, strings_Assist + 540) >= 0);   // 0x00557510; 0x00624f68
        hr += (registerVoiceCommand(0x82, strings_Assist + 532) >= 0);   // 0x00557510; 0x00624f60
        hr += (registerVoiceCommand(0x80, strings_Assist + 520) >= 0);   // 0x00557510; 0x00624f54
        hr += (registerVoiceCommand(1, strings_Assist + 508) >= 0);   // 0x00557510; 0x00624f48
        hr += (registerVoiceCommand(8, strings_Assist + 500) >= 0);   // 0x00557510; 0x00624f40
        hr += (registerVoiceCommand(9, strings_Assist + 488) >= 0);   // 0x00557510; 0x00624f34
        hr += (registerVoiceCommand(0xb, strings_Assist + 480) >= 0);   // 0x00557510; 0x00624f2c
        hr += (registerVoiceCommand(0xc, "Inventory") >= 0);   // 0x00557510; 0x0060cf74
        hr += (registerVoiceCommand(0xd, strings_Assist + 472) >= 0);   // 0x00557510; 0x00624f24
        hr += (registerVoiceCommand(0xe, strings_Assist + 468) >= 0);   // 0x00557510; 0x00624f20
        hr += (registerVoiceCommand(0x14, strings_Assist + 460) >= 0);   // 0x00557510; 0x00624f18
        hr += (registerVoiceCommand(0x16, strings_Assist + 448) >= 0);   // 0x00557510; 0x00624f0c
        hr += (registerVoiceCommand(0x16, strings_Assist + 436) >= 0);   // 0x00557510; 0x00624f00
        hr += (registerVoiceCommand(0x17, strings_Assist + 424) >= 0);   // 0x00557510; 0x00624ef4
        hr += (registerVoiceCommand(0x18, strings_Assist + 408) >= 0);   // 0x00557510; 0x00624ee4
        hr += (registerVoiceCommand(0x19, strings_Assist + 396) >= 0);   // 0x00557510; 0x00624ed8
        hr += (registerVoiceCommand(0x1a, strings_Assist + 384) >= 0);   // 0x00557510; 0x00624ecc
        hr += (registerVoiceCommand(0x1b, strings_Assist + 372) >= 0);   // 0x00557510; 0x00624ec0
        hr += (registerVoiceCommand(0x1c, strings_Assist + 356) >= 0);   // 0x00557510; 0x00624eb0
        hr += (registerVoiceCommand(0x1d, strings_Assist + 344) >= 0);   // 0x00557510; 0x00624ea4
        hr += (registerVoiceCommand(0x1f, strings_Assist + 336) >= 0);   // 0x00557510; 0x00624e9c
        hr += (registerVoiceCommand(0x20, strings_Assist + 328) >= 0);   // 0x00557510; 0x00624e94
        hr += (registerVoiceCommand(0x21, strings_Assist + 316) >= 0);   // 0x00557510; 0x00624e88
        hr += (registerVoiceCommand(0x22, strings_Assist + 304) >= 0);   // 0x00557510; 0x00624e7c
        hr += (registerVoiceCommand(0x23, strings_Assist + 292) >= 0);   // 0x00557510; 0x00624e70
        hr += (registerVoiceCommand(0x24, strings_Assist + 284) >= 0);   // 0x00557510; 0x00624e68
        hr += (registerVoiceCommand(0x25, strings_Assist + 272) >= 0);   // 0x00557510; 0x00624e5c
        hr += (registerVoiceCommand(0x26, strings_Assist + 260) >= 0);   // 0x00557510; 0x00624e50
        hr += (registerVoiceCommand(0x27, strings_Assist + 248) >= 0);   // 0x00557510; 0x00624e44
        hr += (registerVoiceCommand(0x28, strings_Assist + 240) >= 0);   // 0x00557510; 0x00624e3c
        hr += (registerVoiceCommand(0x213, strings_Assist + 224) >= 0);   // 0x00557510; 0x00624e2c
        hr += (registerVoiceCommand(0x214, strings_Assist + 208) >= 0);   // 0x00557510; 0x00624e1c
        hr += (registerVoiceCommand(0x215, strings_Assist + 192) >= 0);   // 0x00557510; 0x00624e0c
        hr += (registerVoiceCommand(0x216, strings_Assist + 176) >= 0);   // 0x00557510; 0x00624dfc
        hr += (registerVoiceCommand(0x217, strings_Assist + 160) >= 0);   // 0x00557510; 0x00624dec
        hr += (registerVoiceCommand(0x218, strings_Assist + 144) >= 0);   // 0x00557510; 0x00624ddc
        hr += (registerVoiceCommand(0x219, strings_Assist + 128) >= 0);   // 0x00557510; 0x00624dcc
        hr += (registerVoiceCommand(0x21a, strings_Assist + 112) >= 0);   // 0x00557510; 0x00624dbc
        hr += (registerVoiceCommand(0x21b, strings_Assist + 96) >= 0);   // 0x00557510; 0x00624dac
        hr += (registerVoiceCommand(0x21c, strings_Assist + 80) >= 0);   // 0x00557510; 0x00624d9c
        hr += (registerVoiceCommand(0x3b, strings_Assist + 72) >= 0);   // 0x00557510; 0x00624d94
        hr += (registerVoiceCommand(0xc8, strings_Assist + 64) >= 0);   // 0x00557510; 0x00624d8c
        hr += (registerVoiceCommand(0x4f, strings_Assist + 52) >= 0);   // 0x00557510; 0x00624d80
        hr += (registerVoiceCommand(0x50, strings_Assist + 36) >= 0);   // 0x00557510; 0x00624d70
        hr += (registerVoiceCommand(0xd1, strings_Assist + 20) >= 0);   // 0x00557510; 0x00624d60
        hr += (registerVoiceCommand(0x20b, strings_Assist + 8) >= 0);   // 0x00557510; 0x00624d54
        hr += (registerVoiceCommand(0xc9, strings_Assist) >= 0);   // 0x00557510; 0x00624d4c
        hr += (registerVoiceCommand(0xc9, "Location") >= 0);   // 0x00557510; 0x00624d40
        hr += (registerVoiceCommand(0xc9, "Corpse") >= 0);   // 0x00557510; 0x00612a90
        hr += (registerVoiceCommand(0xc9, strings_FailedToRegisterInInitVCmdHRes + 576) >= 0);   // 0x00557510; 0x00624d38
        hr += (registerVoiceCommand(0xc9, "Time") >= 0);   // 0x00557510; 0x005fdd3c
        hr += (registerVoiceCommand(0xc9, strings_FailedToRegisterInInitVCmdHRes + 564) >= 0);   // 0x00557510; 0x00624d2c
        hr += (registerVoiceCommand(0xc9, strings_FailedToRegisterInInitVCmdHRes + 548) >= 0);   // 0x00557510; 0x00624d1c
        hr += (registerVoiceCommand(0xc9, strings_FailedToRegisterInInitVCmdHRes + 532) >= 0);   // 0x00557510; 0x00624d0c
        hr += (registerVoiceCommand(0xc9, strings_FailedToRegisterInInitVCmdHRes + 520) >= 0);   // 0x00557510; 0x00624d00
        hr += (registerVoiceCommand(0xc9, strings_FailedToRegisterInInitVCmdHRes + 504) >= 0);   // 0x00557510; 0x00624cf0
        hr += (registerVoiceCommand(0xc9, strings_FailedToRegisterInInitVCmdHRes + 488) >= 0);   // 0x00557510; 0x00624ce0
        hr += (registerVoiceCommand(0xc9, strings_FailedToRegisterInInitVCmdHRes + 476) >= 0);   // 0x00557510; 0x00624cd4
        hr += (registerVoiceCommand(0x20c, strings_FailedToRegisterInInitVCmdHRes + 472) >= 0);   // 0x00557510; 0x00624cd0
        hr += (registerVoiceCommand(0x20d, strings_FailedToRegisterInInitVCmdHRes + 464) >= 0);   // 0x00557510; 0x00624cc8
        hr += (registerVoiceCommand(0x20e, strings_UnknownSpell + 16) >= 0);   // 0x00557510; 0x00608d9c
        hr += (registerVoiceCommand(0x20f, "Delay") >= 0);   // 0x00557510; 0x005fdca0

        if (hr == 0x3e) {
            fdebug(strings_FailedToRegisterInInitVCmdHRes + 424);   // 0x00564b10; 0x00624ca0
        } else {
            fdebug(strings_FailedToRegisterInInitVCmdHRes + 368, hr);   // 0x00564b10; 0x00624c68
            if (hr <= zero) goto f08;
        }

        {
            int er = g_0x008063d8->vtbl->m0c(g_0x008063d8, format, zero);
            if (er >= zero) {
                EQTRACE(strings_FailedToRegisterInInitVCmdHRes + 340);   // 0x00402314; 0x00624c4c
                fdebug(strings_FailedToRegisterInInitVCmdHRes + 340);   // 0x00564b10; 0x00624c4c
            } else {
                EQTRACE(strings_FailedToRegisterInInitVCmdHRes + 292, er);   // 0x00402314; 0x00624c1c
                fdebug(strings_FailedToRegisterInInitVCmdHRes + 292, er);   // 0x00564b10; 0x00624c1c
            }
        }
    } else {
        es = strings_FailedToRegisterInInitVCmdHRes + 248;   // 0x00624bf0
        EQTRACE(es, hr);   // 0x00402314
        fdebug(es, hr);   // 0x00564b10
    }

f08:
    queried = (void*)zero;
    hr = g_0x008063d4->vtbl->m00(g_0x008063d4, (void*)((char*)&g_0x005e8058 + 160), &queried);   // 0x005e80f8
    if (hr >= zero) {

    memset(&guid, zero, 0x10);  // 0x005c6810
    found = zero;
    hr = ((IQueried*)queried)->vtbl->m44((IQueried*)queried, &guid);
    if (hr < zero) goto lab800e;

    format = (int*)zero;
    hr = CoCreateInstance((void*)((char*)g_0x005e7a58 + 528), (void*)zero, 7, (void*)((char*)g_0x005e7a58 + 720), (void**)&format); // 0x005e3420; 0x005e7c68; 0x005e7d28
    if (hr >= zero) {
        *(GUID16*)(formatIn + 540) = guid;
        hr = ((IFormat*)format)->vtbl->m0c((IFormat*)format, formatIn, zero, formatOut);
        if (hr >= zero) {
            if (memcmp(formatOut + 540, &guid, 0x10) == 0) {  // 0x005ca2f0
                EQTRACE(strings_FailedToRegisterInInitVCmdHRes + 220, &formatOut[540 + 0x10]);   // 0x00402314; 0x00624bd4
                fdebug(strings_FailedToRegisterInInitVCmdHRes + 220, &formatOut[540 + 0x10]);   // 0x00564b10; 0x00624bd4
                found = 1;
            }
        } else {
            EQTRACE(strings_FailedToRegisterInInitVCmdHRes + 176, hr);   // 0x00402314; 0x00624ba8
            fdebug(strings_FailedToRegisterInInitVCmdHRes + 176, hr);   // 0x00564b10; 0x00624ba8
        }
    } else {
        EQTRACE(strings_FailedToRegisterInInitVCmdHRes + 124, hr);   // 0x00402314; 0x00624b74
        fdebug(strings_FailedToRegisterInInitVCmdHRes + 124, hr);   // 0x00564b10; 0x00624b74
    }

    ((IFormat*)format)->vtbl->Release((IFormat*)format);
    if (found != zero) goto lab558021;

lab800e:
    EQTRACE(strings_FailedToRegisterInInitVCmdHRes + 96);   // 0x00402314; 0x00624b58
    fdebug(strings_FailedToRegisterInInitVCmdHRes + 96);   // 0x00564b10; 0x00624b58

lab558021:
    ((IQueried*)queried)->vtbl->Release((IQueried*)queried);

    } else {
        EQTRACE(strings_FailedToRegisterInInitVCmdHRes + 48, hr);   // 0x00402314; 0x00624b28
        fdebug(strings_FailedToRegisterInInitVCmdHRes + 48, hr);   // 0x00564b10; 0x00624b28
    }

    } else {
        EQTRACE(strings_FailedToRegisterInInitVCmdHRes, hr);   // 0x00402314; 0x00624af8
        fdebug(strings_FailedToRegisterInInitVCmdHRes, hr);   // 0x00564b10; 0x00624af8
    }

    return hr;
}
