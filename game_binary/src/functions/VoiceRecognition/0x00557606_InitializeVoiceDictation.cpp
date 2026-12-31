#include <string.h>  // memset (the real C runtime header)
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
extern const int g_0x005e7a18[];  // .rdata GUID blocks: read-only, so const; were spelled as their first int
extern const int g_0x005e7a58[];   // a GUID (.rdata, const; was spelled as its first int)
extern const int g_0x005e8198[];
extern const int g_0x005e81b8[];
extern const int g_0x005e8228[];
extern const int g_0x005e82e8[];
extern int g_0x008063c8; // best guess: null_00000000h_008063c8
extern int g_0x008063e8; // best guess: VoiceGrammarRules
// 0x00557606 InitializeVoiceDictation: creates the dictation object and its VDctNotifySink (the exe's initVDict; our earlier name InitializeDirectSoundDevice)
// Source shape: the first error inline, the later ones as nested if-else, placed at the function's end by fall-through.

extern "C" __declspec(dllimport) int __stdcall CoCreateInstance(int, int, int, int, void**); // 0x005e3420 CoCreateInstance

struct WaveFmt16 { int a, b, c, d; };
extern "C" WaveFmt16 g_0x005e8158;

struct IDS;
struct INotify;

struct IDSVtbl {
    int  (__stdcall *m00_QI)(IDS*, int, int*);
    int  (__stdcall *m01)();
    int  (__stdcall *m02)();
    int  (__stdcall *m03_CreateSB)(IDS*, int, int, int, int, int, WaveFmt16, int);
    int  (__stdcall *m04)();
    int  (__stdcall *m05)();
    int  (__stdcall *m06)();
    int  (__stdcall *m07)();
    int  (__stdcall *m08)();
    int  (__stdcall *m09)();
    int  (__stdcall *m10)();
    int  (__stdcall *m11)();
    int  (__stdcall *m12)();
    int  (__stdcall *m13_SetCoop)(IDS*, int);
};
struct IDS { IDSVtbl* lpVtbl; };

struct IBufVtbl {
    int  (__stdcall *m00)();
    int  (__stdcall *m01)();
    int  (__stdcall *m02)();
    int  (__stdcall *m03)();
    int  (__stdcall *m04)();
    int  (__stdcall *m05)();
    int  (__stdcall *m06)();
    int  (__stdcall *m07)();
    int  (__stdcall *m08)();
    int  (__stdcall *m09)();
    int  (__stdcall *m10)();
    int  (__stdcall *m11)();
    int  (__stdcall *m12)();
    int  (__stdcall *m13)();
    int  (__stdcall *m14)();
    int  (__stdcall *m15)();
    int  (__stdcall *m16)();
    int  (__stdcall *m17)();
    int  (__stdcall *m18_SetVol)(int, int);
    int  (__stdcall *m19)();
    int  (__stdcall *m20_SetCaps)(int, int*);
};
struct IBuf { IBufVtbl* lpVtbl; };

struct INotifyVtbl {
    int  (__stdcall *m00)();
    int  (__stdcall *m01)();
    int  (__stdcall *m02_Release)(INotify*);
    int  (__stdcall *m03_GetCaps)(INotify*, int, int*);
};
struct INotify { INotifyVtbl* lpVtbl; };

extern "C" IDS*    g_0x008063dc;
extern "C" IBuf*   g_0x008063e0;
extern "C" int     g_0x008063e4;


extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

struct VDctNotifySink {   // the dictation sink this function news (ctor 0x005585f1 on the real class)
    char pad[8];
    VDctNotifySink();
};

int __cdecl InitializeVoiceDictation(int hwnd)   // 0x00557606
{
    int hr;
    int zero = 0;
    int caps[6];

    hr = ((int (__stdcall*)(int, int, int, int, IDS**))CoCreateInstance)( // 0x005e3420; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            (int)g_0x005e82e8, zero, 4, (int)g_0x005e8198, &g_0x008063dc);

    if (hr < 0) {
        EQTRACE((int)"CoCreateInstance in initVDict FAILED\n");   // 0x00402314; 0x00624ad0
        fdebug((const char*)((int)"CoCreateInstance in initVDict FAILED\n"));   // 0x00564b10; 0x00624ad0
        return hr;
    }

    g_0x008063dc->lpVtbl->m00_QI(g_0x008063dc, (int)&g_0x005e7a58, &g_0x008063e8);

    hr = g_0x008063dc->lpVtbl->m00_QI(g_0x008063dc, (int)g_0x005e81b8, &g_0x008063e4);
    if (hr >= 0) {
        g_0x008063c8 = (int)(new VDctNotifySink());
        if (!g_0x008063c8) {
            EQTRACE((int)"ERROR: Failed to new gpVDctNotifySink\n");   // 0x00402314; 0x00624aa8
        }

        hr = g_0x008063dc->lpVtbl->m03_CreateSB(g_0x008063dc, (int)g_0x0062ffe0, zero, zero, (int)g_0x0062ffe0,   // 0x0062ffe0
                                                  g_0x008063c8, g_0x005e8158, 3);
        if (hr >= 0) {
            g_0x008063e0 = (IBuf*)zero;
            hr = g_0x008063dc->lpVtbl->m00_QI(g_0x008063dc, (int)g_0x005e8228, (int*)&g_0x008063e0);

            memset(caps, 0, 0x18);  // 0x005c6810
            caps[0] = 250000;
            caps[1] = 1000000;
            caps[2] = 5000;
            caps[3] = zero;
            caps[4] = zero;
            caps[5] = zero;

            g_0x008063e0->lpVtbl->m20_SetCaps((int)g_0x008063e0, caps);

            if (hr >= 0) {
                g_0x008063e0->lpVtbl->m18_SetVol((int)g_0x008063e0, 0x40);

                hr = g_0x008063dc->lpVtbl->m13_SetCoop(g_0x008063dc, hwnd);
                if (hr >= 0) {
                    EQTRACE((int)"Voice Dict Activated\n");   // 0x00402314; 0x00624a90
                    fdebug((const char*)((int)"Voice Dict Activated\n"));   // 0x00564b10; 0x00624a90

                    *(int*)&hwnd = zero;
                    if (g_0x008063dc->lpVtbl->m00_QI(g_0x008063dc, (int)g_0x005e7a18, (int*)&hwnd) >= 0) {
                        int fmt0, fmt1, fmt2, fmt3, fmt4;
                        (*(INotify**)&hwnd)->lpVtbl->m03_GetCaps(*(INotify**)&hwnd, 0x200a, &fmt0);
                        (*(INotify**)&hwnd)->lpVtbl->m03_GetCaps(*(INotify**)&hwnd, 6, &fmt1);
                        (*(INotify**)&hwnd)->lpVtbl->m03_GetCaps(*(INotify**)&hwnd, 0x2010, &fmt2);
                        (*(INotify**)&hwnd)->lpVtbl->m03_GetCaps(*(INotify**)&hwnd, 8, &fmt3);
                        (*(INotify**)&hwnd)->lpVtbl->m03_GetCaps(*(INotify**)&hwnd, 0x2008, &fmt4);

                        EQTRACE((int)"VR: Accuracy = %d, Realtime = %d, Thread Priority = %d, Timeout complete = %d, Timeout incomplete = %d\n", fmt0, fmt1, fmt2, fmt3, fmt4);   // 0x00402314; 0x00624a28
                        (*(INotify**)&hwnd)->lpVtbl->m02_Release(*(INotify**)&hwnd);
                    }
                    return hr;
                }
                EQTRACE((int)"Failed to Activate() in initVDict! hRes = %lx\n", hr);   // 0x00402314; 0x006249f8
                fdebug((const char*)((int)"Failed to Activate() in initVDict! hRes = %lx\n"), hr);   // 0x00564b10; 0x006249f8
                goto ret;
            }
            EQTRACE((int)"Failed to QueryInterface() 2 in initVDict! hRes = %lx\n", hr);   // 0x00402314; 0x006249c0
            fdebug((const char*)((int)"Failed to QueryInterface() 2 in initVDict! hRes = %lx\n"), hr);   // 0x00564b10; 0x006249c0
            goto ret;
        }
        EQTRACE((int)"Failed to Register() in initVDict! hRes = %lx\n", hr);   // 0x00402314; 0x00624990
        fdebug((const char*)((int)"Failed to Register() in initVDict! hRes = %lx\n"), hr);   // 0x00564b10; 0x00624990
        goto ret;
    }
    EQTRACE((int)"Failed to QueryInterface() in initVDict! hRes = %lx\n", hr);   // 0x00402314; 0x00624958
    fdebug((const char*)((int)"Failed to QueryInterface() in initVDict! hRes = %lx\n"), hr);   // 0x00564b10; 0x00624958
ret:
    return hr;
}
