/* Fix16asm.h -- the routines of the fixed-point math that are assembly in the DLL: multiply, divide, safe
   divide and float to whole number. VC6 makes other code from C, and one of the DLL's own warnings says
   "F16SafeDivasm". The routines' names are ours. Nothing else belongs in this file. */
#ifndef FIX16ASM_H
#define FIX16ASM_H

__declspec(dllimport) void __stdcall OutputDebugStringA(const char* text);

extern char szNegativeDivideOverflow[];     /* 0x100f9148: "F16SafeDiv: Negative divide overflow" */
extern char szDenominatorOverflow[];        /* 0x100f9170: "F16SafeDiv: Denominator overflow on negation" */
extern char szNumeratorOverflow[];          /* 0x100f91a0: "F16SafeDiv: Numerator overflow on negation" */
extern char szPositiveDivideOverflow[];     /* 0x100f91cc: "F16SafeDiv: Positive divide overflow" */
extern char szDivideByZero[];               /* 0x100f91f4: "F16SafeDivasm: Divide by zero" */

#pragma warning(disable: 4035)  /* no return statement: the result is in eax */

/* a * b */
static __inline int fix16Mult(int a, int b)   /* 0x1007b1a0 */
{
    __asm {
        mov eax, a
        mov edx, b
        imul edx
        shrd eax, edx, 16
    }
}

/* a / b; the processor stops with an exception when b is 0 or the result does not fit */
static __inline int fix16Div(int a, int b)   /* 0x1007b300 */
{
    __asm {
        mov edx, a
        mov ebx, b
        xor eax, eax
        shrd eax, edx, 16
        sar edx, 16
        idiv ebx
    }
}

/* a / b; the largest or smallest number, and a warning for the debugger, when b is 0 or the result does not fit */
static __inline int fix16SafeDiv(int a, int b)   /* 0x1007b1c0 */
{
    __asm {
        mov eax, a
        mov ebx, b
        or ebx, ebx
        jne not_zero
        pushad
        push offset szDivideByZero   /* 0x100f91f4 */
        call dword ptr OutputDebugStringA
        popad
        or eax, eax
        js zero_negative
        je done
        mov eax, 7fffffffh
        jmp done
    zero_negative:
        mov eax, 80000001h
        jmp done
    not_zero:
        or eax, eax
        je done
        mov ecx, eax
        or ecx, ebx
        js signs
        test ebx, 0ffff0000h
        jne divide
        test eax, 0ffff8000h
        je divide
        cmp eax, 1000000h
        jae try_it
        cmp ebx, 200h
        jae divide
    try_it:
        mov esi, eax
        xor edx, edx
        idiv ebx
        test eax, 0ffff8000h
        mov eax, esi
        je divide
        pushad
        push offset szPositiveDivideOverflow   /* 0x100f91cc */
        call dword ptr OutputDebugStringA
        popad
        mov eax, 7fffffffh
        jmp done
    signs:
        mov esi, eax
        mov edi, ebx
        or eax, eax
        jns a_positive
        neg eax
        jno a_positive
        pushad
        push offset szNumeratorOverflow   /* 0x100f91a0 */
        call dword ptr OutputDebugStringA
        popad
        mov eax, 7fffffffh
        mov esi, 80000001h
    a_positive:
        or ebx, ebx
        jns b_positive
        neg ebx
        jno b_positive
        pushad
        push offset szDenominatorOverflow   /* 0x100f9170 */
        call dword ptr OutputDebugStringA
        popad
        mov ebx, 7fffffffh
        mov edi, 80000001h
    b_positive:
        test ebx, 0ffff0000h
        jne fits
        test eax, 0ffff8000h
        je fits
        xor edx, edx
        idiv ebx
        test eax, 0ffff8000h
        je fits
        xor esi, edi
        js negative
        pushad
        push offset szPositiveDivideOverflow   /* 0x100f91cc */
        call dword ptr OutputDebugStringA
        popad
        mov eax, 7fffffffh
        jmp done
    negative:
        pushad
        push offset szNegativeDivideOverflow   /* 0x100f9148 */
        call dword ptr OutputDebugStringA
        popad
        mov eax, 80000001h
        jmp done
    fits:
        mov eax, esi
        mov ebx, edi
    divide:
        mov edx, eax
        sar edx, 16
        shl eax, 16
        idiv ebx
    done:
    }
}

/* The whole function convertFloatToInt(x, to): *to = x, rounded the way the processor is set. naked, because the DLL's has
   no stack frame and VC6 always adds one to a function with inline assembly. Allowed for this one function only. */
#define FLOAT_TO_INT_FUNCTION(name)   /* 0x1007be00 */ \
    __declspec(naked) void name(float x, int* to) \
    { \
        __asm { mov eax, dword ptr [esp + 8] } \
        __asm { fld dword ptr [esp + 4] } \
        __asm { fistp dword ptr [eax] } \
        __asm { ret } \
    }
#pragma warning(default: 4035)
#endif
