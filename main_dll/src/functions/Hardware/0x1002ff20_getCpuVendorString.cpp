#include "Hardware.h"
#include <string.h>
#include "Cpuid.h"

// 0x1002ff20 -- puts the name that cpuid returns for the processor's maker ("GenuineIntel") into text. Returns false without cpuid
bool __cdecl getCpuVendorString(char *text)
{
    if (text) {
        int unused1, unused2;           // never used; the DLL keeps 8 bytes for them on the stack
        char vendor[] = "UnknownVendr";
        __try {
            CPUID_TRY
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
        CPU_VENDOR_TEXT(vendor)
        strcpy(text, vendor);
        return true;
    }
    return false;
}
