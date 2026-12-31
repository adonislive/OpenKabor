// Interlocked.h - Atomic increment/decrement for CXStr reference counting
// The same file as eqgame's; of its macros this DLL uses INTERLOCKED_INCREMENT and INTERLOCKED_DECREMENT and their _DIRECT forms.
// Reconstructed from binary analysis of eqgame.exe
//
// Evidence:
//   - Mac binary debug paths: Suite/Suite/Interlocked.h, EQGfx_Dx8/INCLUDE/Interlocked.h
//   - Windows binary: 406 instances of F0 FF 00 (lock inc [eax]) + 0F 94 C3 (setz bl) in .text
//   - Mac x86 binary: same call sites use OSAtomicAdd32(1, ptr)
//   - Mac PPC binary: no atomic ops (single-CPU assumption)
//   - Pattern matches 386-era InterlockedIncrement behavior (flags only, no return value)
//   - VC6 inlines copy constructors containing __asm when passing structs by value
//
// The volatile pointer variable must be declared by the caller before invoking.
// This is required because VC6 __asm cannot reference variables
// declared inside a macro's compound statement.
//
// Usage in CXStr copy constructor:
//   if (rep) {
//       int zero;
//       int* volatile vp = (int*)rep;
//       INTERLOCKED_INCREMENT(vp, zero);
//   }

#ifndef INTERLOCKED_H
#define INTERLOCKED_H

// Atomic increment via LOCK INC.
// vp: int* volatile pointing to the refcount
// zero: int variable to receive the SETZ result
// Produces: xor ebx,ebx; mov eax,[vp]; lock inc [eax]; setz bl; mov [zero],ebx
#define INTERLOCKED_INCREMENT(vp, zero) \
    __asm { xor ebx, ebx } \
    __asm { mov eax, dword ptr [vp] } \
    __asm { lock inc dword ptr [eax] } \
    __asm { setz bl } \
    __asm { mov zero, ebx }

// Atomic decrement via LOCK DEC.
// vp: int* volatile pointing to the refcount
// zero: int variable to receive the SETZ result
// Produces: xor ebx,ebx; mov eax,[vp]; lock dec [eax]; setz bl; mov [zero],ebx
#define INTERLOCKED_DECREMENT(vp, zero) \
    __asm { xor ebx, ebx } \
    __asm { mov eax, dword ptr [vp] } \
    __asm { lock dec dword ptr [eax] } \
    __asm { setz bl } \
    __asm { mov zero, ebx }

// Variant without storing the SETZ result. Used when the SETZ value
// is dead (overwritten before being read). Avoids allocating a stack
// variable for the result.
// Produces: xor ebx,ebx; mov eax,[vp]; lock inc [eax]; setz bl
#define INTERLOCKED_INCREMENT_NOSAVE(vp) \
    __asm { xor ebx, ebx } \
    __asm { mov eax, dword ptr [vp] } \
    __asm { lock inc dword ptr [eax] } \
    __asm { setz bl }

// Same for decrement
#define INTERLOCKED_DECREMENT_NOSAVE(vp) \
    __asm { xor ebx, ebx } \
    __asm { mov eax, dword ptr [vp] } \
    __asm { lock dec dword ptr [eax] } \
    __asm { setz bl }

// Direct-address variant of INTERLOCKED_INCREMENT.
// Uses 'offset var' to load the address as an immediate (5B: B8 imm32)
// instead of through a volatile pointer on the stack (7B + 3B).
// Use when the target is a known extern global.
// Produces: xor ebx,ebx; mov eax, offset var; lock inc [eax]; setz bl; mov [zero],ebx
#define INTERLOCKED_INCREMENT_DIRECT(var, zero) \
    __asm { xor ebx, ebx } \
    __asm { mov eax, offset var } \
    __asm { lock inc dword ptr [eax] } \
    __asm { setz bl } \
    __asm { mov zero, ebx }

// Direct-address variant of INTERLOCKED_DECREMENT.
// Produces: xor ebx,ebx; mov eax, offset var; lock dec [eax]; setz bl; mov [zero],ebx
#define INTERLOCKED_DECREMENT_DIRECT(var, zero) \
    __asm { xor ebx, ebx } \
    __asm { mov eax, offset var } \
    __asm { lock dec dword ptr [eax] } \
    __asm { setz bl } \
    __asm { mov zero, ebx }

// Zero-initialize the result variable before the atomic operation.
// Used when the zero variable is declared outside the conditional block
// that guards the LOCK INC, ensuring the initialization is emitted
// unconditionally before the branch.
// Produces: mov dword ptr [zero], 0
#define INTERLOCKED_ZERO_INIT(zero) \
    __asm { mov dword ptr [zero], 0 }

// AND-based zero-initialize. Produces: and dword ptr [zero], 0
// Under /Os (default /O1), the compiler naturally emits AND [mem],0 (4B)
// instead of MOV [mem],0 (7B) for zero-init. This macro reproduces
// that encoding when the compiler's own zero-init is eliminated.
#define INTERLOCKED_ZERO_INIT_AND(zero) \
    __asm { and dword ptr [zero], 0 }

#endif // INTERLOCKED_H
