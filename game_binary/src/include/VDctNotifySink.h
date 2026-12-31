// VDctNotifySink.h -- the voice-dictation notification sink.
// Name: inferred, on the same terms as VCmdNotifySink.h: eqgame's own text
// names this object's pointer `gpVDctNotifySink` ("ERROR: Failed to new gpVDctNotifySink"); the class name itself is not
// in the binary. What it is (read from the binary): a COM sink, vtable 0x005e8f6c, 19 slots -- QueryInterface 0x00558605,
// AddRef 0x00558654 / Release 0x00558661 (a refcount at +0x04; Release deletes at 0), then 16 methods whose argument
// counts 1,1,5,0,1,1,0,2,2,0,0,1,1,1,1,2 (from their ret N) match the Microsoft SAPI 4 IVDctNotifySink methods in order
// (names from speech.h, recalled, not from a copy in the project). Slot 7 TextChanged 0x005586fc calls
// ProcessDictationText 0x005583fe. Most methods are folds of shared return-0 stubs (compiler_generated.txt). new'd by
// InitializeVoiceDictation 0x00557606 (stored at 0x008063c8).
#ifndef VDCTNOTIFYSINK_H
#define VDCTNOTIFYSINK_H

class VDctNotifySink {   // vtable 0x005e8f6c (19 slots)
public:
    VDctNotifySink();                                                         // 0x005585f1 (refCount 0, then the vptr)
    ~VDctNotifySink();                                                        // 0x005585fe (not virtual: no slot holds a dtor; Release calls it)
    virtual int __stdcall QueryInterface(const void* riid, void** ppv);       // 0x00558605 slot 0
    virtual int __stdcall AddRef();                                           // 0x00558654 slot 1
    virtual int __stdcall Release();                                          // 0x00558661 slot 2
    virtual int __stdcall CommandBuiltIn(char* pszCommand) { return 0; }                   // 0x00558891 slot 3 (a fold: return 0)
    virtual int __stdcall CommandOther(char* pszCommand) { return 0; }                     // 0x00558891 slot 4 (a fold)
    virtual int __stdcall CommandRecognize(unsigned long dwID, unsigned long dwFlags, unsigned long dwRule, void* pInfo, char* pszCommand);   // 0x0055888c slot 5
    virtual int __stdcall TextSelChanged() { return 0; }                                   // 0x00402317 slot 6 (a fold: return 0)
    virtual int __stdcall TextChanged(unsigned long dwReason);                // 0x005586fc slot 7 (calls ProcessDictationText 0x005583fe)
    virtual int __stdcall TextBookmarkChanged(unsigned long dwID) { return 0; }            // 0x00558891 slot 8 (a fold)
    virtual int __stdcall PhraseStart() { return 0; }                                      // 0x00402317 slot 9 (a fold)
    virtual int __stdcall PhraseFinish(unsigned long dwFlags, void* pPhrase) { return 0; } // 0x00558896 slot 10
    virtual int __stdcall PhraseHypothesis(unsigned long dwFlags, void* pPhrase) { return 0; }   // 0x00558896 slot 11 (a fold)
    virtual int __stdcall UtteranceBegin() { return 0; }                                   // 0x00402317 slot 12 (a fold)
    virtual int __stdcall UtteranceEnd() { return 0; }                                     // 0x00402317 slot 13 (a fold)
    virtual int __stdcall VUMeter(unsigned short wLevel) { return 0; }                     // 0x00558891 slot 14 (a fold)
    virtual int __stdcall AttribChanged(unsigned long dwAttribute) { return 0; }           // 0x00558891 slot 15 (a fold)
    virtual int __stdcall Interference(unsigned long dwType) { return 0; }                 // 0x00558891 slot 16 (a fold)
    virtual int __stdcall Training(unsigned long dwTrain) { return 0; }                    // 0x00558891 slot 17 (a fold)
    virtual int __stdcall Dictating(const char* pszApp, int fDictating) { return 0; }      // 0x00558896 slot 18 (a fold)
    int refCount;                                                             // +0x04 (the ctor stores 0)
};

#endif // VDCTNOTIFYSINK_H
