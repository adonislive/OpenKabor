// 0x005580f6 ShutdownVoiceRecognitionSystem: releases the voice objects; __cdecl void()
// COM-object shutdown with zero-cache ESI.


extern "C" int g_0x008063d4;
extern "C" int g_0x008063d8;
extern "C" int g_0x008063dc;
extern "C" int g_0x008063e0;
extern "C" int g_0x008063e4;

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (variadic trace) -- own pick-any copy
extern "C" void clearDictationData(int, int, int);     // 0x0055837f
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();     // 0x005e3418 CoUninitialize (IAT slot)
extern int g_0x008063cc; // VoiceRecognitionInitialized
extern int g_0x008063d0; // VoiceRecognitionActive
extern int g_0x008063e8; // best guess: VoiceGrammarRules

void __cdecl ShutdownVoiceRecognitionSystem()   // 0x005580f6
{
    int zero = 0;
    if (g_0x008063cc != zero) {
        EQTRACE("Shutting down Voice Recognition...\n");   // 0x00402314; 0x006250f0
        if (g_0x008063d4 != zero) {
            (*(void (__stdcall **)(int))(*(int*)g_0x008063d4 + 8))(g_0x008063d4);
            EQTRACE("VR point 1\n");   // 0x00402314; 0x006250e4
            g_0x008063d4 = zero;
        }
        if (g_0x008063d8 != zero) {
            EQTRACE("VR point 2\n");   // 0x00402314; 0x006250d8
            (*(void (__stdcall **)(int))(*(int*)g_0x008063d8 + 8))(g_0x008063d8);
            EQTRACE("VR point 3\n");   // 0x00402314; 0x006250cc
            g_0x008063d8 = zero;
        }
        if (g_0x008063e4 != zero) {
            clearDictationData(zero, 0x0fffffff, zero);   // 0x0055837f
            EQTRACE("VR point 3a\n");   // 0x00402314; 0x006250bc
            (*(void (__stdcall **)(int))(*(int*)g_0x008063e4 + 8))(g_0x008063e4);
            g_0x008063e4 = zero;
        }
        EQTRACE("VR point 3b\n");   // 0x00402314; 0x006250ac
        if (g_0x008063e8 != zero) {
            (*(void (__stdcall **)(int))(*(int*)g_0x008063e8 + 8))(g_0x008063e8);
            g_0x008063e8 = zero;
        }
        EQTRACE("VR point 3c\n");   // 0x00402314; 0x0062509c
        if (g_0x008063e0 != zero) {
            (*(void (__stdcall **)(int))(*(int*)g_0x008063e0 + 8))(g_0x008063e0);
            g_0x008063e0 = zero;
        }
        if (g_0x008063dc != zero) {
            EQTRACE("VR point 4\n");   // 0x00402314; 0x00625090
            (*(void (__stdcall **)(int))(*(int*)g_0x008063dc + 8))(g_0x008063dc);
            EQTRACE("VR point 5\n");   // 0x00402314; 0x00625084
            g_0x008063dc = zero;
        }
        EQTRACE("VR point 6\n");   // 0x00402314; 0x00625078
        CoUninitialize(); // 0x005e3418
        EQTRACE("Voice Recognition shutdown complete.\n");   // 0x00402314; 0x00625050
        g_0x008063cc = zero;
        g_0x008063d0 = zero;
    }
}
