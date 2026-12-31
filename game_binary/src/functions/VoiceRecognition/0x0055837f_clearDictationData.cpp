
// 0x0055837f clearDictationData: empties the dictation buffer under the dictation object's lock (slot 8, (0, 0x0fffffff, 0) from every caller) (our earlier name clearClipboardData)

extern "C" int g_0x008063e4;

struct ISpeech {
    virtual int __stdcall _0() = 0;
    virtual int __stdcall _1() = 0;
    virtual int __stdcall _2() = 0;
    virtual int __stdcall Lock() = 0;
    virtual int __stdcall Unlock() = 0;
    virtual int __stdcall _5() = 0;
    virtual int __stdcall _6(int, int, int, int) = 0;
    virtual int __stdcall _7() = 0;
    virtual int __stdcall ClearData(int, int, int) = 0;
};

extern "C" int __cdecl clearDictationData(int a, int b, int c)   // 0x0055837f
{
    ISpeech* obj = *(ISpeech**)&g_0x008063e4;
    int result = obj->Lock();
    if (result == 0) {
        obj = *(ISpeech**)&g_0x008063e4;
        obj->ClearData(a, b, c);
        obj = *(ISpeech**)&g_0x008063e4;
        obj->Unlock();
    }
    return result;
}
