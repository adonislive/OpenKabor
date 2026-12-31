
// 0x00558343 setDictationText: hands a text to the dictation object under its lock (slot 6; EverQuest_wndproc 0x0055a4f4 passes the chat input) (our earlier name processVoiceRecognitionCommand)

extern "C" int g_0x008063e4;

struct ISpeech {
    virtual int __stdcall _0() = 0;
    virtual int __stdcall _1() = 0;
    virtual int __stdcall _2() = 0;
    virtual int __stdcall Lock() = 0;
    virtual int __stdcall Unlock() = 0;
    virtual int __stdcall _5() = 0;
    virtual int __stdcall ProcessCmd(int, int, int, int) = 0;
};

extern "C" int __cdecl setDictationText(int a, int b, int c, int d)   // 0x00558343
{
    ISpeech* obj = *(ISpeech**)&g_0x008063e4;
    int result = obj->Lock();
    if (result == 0) {
        obj = *(ISpeech**)&g_0x008063e4;
        obj->ProcessCmd(a, b, c, d);
        obj = *(ISpeech**)&g_0x008063e4;
        obj->Unlock();
    }
    return result;
}
