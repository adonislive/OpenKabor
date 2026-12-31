
// 0x00558317 toggleVoiceRecognitionMicrophone: the microphone off when listening, else on; returns the listening flag (our earlier name toggleAudioDeviceState)
extern int g_0x008063d0;
extern "C" void __cdecl stopVoiceRecognitionMicrophone();   // 0x005582a2
extern "C" void __cdecl startVoiceRecognitionMicrophone(int arg);   // 0x0055822b

int __cdecl toggleVoiceRecognitionMicrophone(int arg) {   // 0x00558317
    if (g_0x008063d0) {
        stopVoiceRecognitionMicrophone();   // 0x005582a2
    } else {
        startVoiceRecognitionMicrophone(arg);   // 0x0055822b
    }
    return g_0x008063d0;
}
