// Hardware.h -- what the processor is and how fast (0x1002f580..0x1002fb7f, 0x100332e0..0x100338d3), and the report about the computer for the server
// (0x1002fb80..0x10030315).
// 0x1002f850..0x1002fb7f and 0x100332e0..0x100338d3 are Intel's sample code ("Basic CPU and speed detection routines", 1995) in the form of Bill
// Oatman's CpuId.cpp (1998), which is on the web: FREQ_INFO, processor_cycles, clone_flag and the words CLONE_MASK to ROUND_THRESHOLD are its names.
// The other names are ours; HardwareDevice has the keys of eqhardware.ini.
#ifndef HARDWARE_H
#define HARDWARE_H

#include <windows.h>

struct HardwareDevice {                 // 0x614 bytes: one adapter in eqhardware.ini
    char description[0x200];            // +0x000
    char driver[0x200];                 // +0x200
    int deviceID;                       // +0x400
    char driverVersion[0x200];          // +0x404
    int revision;                       // +0x604
    int subSysID;                       // +0x608
    int vendorID;                       // +0x60c
    int whqlLevel;                      // +0x610
};

struct HardwareInfo {                   // 0xc288 bytes: eqhardware.ini
    int videoCount;                     // +0x0000
    int audioCount;                     // +0x0004
    HardwareDevice video[0x10];         // +0x0008
    HardwareDevice audio[0x10];         // +0x6148: only the descriptions are read
};

// Makers of processors (0x1002f5a0)
#define CPUMAKER_OTHER 0
#define CPUMAKER_INTEL 1
#define CPUMAKER_AMD 2

// Intel's words for measuring the speed
#define CLONE_MASK 0x8000               // added to the processor's family (0x1002f880) when it isn't Intel's
#define MAXCLOCKS 150                   // the most cycles for one bsf that 0x100332e0 accepts
#define ITERATIONS 4000                 // how many bsf instructions are timed together
#define SAMPLINGS 10                    // how many times they are timed
#define MAX_TRIES 20                    // how often the cycle counter is compared at most
#define TOLERANCE 1                     // how many MHz the last three speeds may differ from their average
#define ROUND_THRESHOLD 6               // tenths of a MHz: from here on it is rounded up

struct FREQ_INFO {                      // what 0x100332e0 returns
    unsigned int in_cycles;             // +0x00: processor cycles counted
    unsigned int ex_ticks;              // +0x04: the microseconds in which they were counted
    unsigned int raw_freq;              // +0x08: MHz, rounded down
    unsigned int norm_freq;             // +0x0c: MHz, rounded; goes into the report
};

extern wchar_t *cpuMakerText;            // 0x100595fc: L"INTEL"; for an AMD processor the next one is copied over it. Nothing reads it
extern wchar_t *cpuMakerTextAMD;         // 0x10059600: L" AMD "
extern unsigned int processor_cycles[];  // 0x10059778: how many cycles one bsf takes, by the processor's family
extern int cpuMaker;                     // 0x1028cda4: the processor's maker, a CPUMAKER_ word
extern int bIntel;                       // 0x1028cdac: 1 for an Intel processor; nothing reads it
extern int bAMDK3D;                      // 0x1028cdb4: 1 for an AMD processor with 3DNow!; nothing reads it
extern int cpuSpeed;                     // 0x1028cdbc: the processor's speed in MHz
extern int clone_flag;                   // 0x1028cdc0: 1 when the processor isn't Intel's
extern int graphicsCardZero;             // 0x1028cdc4: always 0; goes into the report for each display adapter
extern int graphicsCardCount;            // 0x1028cdc8: how many display adapters there are

int __cdecl checkCpuidSupport();
int __cdecl identifyCpuMaker();
void __cdecl readIntelFeatures();
void __cdecl readAMDFeatures();
unsigned int __cdecl getCpuCycleCount();
int __cdecl measureCpuMhz();
void __cdecl initializeCpuInfo();
int __cdecl getCpuSpeedChoice();

unsigned short __cdecl wincpuidsupport();
unsigned short __cdecl wincpuid();
unsigned int __cdecl wincpufeatures();
unsigned short __cdecl check_clone();
unsigned short __cdecl check_8086();
unsigned short __cdecl check_80286();
unsigned short __cdecl check_80386();
unsigned short __cdecl check_IDProc();
int WINAPI countGraphicsCard(GUID *guid, char *description, char *name, void *context);
int WINAPI packGraphicsCard(GUID *guid, char *description, char *name, void *context);
void __cdecl packGraphicsCards();
unsigned int __cdecl getTotalPhysicalMemory();
short __cdecl getMemoryChoice();
void __cdecl loadHardwareInfoFromIni(HardwareInfo *hardware);
bool __cdecl getCpuVendorString(char *text);
void __cdecl collectAndSendSystemInfo(void *message, int kind);
FREQ_INFO __cdecl wincpuspeed(int clocks);
FREQ_INFO __cdecl GetBSFCpuSpeed(unsigned int cycles);
FREQ_INFO __cdecl GetRDTSCCpuSpeed();
int __cdecl GetCmosTick();
void __cdecl cpuTimeStamp(unsigned int *high, unsigned int *low);
FREQ_INFO __cdecl GetCmosCpuSpeed();
unsigned int __cdecl diffTime64(unsigned int startHigh, unsigned int startLow, unsigned int endHigh, unsigned int endLow, unsigned int *high,
                                unsigned int *low);

#endif
