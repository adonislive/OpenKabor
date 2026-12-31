#include "Hardware.h"
#include "Comms.h"
#include "Messages.h"
#include "Utf8.h"
#include <string.h>
#include <wchar.h>

// 0x1002fff0 -- answers the server's question about the computer with a message whose number is kind. The two texts of the question go back with the
// answer. Mistakes of the DLL: firstText and text have no end when the server's texts have 19 and 127 characters or more; FreeLibrary is called also
// when library is 0
void __cdecl collectAndSendSystemInfo(void *message, int kind)
{
    HardwareInfo hardware;
    wchar_t text[0x80];
    OSVERSIONINFOA version;
    wchar_t firstText[0x14];
    SYSTEM_INFO system;
    MEMORYSTATUS memory;
    FREQ_INFO frequency;
    char vendor[13];
    int i;

    unpack_begin(message);
    wcsncpy(firstText, IncommingConvert(unpack_string()), 0x13);
    wcsncpy(text, IncommingConvert(unpack_string()), 0x7f);
    strcpy(vendor, "UnknownVendr");
    GetSystemInfo(&system);
    getCpuVendorString(vendor);
    // These four are taken out before wincpuspeed is called: read in the calls below, the bytes differ
    int revision = system.wProcessorRevision;
    int vendorStart = *(int *)&vendor[0];
    int vendorMiddle = *(int *)&vendor[4];
    int vendorEnd = *(int *)&vendor[8];
    frequency = wincpuspeed(0);

    pack_begin(kind);
    pack_string(OutgoingConvert(firstText));
    pack_string(OutgoingConvert(text));
    pack_long(revision);
    pack_long(0);
    pack_long(vendorStart);
    pack_long(vendorMiddle);
    pack_long(vendorEnd);
    pack_long(frequency.norm_freq);
    pack_long(getTotalPhysicalMemory());
    packGraphicsCards();

    memset(&version, 0, sizeof(version));
    version.dwOSVersionInfoSize = sizeof(version);
    GetVersionExA(&version);
    pack_long(version.dwPlatformId);
    pack_long(version.dwMajorVersion);
    pack_long(version.dwMinorVersion);
    pack_string(version.szCSDVersion);

    GlobalMemoryStatus(&memory);
    pack_long(memory.dwTotalPhys);
    pack_long(memory.dwAvailPhys);
    pack_long(memory.dwTotalPageFile);
    pack_long(memory.dwAvailPageFile);
    pack_long(memory.dwTotalVirtual);
    pack_long(memory.dwAvailVirtual);
    pack_long(memory.dwMemoryLoad);

    memset(&hardware, 0, sizeof(hardware));
    loadHardwareInfoFromIni(&hardware);
    pack_long(hardware.videoCount);
    for (i = 0; i < hardware.videoCount; i++) {
        pack_string(hardware.video[i].description);
        pack_string(hardware.video[i].driver);
        pack_long(hardware.video[i].deviceID);
        pack_string(hardware.video[i].driverVersion);
        pack_long(hardware.video[i].revision);
        pack_long(hardware.video[i].subSysID);
        pack_long(hardware.video[i].vendorID);
        pack_long(hardware.video[i].whqlLevel);
    }
    pack_long(hardware.audioCount);
    for (i = 0; i < hardware.audioCount; i++)
        pack_string(hardware.audio[i].description);

    HMODULE library = LoadLibraryA("dpnhpast.dll");   // the test for DirectX 8.1: whether one of its files is there
    if (library == 0)
        pack_string("Less than 8.1");
    else
        pack_string("8.1 or better");
    FreeLibrary(library);
    sendPackedMessage();
}
