
// 0x005583b7 DictSetWords (the exe's own "Error: Lock failed in DictSetWords!"): sets the dictation word list under its lock (slot 19) (our earlier name toggleVoiceRecognitionDevice)

extern "C" int g_0x008063e4;
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy

struct ISpeech {
    virtual int __stdcall _0() = 0;
    virtual int __stdcall _1() = 0;
    virtual int __stdcall _2() = 0;
    virtual int __stdcall Lock() = 0;
    virtual int __stdcall Unlock() = 0;
    virtual int __stdcall _5() = 0;
    virtual int __stdcall _6(int, int, int, int) = 0;
    virtual int __stdcall _7() = 0;
    virtual int __stdcall _8(int, int, int) = 0;
    virtual int __stdcall _9() = 0;
    virtual int __stdcall _10() = 0;
    virtual int __stdcall _11() = 0;
    virtual int __stdcall _12() = 0;
    virtual int __stdcall _13() = 0;
    virtual int __stdcall _14() = 0;
    virtual int __stdcall _15() = 0;
    virtual int __stdcall _16() = 0;
    virtual int __stdcall _17() = 0;
    virtual int __stdcall _18() = 0;
    virtual int __stdcall Toggle(int) = 0;
};

extern "C" void __cdecl DictSetWords(int param)   // 0x005583b7
{
    ISpeech* obj = *(ISpeech**)&g_0x008063e4;
    if (obj->Lock() == 0) {
        obj = *(ISpeech**)&g_0x008063e4;
        int r = obj->Toggle(param);
        if (r)
            EQTRACE("Error:  Unable to set word list. hRes = %lx\n", r);   // 0x00402314; 0x0062520c
        obj = *(ISpeech**)&g_0x008063e4;
        obj->Unlock();
    } else {
        EQTRACE("Error: Lock failed in DictSetWords!\n");   // 0x00402314; 0x006251e4
    }
}
