
// 0x00558052 InitializeVoiceRecognitionSystem: starts SAPI voice recognition, the pair of ShutdownVoiceRecognitionSystem 0x005580f6 (our earlier name InitializeDirectSound)
// __cdecl, callee-saved ESI/EDI



extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

extern "C" __declspec(dllimport) int __stdcall CoInitialize(void*);  // 0x005e341c CoInitialize
extern int g_0x008063cc; // VoiceRecognitionInitialized
extern int g_0x008063d0; // VoiceRecognitionActive

int __cdecl InitializeVoiceCommands(int* format);   // definer's C++ declaration; 0x0055785c
int __cdecl InitializeVoiceDictation(int hwnd);   // definer's C++ declaration; 0x00557606

extern "C" int __cdecl InitializeVoiceRecognitionSystem(void* hwndPtr)   // 0x00558052
{
    if (g_0x008063cc != 0) {
        EQTRACE((int)"Voice rec is already active.\n");   // 0x00402314; 0x00625030
        return 1;
    }
    EQTRACE((int)"Starting Voice Recognition...\n");   // 0x00402314; 0x00625010
    fdebug((const char*)((int)"Starting Voice Recognition...\n"));   // 0x00564b10; 0x00625010
    if (CoInitialize(0) < 0) { // 0x005e341c
        EQTRACE((int)"OLE initialization failed.\n");   // 0x00402314; 0x00624ff4
        fdebug((const char*)((int)"OLE initialization failed.\n"));   // 0x00564b10; 0x00624ff4
    } else {
        int initResult = InitializeVoiceCommands((int*)(hwndPtr));   // 0x0055785c
        if (initResult < 0) {
            EQTRACE((int)"initVCmd Failed, hRes = %lx\n", initResult);   // 0x00402314; 0x00624fd4
            fdebug((const char*)((int)"initVCmd Failed, hRes = %lx\n"), initResult);   // 0x00564b10; 0x00624fd4
        } else {
            int devResult = InitializeVoiceDictation((int)(hwndPtr));   // 0x00557606
            if (devResult < 0) {
                EQTRACE((int)"initVDct Failed, hRes = %lx\n", devResult);   // 0x00402314; 0x00624fb4
                fdebug((const char*)((int)"initVDct Failed, hRes = %lx\n"), devResult);   // 0x00564b10; 0x00624fb4
            } else {
                g_0x008063cc = 1;
                g_0x008063d0 = 1;
                return 1;
            }
        }
    }
    return 0;
}
