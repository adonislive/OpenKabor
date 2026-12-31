#include <string.h>  // memset, _stricmp (the real C runtime header)
#include "SoundManager.h"
// 0x0054e6ee SoundManager::SoundManager
// member fn, ECX=this (ESI), RET 0x1c (7 stack args), __EH_prolog (cookie 0x5db4fe)
// Source shape: enumerate target declared __declspec(dllimport) -- c2 materializes the __imp__ slot
//     into a callee-saved reg AT THE CALL (after the arg staging), so the two arg-setup
//     blocks are no longer identical suffixes and sizeopt keeps the latch's push block.
// (twin 0x0054f119 SampleSound::GuaranteeStopped)

extern "C" __declspec(dllimport) int __stdcall AIL_startup();                          // 0x005e3404 AIL_startup
extern "C" __declspec(dllimport) int __stdcall AIL_open_XMIDI_driver(int);                       // 0x005e3408 AIL_open_XMIDI_driver
extern "C" __declspec(dllimport) int __stdcall AIL_open_digital_driver(int, int, int, int);        // 0x005e340c AIL_open_digital_driver
extern "C" __declspec(dllimport) int __stdcall AIL_enumerate_3D_providers(int*, int*, char**); // 0x005e3374 AIL_enumerate_3D_providers
extern "C" __declspec(dllimport) int __stdcall AIL_open_3D_provider(int);                       // 0x005e333c AIL_open_3D_provider
extern "C" __declspec(dllimport) int __stdcall AIL_open_3D_listener(int);                       // 0x005e3338 AIL_open_3D_listener
extern "C" __declspec(dllimport) void __stdcall AIL_set_3D_speaker_type(int, int);                 // 0x005e3334 AIL_set_3D_speaker_type
extern char strings_MilesFast2DPositionalAudio[]; // string; 0x00622ec0

extern "C" void MSS_auto_cleanup();   // 0x0056cf40 _MSS_auto_cleanup (library_names.h:139; Miles cleanup.obj = O2.obj; this file's types kept)

#include "MidiHandler.h"

SoundManager::SoundManager(int count3D, int countFlat, bool openMidi, int rate, int bits, bool stereo, enum SpeakerType speakerType)   // 0x0054e6ee
{
    // One source line, AIL_startup();  -- mss.h:3087
    // #define AIL_startup() (MSS_auto_cleanup(),AIL_startup())
    MSS_auto_cleanup();   // 0x0056cf40
    AIL_startup(); // 0x005e3404

    StreamHandle = 0;
    SpeakerType = speakerType;
    StreamFile[0] = 0;
    XmidiDriver = 0;
    DigitalDriver = 0;
    Environment = 0;
    Provider3D = 0;
    Listener3D = 0;
    memset(PoolSizesFlat, 0, sizeof(PoolSizesFlat));  // 0x005c6810
    memset(PoolSizes3D, 0, sizeof(PoolSizes3D));  // 0x005c6810
    memset(PoolsFlat, 0, sizeof(PoolsFlat));  // 0x005c6810
    memset(Pools3D, 0, sizeof(Pools3D));  // 0x005c6810
    ListenerX = 0.0f;
    AssetCount = 0;
    DlsFile = 0;
    ListenerY = 0.0f;
    DlsDevice = 0;
    DlsBuffer = 0;
    ListenerZ = 0.0f;
    Unknown2C = 0;
    AssetList = 0;
    ListenerAngle = 0.0f;
    MidiInstance = 0;
    StreamVolume = 1.0f;

    if (openMidi) {
        XmidiDriver = AIL_open_XMIDI_driver(0); // 0x005e3408
        if (XmidiDriver != 0) {
            MidiInstance = new MidiHandler(this);   // 0x0054f54c
        }
    }
    if (countFlat > 0) {
        DigitalDriver = AIL_open_digital_driver(rate, bits, (stereo != 0) + 1, 0); // 0x005e340c
        if (DigitalDriver != 0) {
            AddPool((InstanceType)0, 0, countFlat); // 0x0054e98c
        }
    }
    if (DigitalDriver != 0 && count3D > 0) {
        char* providerName = 0;
        int providerHandle = 0;
        int index = 0;
        while (AIL_enumerate_3D_providers(&index, &providerHandle, &providerName) != 0) { // 0x005e3374
            if (_stricmp(providerName, strings_MilesFast2DPositionalAudio) == 0) {  // 0x005ca3d0; "Miles Fast 2D Positional Audio"; 0x00622ec0
                Provider3D = providerHandle;
                AIL_open_3D_provider(Provider3D); // 0x005e333c
                Listener3D = AIL_open_3D_listener(Provider3D); // 0x005e3338
                AIL_set_3D_speaker_type(Provider3D, SpeakerType); // 0x005e3334
                break;
            }
        }
        AddPool((InstanceType)1, 0, count3D); // 0x0054e98c
    }
}
