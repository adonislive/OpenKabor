// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char strings_FailedToModeSetHRes[];   // 0x00625114 (the block; uses below at offsets into it)
extern int g_0x008063cc; // VoiceRecognitionInitialized
extern int g_0x008063d0; // VoiceRecognitionActive
// 0x0055822b startVoiceRecognitionMicrophone: the microphone on, "Voice Recognition Awake and listening." (the exe's vrmicon; our earlier name startAudioDevice)
extern "C" int* g_0x008063e0;  // VoiceAttributes

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

typedef int (__stdcall *VoiceCmdFn)(int*, int);

extern "C" int __cdecl startVoiceRecognitionMicrophone()   // 0x0055822b
{
    if (g_0x008063cc != 0 && g_0x008063d0 == 0) {
        int* va = g_0x008063e0;
        if (va == 0) {
            EQTRACE((int)(strings_FailedToModeSetHRes + 104));   // 0x00402314; 0x0062517c
            fdebug(strings_FailedToModeSetHRes + 72);   // 0x00564b10; 0x0062515c
        } else {
            int result = (*(VoiceCmdFn*)((char*)*va + 0x48))(va, 0x40);
            if (result >= 0) {
                EQTRACE((int)(strings_FailedToModeSetHRes + 32));   // 0x00402314; 0x00625134
                g_0x008063d0 = 1;
                return 1;
            }
            EQTRACE(0x625114, result);   // 0x00402314
            fdebug((const char*)(0x625114), result);   // 0x00564b10
            return 0;
        }
    }
    return 0;
}
