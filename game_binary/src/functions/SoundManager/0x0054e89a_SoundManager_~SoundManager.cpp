#include "SoundObject.h"
#include "SoundManager.h"
#include "AudioObject.h"
#include "MidiHandler.h"
#include "SoundAsset.h"
// 0x0054e89a SoundManager::~SoundManager
// member function, this=ESI, callee-saved EBX,ESI,EDI,EBP
// PUSH ECX for local int counter

extern "C" __declspec(dllimport) void __stdcall AIL_DLS_unload(int,int);  // 0x005e33e8 AIL_DLS_unload
extern "C" __declspec(dllimport) void __stdcall AIL_DLS_close(int,int);  // 0x005e33ec AIL_DLS_close
extern "C" __declspec(dllimport) void __stdcall AIL_close_XMIDI_driver(int);  // 0x005e33f0 AIL_close_XMIDI_driver
extern "C" __declspec(dllimport) void __stdcall AIL_close_3D_listener(int);  // 0x005e33f4 AIL_close_3D_listener
extern "C" __declspec(dllimport) void __stdcall AIL_close_3D_provider(int);  // 0x005e33f8 AIL_close_3D_provider
extern "C" __declspec(dllimport) void __stdcall AIL_close_digital_driver(int);  // 0x005e33fc AIL_close_digital_driver
extern "C" __declspec(dllimport) void __stdcall AIL_shutdown();  // 0x005e3400 AIL_shutdown


SoundManager::~SoundManager()   // 0x0054e89a
{
    StreamingStop();   // 0x0054edb1

    int i = 0;
    do {
        AudioObject* nxt = 0;
        while (Pools3D[i] != 0) {
            nxt = Pools3D[i]->Next;
            Pools3D[i]->Release(); // 0x0054efb2
            Pools3D[i] = nxt;
        }
        AudioObject* nxt2;
        while (PoolsFlat[i] != 0) {
            AudioObject* node = PoolsFlat[i];
            nxt2 = node->Next;
            node->Release(); // 0x0054efb2
            PoolsFlat[i] = nxt2;
        }
        i++;
    } while (i != 6);

    if (MidiInstance != 0) {
        MidiInstance->Release(); // 0x0054efb2
    }

    if (XmidiDriver != 0) {
        if (DlsFile != 0) {
            AIL_DLS_unload(DlsDevice, DlsFile); // 0x005e33e8
        }
        if (DlsDevice != 0) {
            AIL_DLS_close(DlsDevice, 0); // 0x005e33ec
        }
        ::operator delete(DlsBuffer);  // 0x005c63b3
        AIL_close_XMIDI_driver(XmidiDriver); // 0x005e33f0
        XmidiDriver = 0;
    }

    SoundAsset* asset = AssetList;
    while (asset != 0) {
        SoundAsset* nxt = asset->Next;
        asset->YourManagerDeleted(); // 0x0054f963
        asset = nxt;
    }

    if (Listener3D != 0) {
        AIL_close_3D_listener(Listener3D); // 0x005e33f4
        Listener3D = 0;
    }
    if (Provider3D != 0) {
        AIL_close_3D_provider(Provider3D); // 0x005e33f8
        Provider3D = 0;
    }
    if (DigitalDriver != 0) {
        AIL_close_digital_driver(DigitalDriver); // 0x005e33fc
        DigitalDriver = 0;
    }
    AIL_shutdown(); // 0x005e3400
}
