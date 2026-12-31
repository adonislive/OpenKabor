#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dDefineLight, t3dSetLightDefinitionColorIntensityList
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char strings_BlueLight[];   // 0x00603cdc
// 0x004a3d65 CDisplay::InitCommonLights


extern "C" {
    __declspec(selectany) int g_0x006028b4 = 0x63bebc;   // intensity array v1
    __declspec(selectany) int g_0x006028b8 = 0x63b8f0;   // intensity array v1b
#pragma bss_seg(".datz$0063b8f0")
extern "C" { int g_0x0063b8f0; }   // 0x0063b8f0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063bebc")
extern "C" { int g_0x0063bebc; }   // 0x0063bebc zero-fill: placed by its section name
#pragma bss_seg()
    // g_0x005e5368: read as 0.2f (data placement: the literal sits at 0x005e5368)

}
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10



#pragma optimize("y", off)
// 0x004a3d65
void CDisplay::InitCommonLights()
{
    if (World == 0) {
        fdebug(strings_BlueLight + 92, 0, WorldDisplayStarted);   // 0x00564b10; 0x00603d38
    } else {
        float candleColor[3];
        float magicTorchColor[30];
        float torchColor[30];
        float redColor[30];
        float blueColor[30];
        float* wp;
        int i;
        int handle;

        candleColor[0] = 0.996f;
        candleColor[1] = 0.996f;
        candleColor[2] = 0.4f;

        torchColor[0] = 0.996f;
        torchColor[1] = 0.996f;
        torchColor[2] = 0.0f;
        torchColor[3] = 0.957f;
        torchColor[4] = 0.957f;
        wp = (float*)&g_0x0063b8f0;
        for (i = 10; i != 0; i--) { *wp = 0.9999f; wp++; }
        torchColor[5] = 0.0f;
        torchColor[6] = 0.996f;
        torchColor[7] = 0.996f;
        torchColor[8] = 0.0f;
        torchColor[9] = 0.996f;
        torchColor[10] = 0.8812f;
        torchColor[11] = 0.0f;
        torchColor[12] = 0.996f;
        torchColor[13] = 0.996f;
        torchColor[14] = 0.0f;
        torchColor[15] = 0.996f;
        torchColor[16] = 0.996f;
        torchColor[17] = 0.075f;
        torchColor[18] = 0.996f;
        torchColor[19] = 0.996f;
        wp = (float*)&g_0x0063bebc;
        for (i = 10; i != 0; i--) { *wp = 0.9999f; wp++; }
        torchColor[20] = 0.0f;
        torchColor[21] = 0.996f;
        torchColor[22] = 0.8031f;
        torchColor[23] = 0.0f;
        torchColor[24] = 0.996f;
        torchColor[25] = 0.996f;
        torchColor[26] = 0.0f;
        torchColor[27] = 0.996f;
        torchColor[28] = 0.996f;
        torchColor[29] = 0.075f;

        handle = t3dDefineLight(World, strings_BlueLight + 84, 10, (void*)g_0x006028b4, 0, 200, 0);   // 0x007f9944; 0x00603d30
        TorchLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, torchColor);   // 0x007f9b40

        handle = t3dDefineLight(World, strings_BlueLight + 76, 10, (void*)g_0x006028b4, 0, 200, 0);   // 0x007f9944; 0x00603d28
        CandleLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, torchColor);   // 0x007f9b40

        *(float*)&g_0x0063b8f0 = 0.8f;

        handle = t3dDefineLight(World, strings_BlueLight + 64, 1, (void*)g_0x006028b8, 0, 200, 0);   // 0x007f9944; 0x00603d1c
        SmallLanternLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, candleColor);   // 0x007f9b40

        handle = t3dDefineLight(World, strings_BlueLight + 52, 1, (void*)g_0x006028b4, 0, 200, 0);   // 0x007f9944; 0x00603d10
        LargeLanternLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, candleColor);   // 0x007f9b40

        magicTorchColor[0] = 0.4f;
        magicTorchColor[1] = 0.996f;
        magicTorchColor[2] = 0.996f;
        magicTorchColor[3] = 0.4f;
        magicTorchColor[4] = 0.957f;
        magicTorchColor[5] = 0.957f;
        magicTorchColor[6] = 0.4f;
        magicTorchColor[7] = 0.996f;
        magicTorchColor[8] = 0.996f;
        magicTorchColor[9] = 0.4f;
        magicTorchColor[10] = 0.9012f;
        magicTorchColor[11] = 0.996f;
        magicTorchColor[12] = 0.4f;
        magicTorchColor[13] = 0.996f;
        magicTorchColor[14] = 0.996f;
        magicTorchColor[15] = 0.4f;
        magicTorchColor[16] = 0.996f;
        magicTorchColor[17] = 0.996f;
        magicTorchColor[18] = 0.4f;
        magicTorchColor[19] = 0.996f;
        magicTorchColor[20] = 0.996f;
        magicTorchColor[21] = 0.4f;
        magicTorchColor[22] = 0.9031f;
        magicTorchColor[23] = 0.996f;
        magicTorchColor[24] = 0.4f;
        magicTorchColor[25] = 0.996f;
        magicTorchColor[26] = 0.996f;
        magicTorchColor[27] = 0.4f;
        magicTorchColor[28] = 0.996f;
        magicTorchColor[29] = 0.996f;

        handle = t3dDefineLight(World, strings_BlueLight + 40, 10, (void*)g_0x006028b4, 0, 200, 0);   // 0x007f9944; 0x00603d04
        MagicTorchLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, magicTorchColor);   // 0x007f9b40

        handle = t3dDefineLight(World, strings_BlueLight + 32, 1, (void*)g_0x006028b4, 0, 200, 0);   // 0x007f9944; 0x00603cfc
        SmallMagicLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, magicTorchColor);   // 0x007f9b40

        handle = t3dDefineLight(World, strings_BlueLight + 24, 1, (void*)g_0x006028b4, 0, 200, 0);   // 0x007f9944; 0x00603cf4
        LargeMagicLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, magicTorchColor);   // 0x007f9b40

        redColor[0] = 0.5f;
        redColor[1] = 0.26f;
        redColor[2] = 0.0f;
        redColor[3] = 0.5f;
        redColor[4] = 0.26f;
        redColor[5] = 0.0f;
        redColor[6] = 0.5f;
        redColor[7] = 0.26f;
        redColor[8] = 0.0f;
        redColor[9] = 0.5f;
        redColor[10] = 0.26f;
        redColor[11] = 0.0f;
        redColor[12] = 0.5f;
        redColor[13] = 0.26f;
        redColor[14] = 0.0f;
        redColor[15] = 0.5f;
        redColor[16] = 0.26f;
        redColor[17] = 0.0f;
        redColor[18] = 0.5f;
        redColor[19] = 0.26f;
        redColor[20] = 0.0f;
        redColor[21] = 0.5f;
        redColor[22] = 0.26f;
        redColor[23] = 0.0f;
        redColor[24] = 0.5f;
        redColor[25] = 0.26f;
        redColor[26] = 0.0f;
        redColor[27] = 0.5f;
        redColor[28] = 0.26f;
        redColor[29] = 0.0f;

        handle = t3dDefineLight(World, strings_BlueLight + 12, 1, (void*)g_0x006028b4, 0, 200, 0);   // 0x007f9944; 0x00603ce8
        RedLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, redColor);   // 0x007f9b40

        blueColor[0] = 0.16f;
        blueColor[1] = 0.2f;
        blueColor[2] = 0.5f;
        blueColor[3] = 0.16f;
        blueColor[4] = 0.2f;
        blueColor[5] = 0.5f;
        blueColor[6] = 0.16f;
        blueColor[7] = 0.2f;
        blueColor[8] = 0.5f;
        blueColor[9] = 0.16f;
        blueColor[10] = 0.2f;
        blueColor[11] = 0.5f;
        blueColor[12] = 0.16f;
        blueColor[13] = 0.2f;
        blueColor[14] = 0.5f;
        blueColor[15] = 0.16f;
        blueColor[16] = 0.2f;
        blueColor[17] = 0.5f;
        blueColor[18] = 0.16f;
        blueColor[19] = 0.2f;
        blueColor[20] = 0.5f;
        blueColor[21] = 0.16f;
        blueColor[22] = 0.2f;
        blueColor[23] = 0.5f;
        blueColor[24] = 0.16f;
        blueColor[25] = 0.2f;
        blueColor[26] = 0.5f;
        blueColor[27] = 0.16f;
        blueColor[28] = 0.2f;
        blueColor[29] = 0.5f;

        handle = t3dDefineLight(World, strings_BlueLight, 1, (void*)g_0x006028b4, 0, 200, 0);   // 0x007f9944; 0x00603cdc
        BlueLight = handle;
        t3dSetLightDefinitionColorIntensityList(handle, blueColor);   // 0x007f9b40
    }
}
#pragma optimize("y", on)
