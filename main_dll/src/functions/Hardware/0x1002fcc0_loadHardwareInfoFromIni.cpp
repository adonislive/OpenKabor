#include "Hardware.h"
#include <io.h>
#include <stdio.h>
#include <string.h>

// 0x1002fcc0 -- reads eqhardware.ini, if it is there. Mistake of the DLL: with more than 16 adapters in the file it writes past the end of the arrays
void __cdecl loadHardwareInfoFromIni(HardwareInfo *hardware)
{
    char key[0x80];
    int i;

    if (_access(".//eqhardware.ini", 0) == 0) {
        memset(key, 0, sizeof(key));
        hardware->videoCount = GetPrivateProfileIntA("Video", "NumAdapters", 0, ".//eqhardware.ini");
        for (i = 0; i < hardware->videoCount; i++) {
            sprintf(key, "Description%d", i);
            GetPrivateProfileStringA("Video", key, "*NULL*", hardware->video[i].description, sizeof(hardware->video[i].description), ".//eqhardware.ini");
            sprintf(key, "Driver%d", i);
            GetPrivateProfileStringA("Video", key, "*NULL*", hardware->video[i].driver, sizeof(hardware->video[i].driver), ".//eqhardware.ini");
            sprintf(key, "DriverVersion%d", i);
            GetPrivateProfileStringA("Video", key, "*NULL*", hardware->video[i].driverVersion, sizeof(hardware->video[i].driverVersion), ".//eqhardware.ini");
            sprintf(key, "DeviceID%d", i);
            hardware->video[i].deviceID = GetPrivateProfileIntA("Video", key, 0, ".//eqhardware.ini");
            sprintf(key, "Revision%d", i);
            hardware->video[i].revision = GetPrivateProfileIntA("Video", key, 0, ".//eqhardware.ini");
            sprintf(key, "SubSysID%d", i);
            hardware->video[i].subSysID = GetPrivateProfileIntA("Video", key, 0, ".//eqhardware.ini");
            sprintf(key, "VendorID%d", i);
            hardware->video[i].vendorID = GetPrivateProfileIntA("Video", key, 0, ".//eqhardware.ini");
            sprintf(key, "WHQLLevel%d", i);
            hardware->video[i].whqlLevel = GetPrivateProfileIntA("Video", key, 0, ".//eqhardware.ini");
        }
        hardware->audioCount = GetPrivateProfileIntA("Audio", "NumAdapters", 0, ".//eqhardware.ini");
        for (i = 0; i < hardware->audioCount; i++) {
            sprintf(key, "Description%d", i);
            GetPrivateProfileStringA("Audio", key, "*NULL*", hardware->audio[i].description, sizeof(hardware->audio[i].description), ".//eqhardware.ini");
        }
    }
}
