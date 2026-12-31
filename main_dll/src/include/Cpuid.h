// Cpuid.h -- asking the processor what it is. VC6 has no C form for cpuid or for reading and writing the flags, so the original must
// have had inline assembly too. Same form as eqgfx_dx8.dll's Cpuid.h. It is for the 18 processor functions of the
// Hardware module only (0x1002f580..0x1002fac0, 0x1002ff20, 0x100333e0..0x100338a0): do not use this header anywhere else.
// Each macro is the assembly of one function and works on that function's own variables; the names are ours.
#ifndef CPUID_H
#define CPUID_H

extern int bMMX;                        // 0x1028cda8: 1 with MMX (feature bit 23); nothing reads it
extern int bCMOV;                       // 0x1028cdb0: 1 with conditional moves (feature bit 15); nothing reads it
extern int hasCpuid;                    // 0x1028cdb8: not 0 when the processor has cpuid

// 0x1002f580: not 0 when bit 21 of the flags can be changed
#define CPU_CPUID_CHECK \
    __asm { pushfd } \
    __asm { pop eax } \
    __asm { mov ebx, eax } \
    __asm { xor eax, 200000h } \
    __asm { push eax } \
    __asm { popfd } \
    __asm { pushfd } \
    __asm { pop eax } \
    __asm { push ebx } \
    __asm { popfd } \
    __asm { xor eax, ebx } \
    __asm { mov hasCpuid, eax }   /* 0x1028cdb8 */

// 0x1002f5a0: a CPUMAKER_ word of Hardware.h, for "GenuineIntel", for "AuthenticAMD" or for another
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
    __asm { mov dword ptr [vendor], CPUMAKER_INTEL } \
    __asm { jmp done } \
    __asm { not_intel: } \
    __asm { cmp ebx, 68747541h } \
    __asm { jne other } \
    __asm { cmp edx, 69746e65h } \
    __asm { jne other } \
    __asm { cmp ecx, 444d4163h } \
    __asm { jne other } \
    __asm { mov dword ptr [vendor], CPUMAKER_AMD } \
    __asm { jmp done } \
    __asm { other: } \
    __asm { mov dword ptr [vendor], CPUMAKER_OTHER } \
    __asm { done: }

// 0x1002f610: conditional moves (bit 15) and MMX (bit 23)
#define CPU_INTEL_FEATURES(features) \
    __asm { mov eax, 1 } \
    __asm { mov ebx, 0 } \
    __asm { mov ecx, 0 } \
    __asm { mov edx, 0 } \
    __asm { cpuid } \
    __asm { mov dword ptr [features], edx } \
    __asm { mov ecx, 0 } \
    __asm { mov eax, dword ptr [features] } \
    __asm { test eax, 8000h } \
    __asm { je no_cmov } \
    __asm { mov ecx, 1 } \
    __asm { mov bCMOV, ecx }   /* 0x1028cdb0 */ \
    __asm { xor ebx, ebx } \
    __asm { no_cmov: } \
    __asm { mov ecx, 0 } \
    __asm { mov eax, dword ptr [features] } \
    __asm { test eax, 800000h } \
    __asm { je no_mmx } \
    __asm { mov ecx, 1 } \
    __asm { mov bMMX, ecx }   /* 0x1028cda8 */ \
    __asm { no_mmx: }

// 0x1002f670: MMX (bit 23) and 3DNow! (bit 31)
#define CPU_AMD_FEATURES(features) \
    __asm { mov eax, 80000001h } \
    __asm { mov ebx, 0 } \
    __asm { mov ecx, 0 } \
    __asm { mov edx, 0 } \
    __asm { cpuid } \
    __asm { mov dword ptr [features], edx } \
    __asm { mov eax, dword ptr [features] } \
    __asm { test eax, 800000h } \
    __asm { je no_mmx } \
    __asm { mov ebx, 1 } \
    __asm { mov bMMX, ebx }   /* 0x1028cda8 */ \
    __asm { no_mmx: } \
    __asm { mov eax, dword ptr [features] } \
    __asm { test eax, 80000000h } \
    __asm { je no_3dnow } \
    __asm { mov ebx, 1 } \
    __asm { mov bAMDK3D, ebx }   /* 0x1028cdb4 */ \
    __asm { no_3dnow: }

// 0x1002f850: supported becomes 0 when bit 21 of the flags can't be changed
#define CPU_CPUID_SUPPORT(supported) \
    __asm { pushfd } \
    __asm { pop eax } \
    __asm { mov ecx, eax } \
    __asm { xor eax, 200000h } \
    __asm { push eax } \
    __asm { popfd } \
    __asm { pushfd } \
    __asm { pop eax } \
    __asm { xor eax, ecx } \
    __asm { jnz support } \
    __asm { mov dword ptr [supported], 0 } \
    __asm { support: }

// 0x1002f990: bit 0 is 1 when the zero flag, set before a division, is still set after it: Intel's processors clear it
#define CPU_CLONE_CHECK(type) \
    __asm { mov ax, 5555h } \
    __asm { xor dx, dx } \
    __asm { mov cx, 2 } \
    __asm { div cx } \
    __asm { clc } \
    __asm { jnz no_clone } \
    __asm { jmp clone } \
    __asm { no_clone: } \
    __asm { stc } \
    __asm { clone: } \
    __asm { pushf } \
    __asm { pop ax } \
    __asm { and al, 1 } \
    __asm { xor al, 1 } \
    __asm { mov word ptr [type], ax }

// 0x1002f9d0: 0 on an 8086 (bits 12..15 of the flags are always set)
#define CPU_CHECK_8086(type) \
    __asm { pushf } \
    __asm { pop ax } \
    __asm { mov cx, ax } \
    __asm { and ax, 0fffh } \
    __asm { push ax } \
    __asm { popf } \
    __asm { pushf } \
    __asm { pop ax } \
    __asm { and ax, 0f000h } \
    __asm { cmp ax, 0f000h } \
    __asm { mov word ptr [type], 0 } \
    __asm { je is_8086 } \
    __asm { mov word ptr [type], 0ffffh } \
    __asm { is_8086: } \
    __asm { push cx } \
    __asm { popf } \
    __asm { mov ax, word ptr [type] }

// 0x1002fa20: 2 on a 286 (bits 12..15 of the flags are always clear)
#define CPU_CHECK_286(type) \
    __asm { pushf } \
    __asm { pop cx } \
    __asm { mov bx, cx } \
    __asm { or cx, 0f000h } \
    __asm { push cx } \
    __asm { popf } \
    __asm { pushf } \
    __asm { pop ax } \
    __asm { and ax, 0f000h } \
    __asm { mov word ptr [type], 2 } \
    __asm { jz is_286 } \
    __asm { mov word ptr [type], 0ffffh } \
    __asm { is_286: } \
    __asm { push bx } \
    __asm { popf } \
    __asm { mov ax, word ptr [type] }

// 0x1002fa70: 3 on a 386 (bit 18 of the flags can't be changed)
#define CPU_CHECK_386(type) \
    __asm { mov bx, sp } \
    __asm { and sp, 0fffch } \
    __asm { pushfd } \
    __asm { pop eax } \
    __asm { mov ecx, eax } \
    __asm { xor eax, 40000h } \
    __asm { push eax } \
    __asm { popfd } \
    __asm { pushfd } \
    __asm { pop eax } \
    __asm { xor eax, ecx } \
    __asm { mov word ptr [type], 3 } \
    __asm { jz is_386 } \
    __asm { mov word ptr [type], 0ffffh } \
    __asm { is_386: } \
    __asm { push ecx } \
    __asm { popfd } \
    __asm { mov sp, bx } \
    __asm { mov ax, word ptr [type] } \
    __asm { and eax, 0ffffh }

// 0x1002f8e0, 0x1002fac0, 0x1002ff20: the maker's name, 12 characters
#define CPU_VENDOR_TEXT(text) \
    __asm { xor eax, eax } \
    __asm { cpuid } \
    __asm { mov dword ptr [text], ebx } \
    __asm { mov dword ptr [text+4], edx } \
    __asm { mov dword ptr [text+8], ecx }

// 0x1002f8e0: eax should be the highest number that cpuid takes, but it never is (see there)
#define CPU_FEATURE_BITS(features) \
    __asm { cmp eax, 1 } \
    __asm { jl too_old } \
    __asm { xor eax, eax } \
    __asm { inc eax } \
    __asm { cpuid } \
    __asm { mov dword ptr [features], edx } \
    __asm { too_old: } \
    __asm { mov eax, dword ptr [features] }

// 0x1002fac0: eax should be the highest number that cpuid takes, but it never is (see 0x1002f8e0)
#define CPU_FAMILY_READ(family, model, stepping) \
    __asm { cmp eax, 1 } \
    __asm { jl too_old } \
    __asm { xor eax, eax } \
    __asm { inc eax } \
    __asm { cpuid } \
    __asm { mov byte ptr [stepping], al } \
    __asm { and byte ptr [stepping], 0fh } \
    __asm { and al, 0f0h } \
    __asm { shr al, 4 } \
    __asm { mov byte ptr [model], al } \
    __asm { and eax, 0f00h } \
    __asm { shr eax, 8 } \
    __asm { and eax, 0fh } \
    __asm { mov word ptr [family], ax } \
    __asm { too_old: } \
    __asm { mov ax, word ptr [family] }

// 0x1002ff20: raises an exception on a processor without cpuid
#define CPUID_TRY \
    __asm { xor eax, eax } \
    __asm { xor ebx, ebx } \
    __asm { xor ecx, ecx } \
    __asm { xor edx, edx } \
    __asm { cpuid }

#endif
