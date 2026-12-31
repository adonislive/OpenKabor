// Verify.h -- the error-check helpers. The same code as eqgame's functions/Verify (0x00564b10..0x00564cd0).
#ifndef VERIFY_H
#define VERIFY_H

struct VerifyStackEntry {   // one entry of the check stack
    char* str;              // +0x00  source file name
    int   line;             // +0x04
};

int  __cdecl fdebug(const char* fmt, ...);                           // 0x10085490
void __cdecl __verify(bool condition, const char* format, ...);      // 0x10085580
void __cdecl _outputTrace(const char* errorMessage);                 // 0x10085650

extern "C" VerifyStackEntry __vflStack[64];  // 0x10a4fac8  the check stack
extern char             _traceFile[512];     // 0x10a4fccc  _outputTrace's file name
extern "C" int          __vflStackTop;       // 0x10a4fecc  entries on the check stack
extern void           (*_exitFunc)();        // 0x10a4fed0  called first when a check fails

// The two helpers behind share.h's checked `new`. C++ functions: the code around their calls keeps its exception states.
// The caller expands them or calls the out-of-line copy, as the compiler decides from their size.
inline int __cdecl pushVerifyStack(const char* file, int line)       // 0x1002a550
{
    unsigned int index = __vflStackTop;   // 0x10a4fecc
    if (index < 0x40) {
        __vflStack[index].str = (char*)file;   // 0x10a4fac8
        __vflStack[index].line = line;   // 0x10a4fac8
        __vflStackTop = index + 1;   // 0x10a4fecc
    }
    return 0;
}

template<class T>
inline T* __cdecl validateNonNullPointer(T* ptr, const char* text, int)   // 0x10085250
{
    T* p = ptr;
    if (!p) {
        const char* message = "There was an error allocating memory.";
        __verify(p != 0, message, text);   // 0x10085580
    }
    return p;
}

#endif
