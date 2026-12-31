// Rdtsc.h -- reading the processor's time stamp counter, and the other timing code of the Hardware module that VC6 has no C form for (bsf,
// the clock chip's ports, a subtraction with borrow). Same form as eqgame's and eqgfx_dx8.dll's Rdtsc.h. It is for
// the 18 processor functions named in Cpuid.h only: do not use this header anywhere else. The names are ours.
#ifndef RDTSC_H
#define RDTSC_H

// 0x1002f6d0, 0x100334c0: the low 32 bits
#define RDTSC_READ_LOW(t) \
    __asm { rdtsc } \
    __asm { mov dword ptr [t], eax }

// 0x10033710: all 64 bits
#define RDTSC_READ_BOTH(high, low) \
    __asm { rdtsc } \
    __asm { mov dword ptr [low], eax } \
    __asm { mov dword ptr [high], edx }

// 0x100333e0: ITERATIONS (Hardware.h) times the slowest bsf, to time the processor with
#define BSF_LOOP \
    __asm { mov eax, 80000000h } \
    __asm { mov bx, ITERATIONS } \
    __asm { again: } \
    __asm { bsf ecx, eax } \
    __asm { dec bx } \
    __asm { jnz again }

// 0x100336f0: the clock's seconds, register 0
#define RTC_READ_SECONDS(value) \
    __asm { xor ax, ax } \
    __asm { out 70h, al } \
    __asm { xor ax, ax } \
    __asm { in al, 71h } \
    __asm { mov word ptr [value], ax }

// 0x100338a0: 64-bit second - first
#define SUBTRACT_64(high, low, high1, low1, high2, low2) \
    __asm { mov eax, dword ptr [low2] } \
    __asm { mov ebx, dword ptr [low1] } \
    __asm { sub eax, ebx } \
    __asm { mov dword ptr [low], eax } \
    __asm { mov eax, dword ptr [high2] } \
    __asm { mov ebx, dword ptr [high1] } \
    __asm { sbb eax, ebx } \
    __asm { mov dword ptr [high], eax }

#endif
