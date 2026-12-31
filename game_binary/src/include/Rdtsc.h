// Rdtsc.h - Read Time-Stamp Counter
// Reconstructed from binary analysis of eqgame.exe
//
// Evidence:
//   - Single RDTSC instruction (0F 31) in eqgame.exe, at 0x00559c02 inside GetCpuTicks2
//   - VC6 (c2.dll 8966) has NO intrinsic for RDTSC:
//       * __rdtsc() is VS2005+, does not exist in VC6
//       * #pragma intrinsic has no option for RDTSC on any platform in VC6
//       * QueryPerformanceCounter from kernel32 emits a CALL, not inline 0F 31
//   - The ONLY way c2.dll emits 0F 31 inline is __asm { rdtsc } (same compiler
//     gap that forces Interlocked.h to use __asm { lock inc } for LOCK INC)
//   - Surrounding pattern (AND [t],0 zero-init + MOV [t],EAX/EDX store +
//     reload + (t | 0) subtract) indicates the original source stored the
//     RDTSC result into a local __int64 and returned the subtracted delta
//
// Usage in GetCpuTicks2:
//   __int64 t = 0;
//   RDTSC_READ(t);
//   return (t | 0) - *(__int64*)&g_startTicksLow;

#ifndef RDTSC_H
#define RDTSC_H

// Read the Time-Stamp Counter into an __int64 local.
// t: __int64 variable to receive the TSC value (low 32 in EAX, high 32 in EDX)
// Produces: rdtsc; mov [t], eax; mov [t+4], edx   (2 + 3 + 3 = 8 bytes)
#define RDTSC_READ(t) \
    __asm { rdtsc } \
    __asm { mov dword ptr [t], eax } \
    __asm { mov dword ptr [t+4], edx }

#endif // RDTSC_H
