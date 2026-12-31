/* Cpuid.h -- asking the processor what it is. VC6 has no C form for cpuid, so the original must have had inline
   assembly too. These are the parts of t3dInitializeLibrary (0x10080650) that need it; the names are ours. */
#ifndef CPUID_H
#define CPUID_H

extern int bMMX;                    /* 0x10a47ea8: 1 with MMX; nothing reads it */
extern int bSSE;                    /* 0x10a47eac: 1 with feature bit 25 (SSE); nothing reads it */
extern int bSSE2;                   /* 0x10a47eb0: 1 with feature bit 26 (SSE2); nothing reads it */
extern int bIntel;                  /* 0x10a47eb8: 1 on an Intel processor of family 5 or later, and on AMD without 3DNow! */
extern int bAMDK3D;                 /* 0x10a47ec0: 1 on AMD with 3DNow! */
extern unsigned int cpuFeatures;    /* 0x10a50f24: the feature bits (Intel); nothing reads it */

/* not 0 when bit 21 of the flags can be changed: then the processor has cpuid */
static __inline int hasCpuid(void)   /* in 0x10080650 */
{
    int changed = 0;

    __asm {
        pushfd
        pop eax
        mov ebx, eax
        xor eax, 200000h
        push eax
        popfd
        pushfd
        pop eax
        push ebx
        popfd
        xor eax, ebx
        mov changed, eax
    }
    return changed;
}

/* vendor: an int, becomes 1 for "GenuineIntel", 2 "AuthenticAMD", 3 "CyrixInstead", 0 another. A macro, because the
   code works on the caller's own variable. */
#define CPU_VENDOR_READ(vendor) \
    __asm { xor eax, eax } \
    __asm { xor ebx, ebx } \
    __asm { xor ecx, ecx } \
    __asm { xor edx, edx } \
    __asm { cpuid } \
    __asm { cmp ebx, 756e6547h } \
    __asm { jne not_intel } \
    __asm { cmp edx, 49656e69h } \
    __asm { jne not_intel } \
    __asm { cmp ecx, 6c65746eh } \
    __asm { jne not_intel } \
    __asm { mov dword ptr [vendor], 1 } \
    __asm { jmp done } \
    __asm { not_intel: } \
    __asm { cmp ebx, 68747541h } \
    __asm { jne not_amd } \
    __asm { cmp edx, 69746e65h } \
    __asm { jne not_amd } \
    __asm { cmp ecx, 444d4163h } \
    __asm { jne not_amd } \
    __asm { mov dword ptr [vendor], 2 } \
    __asm { jmp done } \
    __asm { not_amd: } \
    __asm { cmp ebx, 69727943h } \
    __asm { jne other } \
    __asm { cmp edx, 736e4978h } \
    __asm { jne other } \
    __asm { cmp ecx, 64616574h } \
    __asm { jne other } \
    __asm { mov dword ptr [vendor], 3 } \
    __asm { jmp done } \
    __asm { other: } \
    __asm { mov dword ptr [vendor], 0 } \
    __asm { done: }

static __inline int readIntelFeatures(void)   /* in 0x10080650 */
{
    __asm {
        mov bIntel, 0   /* 0x10a47eb8 */
        mov eax, 1
        mov ebx, 0
        mov ecx, 0
        mov edx, 0
        cpuid
        and eax, 0f00h
        shr eax, 8
        cmp eax, 5
        jl done
        mov bIntel, 1   /* 0x10a47eb8 */
        mov cpuFeatures, edx   /* 0x10a50f24 */
        test edx, 4000000h   /* bit 26: SSE2 */
        je no_bit_26
        mov bSSE2, 1   /* 0x10a47eb0 */
    no_bit_26:
        test edx, 2000000h   /* bit 25: SSE */
        je no_bit_25
        mov bSSE, 1   /* 0x10a47eac */
    no_bit_25:
        test edx, 800000h    /* bit 23: MMX */
        je done
        mov bMMX, 1   /* 0x10a47ea8 */
    done:
    }
    return bIntel;   /* 0x10a47eb8 */
}

static __inline int readAMDFeatures(void)   /* in 0x10080650 */
{
    unsigned int features = 0;

    __asm {
        mov eax, 80000001h
        mov ebx, 0
        mov ecx, 0
        mov edx, 0
        cpuid
        mov features, edx
        mov eax, features
        test eax, 800000h    /* bit 23: MMX */
        je no_mmx
        mov ebx, 1
        mov bMMX, ebx   /* 0x10a47ea8 */
    no_mmx:
        mov eax, features
        test eax, 80000000h  /* bit 31: 3DNow! */
        je no_3dnow
        mov ebx, 1
        mov bAMDK3D, ebx   /* 0x10a47ec0 */
        jmp done
    no_3dnow:
        mov ebx, 1
        mov bIntel, ebx   /* 0x10a47eb8 */
    done:
    }
    return 1;
}

static __inline int readCyrixFeatures(void)   /* in 0x10080650 */
{
    unsigned int features = 0;
    int good = 0;

    __asm {
        mov eax, 80000001h
        mov ebx, 0
        mov ecx, 0
        mov edx, 0
        cpuid
        mov features, edx
        mov eax, features
        test eax, 800000h    /* bit 23: MMX */
        je no_mmx
        mov ebx, 1
        mov bMMX, ebx   /* 0x10a47ea8 */
    no_mmx:
        test eax, 10h        /* bit 4: the time stamp counter */
        je no_bit_4
        mov ebx, 1
        mov good, ebx
        jmp done
    no_bit_4:
        mov ebx, 0
        mov good, ebx
    done:
    }
    return good;
}

/* the whole body of isMMXSupported (0x1005f310): eax becomes 1 when the processor has cpuid and MMX (feature bit 23), else 0,
   and the function returns that eax as it is. A macro, like CPU_VENDOR_READ. */
#define CPU_MMX_TO_EAX   /* 0x1005f310 */ \
    __asm { push ebx } \
    __asm { pushfd } \
    __asm { pop eax } \
    __asm { mov ecx, eax } \
    __asm { xor eax, 200000h } \
    __asm { push eax } \
    __asm { popfd } \
    __asm { pushfd } \
    __asm { pop eax } \
    __asm { push ecx } \
    __asm { popfd } \
    __asm { xor eax, ecx } \
    __asm { je no_mmx } \
    __asm { mov eax, 1 } \
    __asm { cpuid } \
    __asm { test edx, 800000h } \
    __asm { je no_mmx } \
    __asm { mov eax, 1 } \
    __asm { jmp done } \
    __asm { no_mmx: } \
    __asm { xor eax, eax } \
    __asm { done: } \
    __asm { pop ebx }

#endif
