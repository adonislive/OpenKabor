// VCmdNotifySink.h -- the voice-command notification sink.
// Name: inferred -- eqgame's own text names this code
// `initVCmd` ("CoCreateInstance FAILED in initVCmd!", "Voice Cmd Menu Activated") and its dictation twin's pointer
// `gpVDctNotifySink` ("ERROR: Failed to new gpVDctNotifySink"); the class name itself is not in the binary.
// What it is (read from the binary): a COM sink, vtable 0x005e8fb8, 12 slots -- QueryInterface 0x0055869e (accepts
// IID_IUnknown and {80B25CC0-5540-11B9-C000-5611722E1D15}, 0x005e8058), AddRef / Release 0x005586e7 (return 1: a static
// object), slot 3 0x00558708 = CommandRecognize ("Voice Command: %d (%s)", "... is NULL in CommandRecognize"), slots 4-11
// stubs (0x005586ed, 0x005586f7, 0x005586ed, 0x005586f7 x2, 0x005586f2 x3; argument counts 2,0,2,0,0,1,1,1).
// Slots 4-11: the Microsoft SAPI 4 IVCmdNotifySink method names (speech.h; user-approved), whose argument
// counts 2,0,2,0,0,1,1,1 match the stubs; each is a fold of a shared return-0 stub (compiler_generated.txt). The object is the static 0x008063c0: dynamic initializer 0x005574f0 calls the
// ctor, the atexit thunk 0x00557506 the dtor. Signatures: the definers'.
#ifndef VCMDNOTIFYSINK_H
#define VCMDNOTIFYSINK_H

class VCmdNotifySink {   // vtable 0x005e8fb8 (12 slots; 0-3 declared)
public:
    VCmdNotifySink();                                         // 0x0055868a
    ~VCmdNotifySink();                                        // 0x00558697 (not virtual: no slot holds a dtor)
    virtual int __stdcall QueryInterface(const void* riid, int* ppv);   // 0x0055869e slot 0
    virtual int __stdcall AddRef();                           // 0x005586e7 slot 1
    virtual int __stdcall Release();                          // 0x005586e7 slot 2 (the same code: a fold)
    virtual int __stdcall CommandRecognize(unsigned int keyCode, int p3, int p4, int p5, int p6, int p7, int p8, int p9);   // 0x00558708 slot 3
    virtual int __stdcall CommandOther(void* pName, char* pszCommand);   // 0x005586ed slot 4 (SAPI 4 IVCmdNotifySink; a fold)
    virtual int __stdcall CommandStart();                     // 0x005586f7 slot 5 (a fold)
    virtual int __stdcall MenuActivate(void* pName, int bActive);   // 0x005586ed slot 6 (a fold)
    virtual int __stdcall UtteranceBegin();                   // 0x005586f7 slot 7 (a fold)
    virtual int __stdcall UtteranceEnd();                     // 0x005586f7 slot 8 (a fold)
    virtual int __stdcall VUMeter(unsigned short wLevel);     // 0x005586f2 slot 9 (a fold)
    virtual int __stdcall AttribChanged(unsigned int dwAttribute);   // 0x005586f2 slot 10 (a fold)
    virtual int __stdcall Interference(unsigned int dwType);  // 0x005586f2 slot 11 (a fold)
    int field_04;                                             // +0x04 (the ctor stores 0)
};

#endif // VCMDNOTIFYSINK_H
