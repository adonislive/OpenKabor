// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char strings_FailedToModeSetHRes[];   // 0x00625114 (the block; uses below at offsets into it)
extern int g_0x008063cc; // VoiceRecognitionInitialized
extern int g_0x008063d0; // VoiceRecognitionActive
// 0x005582a2 stopVoiceRecognitionMicrophone: the microphone off, "Voice Recognition no longer listening (mic off)." (the exe's vrmicoff; our earlier name stopAudioDevice)
extern "C" int* g_0x008063e0;  // VoiceAttributes

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

typedef int (__stdcall *VoiceCmdFn)(int*, int);

extern "C" int __cdecl stopVoiceRecognitionMicrophone()   // 0x005582a2
{
    int zero = 0;
    if (g_0x008063cc != zero && g_0x008063d0 != zero) {
        int* va = g_0x008063e0;
        if (va == 0) {
            EQTRACE((int)(strings_FailedToModeSetHRes + 104));   // 0x00402314; 0x0062517c
            fdebug(strings_FailedToModeSetHRes + 176);   // 0x00564b10; 0x006251c4
        } else {
            int result = (*(VoiceCmdFn*)((char*)*va + 0x48))(va, 2);
            if (result >= 0) {
                EQTRACE((int)(strings_FailedToModeSetHRes + 124));   // 0x00402314; 0x00625190
                g_0x008063d0 = zero;
                return 1;
            }
            EQTRACE(0x625114, result);   // 0x00402314
            fdebug((const char*)(0x625114), result);   // 0x00564b10
        }
    }
    return 0;
}
