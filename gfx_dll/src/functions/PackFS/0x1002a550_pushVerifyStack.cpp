// The same code as eqgame 0x005654c0 (functions/PackFS/0x005654c0_pushVerifyStack.cpp).

// 0x1002a550 pushVerifyStack: it pushes its two arguments, a file and a line (its caller PackFS::addFileSystem 0x100825d0 declares
// them so), onto the check stack that __verify 0x10085580 reads for its message and pops; nothing when 64 are there. Always 0.
// Mac's verify.o calls that stack ___vflStack.
extern "C" int __vflStackTop;   // 0x10a4fecc
extern "C" int __vflStack[];   // 0x10a4fac8
extern "C" inline int __cdecl pushVerifyStack(int file, int line) {   // 0x1002a550
    int idx = __vflStackTop;   // 0x10a4fecc
    if ((unsigned int)idx < 0x40) {
        __vflStack[idx * 2] = file;   // 0x10a4fac8
        __vflStack[idx * 2 + 1] = line;   // 0x10a4fac8
        __vflStackTop = idx + 1;   // 0x10a4fecc
    }
    return 0;
}

// Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
// out; the linker drops the pointer.
__declspec(selectany) int (__cdecl* g_writeOut_pushVerifyStack)(int, int) = pushVerifyStack;
