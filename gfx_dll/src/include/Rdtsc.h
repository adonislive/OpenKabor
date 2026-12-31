/* Rdtsc.h -- reading the processor's time stamp counter. As in the eqgame source
   (src\include\Rdtsc.h): VC6 has no C form for the instruction, so the original must have had inline assembly too.
   Here the code keeps only the low 32 bits. */
#ifndef RDTSC_H
#define RDTSC_H

#define RDTSC_READ_LOW(t) \
    __asm { rdtsc } \
    __asm { mov dword ptr [t], eax }

#endif
