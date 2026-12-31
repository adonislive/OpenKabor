/* 0x10080650 t3dInitializeLibrary: gets the library ready for use: finds out the maker of the processor, what it can do and its speed, then
   fills the tables that the rest works with. Finding the speed takes a second. Gives 1, or -10 when the processor is too old (an Intel before
   the Pentium, or a Cyrix without the time stamp counter, feature bit 4), and nothing is filled then.
   The speed is 0 for a Cyrix. The DLL's own mistakes: only 32 bits of the processor's counter are kept, and they run over in that second on a
   processor faster than about 4,280 MHz, so its speed comes out far too low; and the speed is measured before the answer is looked at:
   an Intel before the Pentium and a processor without cpuid don't have that counter (rdtsc), so the program crashes there. */
#include <windows.h>
#include <mmsystem.h>
#include <string.h>
#include "Cpuid.h"
#include "Rdtsc.h"
#include "T3dglob.h"

extern char szPName[6];                             /* 0x100f92ec: the processor's name; t3dGetCPUName returns it */
extern char szIntelName[6];                         /* 0x100f92f4: "INTEL" */
extern char szPOName[6];                            /* 0x100f92fc: "OTHER" */
extern char szAMDName[6];                           /* 0x100f9304: " AMD " */
extern char szCName[6];                             /* 0x100f930c: "CYRIX" */
extern int bCyrixX;                                 /* 0x10a47ec4 */
extern int nSpeed;                                  /* 0x10a47ec8: its speed in MHz; t3dGetCPUSpeed returns it */

int _t3dInitMathGlobals(void);                      /* 0x1007bc50 */
void _t3dInitializeTranslucencyTables(void);        /* 0x10080af0 */
void s3dInitializeLookupTables(void);               /* 0x10080c50 */
int t3dInitParticleCloudTables(void);               /* 0x1005c850 */
void s3dSetJumpTable(void);                         /* 0x1007a3d0 */

static __inline int s3dGetCPUInfo(void)   /* in 0x10080650; the name is the Mac and PPC clients' */
{
    int result = 0;   /* the vendor first, then whether the processor is good enough */

    CPU_VENDOR_READ(result)
    if (result == 0) {
        strcpy(szPName, szPOName);   /* 0x100f92ec, 0x100f92fc */
        result = 1;
    } else if (result == 1) {
        result = readIntelFeatures();
        strcpy(szPName, szIntelName);   /* 0x100f92ec, 0x100f92f4 */
    } else if (result == 2) {
        result = readAMDFeatures();
        strcpy(szPName, szAMDName);   /* 0x100f92ec, 0x100f9304 */
    } else if (result == 3) {
        result = readCyrixFeatures();
        strcpy(szPName, szCName);   /* 0x100f92ec, 0x100f930c */
    }
    return result;
}

static __inline unsigned int GetCpuSpeed(void)   /* in 0x10080650; the name is the PPC client's */
{
    unsigned int first, last;
    int before, start;

    if (strcmp(szPName, szCName) == 0)   /* 0x100f92ec, 0x100f930c */
        return 0;
    before = timeGetTime();
    start = timeGetTime();
    while (start - before <= 1)
        start = timeGetTime();
    first = 0;
    RDTSC_READ_LOW(first)
    while ((int)timeGetTime() - start <= 1002)
        ;
    last = 0;
    RDTSC_READ_LOW(last)
    return (last - first) / 1000000;
}

int t3dInitializeLibrary(void)
{
    int result;
    unsigned int part, rest, i, j, row, sum, value;
    unsigned char* to;

    bIntel = 0;   /* 0x10a47eb8 */
    bAMDK3D = 0;   /* 0x10a47ec0 */
    bCyrixX = 0;   /* 0x10a47ec4 */
    if (hasCpuid()) {
        result = s3dGetCPUInfo();
        nSpeed = GetCpuSpeed();   /* 0x10a47ec8 */
        if (result != 1)
            return -10;
    } else {
        strcpy(szPName, szPOName);   /* 0x100f92ec, 0x100f92fc */
        nSpeed = GetCpuSpeed();   /* 0x10a47ec8 */
    }
    result = _t3dInitMathGlobals();
    to = &_t3dgGlobals.blendTable[0][0][0];         /* part sixteenths of i and the rest of j; nothing reads it */
    rest = 16;
    for (part = 1; part <= 8; part++) {
        row = 0;
        rest--;
        for (i = 0; i < 32; i++) {
            sum = row;
            for (j = 0; j < 32; j++) {
                *to++ = (unsigned char)(sum >> 4);
                sum += rest;
            }
            row += part;
        }
    }
    to = &_t3dgGlobals.additiveTable[0][0][0];      /* i and part sixteenths of j, at most 31; nothing reads it */
    for (part = 1; part <= 16; part++) {
        for (i = 0; i < 32; i++) {
            sum = 0;
            for (j = 0; j < 32; j++) {
                value = (sum >> 4) + i;
                if (value < 32)
                    *to++ = (unsigned char)value;
                else
                    *to++ = 31;
                sum += part;
            }
        }
    }
    _t3dInitializeTranslucencyTables();
    s3dInitializeLookupTables();
    t3dInitParticleCloudTables();
    s3dSetJumpTable();
    return result;
}
