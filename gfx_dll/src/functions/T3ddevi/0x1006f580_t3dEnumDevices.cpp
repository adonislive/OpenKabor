/* 0x1006f580 t3dEnumDevices: fills devices, a list with room for 16, with the video cards and what they can do, and gives their number;
   hInstance isn't used. It also keeps the desktop's size, refresh rate and color depth in _t3dgGlobals.device. Before that it reads four
   settings from [Defaults] in eqclient.ini: UseTnL and UseUmbra are on unless the value starts with F, DoProperTinting is on only when
   there is a value that doesn't, and DepthBufferBits is 16, 24 or 32, anything else -1.
   A card computes its vertices in software (bForceSoftwareTnL) when it has no hardware for that, and by its maker and number: every 3dfx,
   NVIDIA below 0x100, Matrox unless the number ends in 527, ATI unless it begins with 49, 4E or 51 (hexadecimal, four digits), so also
   ATI's later cards with other numbers. An S3 card gets its textures cut to at most 256 x 256 (bForceCutTextures). s_bAllowATISVPChange is
   set for an ATI or a Matrox.
   The DLL's own mistakes: the largest size is looked for as 2048 x 1526, so a card with 2048 x 1536 never gets its bit in resolutions;
   s_bAllowATISVPChange is one for all cards and stays as the last one set it, also when the device is made on another; and a card's name
   of more than 490 characters would run over the text of the message about it. */
// COMPILE_FLAGS: /O2
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "T3ddevi.h"

extern "C" int t3dEnumDevices(T3DDeviceEntry* devices, HINSTANCE hInstance)
{
    IDirect3D8* pD3D8;
    int i, adapter, adapters, mode, modes;
    D3DDISPLAYMODE info;
    D3DDISPLAYMODE desktop;
    char text[512];
    D3DCAPS8 caps;
    D3DADAPTER_IDENTIFIER8 identifier;

    GetPrivateProfileString("Defaults", "UseTnL", "*NULL*", text, 128, ".\\eqclient.ini");
    if (text[0] == '*' && text[5] == '*')
        g_bUseTnL = TRUE;
    else if (text[0] == 'F' || text[0] == 'f')
        g_bUseTnL = FALSE;
    else
        g_bUseTnL = TRUE;
    GetPrivateProfileString("Defaults", "UseUmbra", "*NULL*", text, 128, ".\\eqclient.ini");
    if (text[0] == '*' && text[5] == '*')
        g_bUseUmbra = TRUE;
    else if (text[0] == 'F' || text[0] == 'f')
        g_bUseUmbra = FALSE;
    else
        g_bUseUmbra = TRUE;
    GetPrivateProfileString("Defaults", "DepthBufferBits", "*NULL*", text, 128, ".\\eqclient.ini");
    if (text[0] == '*' && text[5] == '*') {
        g_iDesiredDepthBits = -1;
    } else {
        int bits = atoi(text);

        if (bits == 16)
            g_iDesiredDepthBits = 16;
        else if (bits == 24)
            g_iDesiredDepthBits = 24;
        else if (bits == 32)
            g_iDesiredDepthBits = 32;
        else
            g_iDesiredDepthBits = -1;
    }
    GetPrivateProfileString("Defaults", "DoProperTinting", "*NULL*", text, 128, ".\\eqclient.ini");
    if (text[0] == '*' && text[5] == '*')
        g_bDoProperTinting = FALSE;
    else if (text[0] == 'F' || text[0] == 'f')
        g_bDoProperTinting = FALSE;
    else
        g_bDoProperTinting = TRUE;

    device_count = 0;
    device_table = devices;
    pD3D8 = Direct3DCreate8(D3D_SDK_VERSION);
    if (pD3D8 == NULL)
        return device_count;
    if (pD3D8->GetAdapterDisplayMode(0, &desktop) < 0) {
        stfdebug("t3dEnumDevices: GetAdapterDisplayMode failed.\n");
        return device_count;
    }
    _t3dgGlobals.device.desktopWidth = desktop.Width;
    _t3dgGlobals.device.desktopHeight = desktop.Height;
    _t3dgGlobals.device.desktopRefresh = desktop.RefreshRate;
    if (desktop.Format == D3DFMT_X8R8G8B8 || desktop.Format == D3DFMT_A8R8G8B8)
        _t3dgGlobals.device.desktopDepth = 32;
    else
        _t3dgGlobals.device.desktopDepth = 16;

    adapters = pD3D8->GetAdapterCount();
    for (adapter = 0; adapter < adapters; adapter++) {
        if (pD3D8->GetAdapterIdentifier(adapter, 0, &identifier) != D3D_OK) {
            stfdebug("Failed to get adapter identifier. Skipping.\n");
            continue;
        }
        sprintf(text, "Found adapter #%d - %s \n", adapter, identifier.Description);
        stfdebug(text);
        if (pD3D8->GetDeviceCaps(adapter, D3DDEVTYPE_HAL, &caps) != D3D_OK) {
            stfdebug("Failed to get device caps. Skipping.\n");
            continue;
        }

        device_table[device_count].adapter = adapter;
        strncpy(device_table[device_count].description, identifier.Description, 64);
        device_table[device_count].description[63] = 0;
        if (caps.Caps2 & D3DCAPS2_CANRENDERWINDOWED)
            device_table[device_count].bCanRenderWindowed = 1;
        else
            device_table[device_count].bCanRenderWindowed = 0;
        device_table[device_count].type = T3D_DEVICE_D3D;
        device_table[device_count].identifier = identifier.DeviceIdentifier;
        device_table[device_count].bForceSoftwareTnL = 0;
        if (!(caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT))
            device_table[device_count].bForceSoftwareTnL = 1;

        s_bAllowATISVPChange = false;
        if (identifier.VendorId == 0x121A) {                    /* 3dfx */
            device_table[device_count].bForceSoftwareTnL = 1;
        } else if (identifier.VendorId == 0x10DE) {             /* NVIDIA */
            if (identifier.DeviceId < 0x100)
                device_table[device_count].bForceSoftwareTnL = 1;
        } else if (identifier.VendorId == 0x1002) {             /* ATI */
            s_bAllowATISVPChange = true;
            if ((identifier.DeviceId & 0xFF00) != 0x5100 && (identifier.DeviceId & 0xFF00) != 0x4900 &&
                (identifier.DeviceId & 0xFF00) != 0x4E00)
                device_table[device_count].bForceSoftwareTnL = 1;
        } else if (identifier.VendorId == 0x102B) {             /* Matrox */
            s_bAllowATISVPChange = true;
            if ((identifier.DeviceId & 0xFFF) != 0x527)
                device_table[device_count].bForceSoftwareTnL = 1;
        }
        if (device_table[device_count].bForceSoftwareTnL == TRUE)
            stfdebug("Forcing No TnL in t3dEnumDevices().\n");
        if (identifier.VendorId == 0x5333) {                    /* S3 */
            device_table[device_count].bForceCutTextures = 1;
            stfdebug("Forcing cut textures in t3dEnumDevices().\n");
        } else {
            device_table[device_count].bForceCutTextures = 0;
        }

        device_table[device_count].resolutions = 0;
        modes = pD3D8->GetAdapterModeCount(adapter);
        for (mode = 0; mode < modes; mode++) {
            if (pD3D8->EnumAdapterModes(adapter, mode, &info) == D3D_OK) {
                if (info.Format == D3DFMT_R5G6B5 || info.Format == D3DFMT_X1R5G5B5 || info.Format == D3DFMT_A1R5G5B5) {
                    if (info.Width == 640 && info.Height == 480)
                        device_table[device_count].resolutions |= 0x1;
                    else if (info.Width == 800 && info.Height == 600)
                        device_table[device_count].resolutions |= 0x2;
                    else if (info.Width == 1024 && info.Height == 768)
                        device_table[device_count].resolutions |= 0x4;
                    else if (info.Width == 1280 && info.Height == 1024)
                        device_table[device_count].resolutions |= 0x8;
                    else if (info.Width == 1600 && info.Height == 1200)
                        device_table[device_count].resolutions |= 0x10;
                    else if (info.Width == 1920 && info.Height == 1440)
                        device_table[device_count].resolutions |= 0x40;
                    else if (info.Width == 2048 && info.Height == 1526)     /* not 1536 */
                        device_table[device_count].resolutions |= 0x80;
                    else if (info.Width == 1152 && info.Height == 864)
                        device_table[device_count].resolutions |= 0x20;
                    else if (info.Width == 1280 && info.Height == 720)
                        device_table[device_count].resolutions |= 0x100;
                    else if (info.Width == 1600 && info.Height == 900)
                        device_table[device_count].resolutions |= 0x200;
                } else if (info.Format == D3DFMT_X8R8G8B8 || info.Format == D3DFMT_A8R8G8B8) {
                    if (info.Width == 640 && info.Height == 480)
                        device_table[device_count].resolutions |= 0x10000;
                    else if (info.Width == 800 && info.Height == 600)
                        device_table[device_count].resolutions |= 0x20000;
                    else if (info.Width == 1024 && info.Height == 768)
                        device_table[device_count].resolutions |= 0x40000;
                    else if (info.Width == 1280 && info.Height == 1024)
                        device_table[device_count].resolutions |= 0x80000;
                    else if (info.Width == 1600 && info.Height == 1200)
                        device_table[device_count].resolutions |= 0x100000;
                    else if (info.Width == 1920 && info.Height == 1440)
                        device_table[device_count].resolutions |= 0x400000;
                    else if (info.Width == 2048 && info.Height == 1526)     /* not 1536 */
                        device_table[device_count].resolutions |= 0x800000;
                    else if (info.Width == 1152 && info.Height == 864)
                        device_table[device_count].resolutions |= 0x200000;
                    else if (info.Width == 1280 && info.Height == 720)
                        device_table[device_count].resolutions |= 0x1000000;
                    else if (info.Width == 1600 && info.Height == 900)
                        device_table[device_count].resolutions |= 0x2000000;
                }
            }
        }
        device_count++;
        if (device_count >= 16)
            break;
    }

    for (i = 0; i < device_count; i++) {
        sprintf(text, "Adapter #%d - %s :\n", device_table[i].adapter, device_table[i].description);
        stfdebug(text);
        if (pD3D8->CheckDeviceType(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DFMT_X8R8G8B8, FALSE) == D3D_OK)
            g_aDeviceInfo[device_table[i].adapter].b32Bit = true;
        else
            g_aDeviceInfo[device_table[i].adapter].b32Bit = false;
        if (g_aDeviceInfo[device_table[i].adapter].b32Bit == true) {
            if (pD3D8->CheckDeviceType(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DFMT_X8R8G8B8, TRUE) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b32BitWindowed = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b32BitWindowed = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D32) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b32BitD32 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b32BitD32 = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D24X8) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b32BitD24 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b32BitD24 = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D16) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b32BitD16 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b32BitD16 = false;
        }
        sprintf(text, "32Bit = %d, D32 = %d, D24 = %d, D16 = %d \n", g_aDeviceInfo[device_table[i].adapter].b32Bit,
                g_aDeviceInfo[device_table[i].adapter].b32BitD32,
                g_aDeviceInfo[device_table[i].adapter].b32BitD24, g_aDeviceInfo[device_table[i].adapter].b32BitD16);
        stfdebug(text);
        if (pD3D8->CheckDeviceType(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_R5G6B5, D3DFMT_R5G6B5, FALSE) == D3D_OK)
            g_aDeviceInfo[device_table[i].adapter].b565 = true;
        else
            g_aDeviceInfo[device_table[i].adapter].b565 = false;
        if (g_aDeviceInfo[device_table[i].adapter].b565 == true) {
            if (pD3D8->CheckDeviceType(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_R5G6B5, D3DFMT_R5G6B5, TRUE) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b565Windowed = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b565Windowed = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_R5G6B5, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D32) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b565D32 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b565D32 = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_R5G6B5, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D24X8) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b565D24 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b565D24 = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_R5G6B5, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D16) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b565D16 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b565D16 = false;
        }
        sprintf(text, "16Bit(565) = %d, D32 = %d, D24 = %d, D16 = %d \n", g_aDeviceInfo[device_table[i].adapter].b565,
                g_aDeviceInfo[device_table[i].adapter].b565D32,
                g_aDeviceInfo[device_table[i].adapter].b565D24, g_aDeviceInfo[device_table[i].adapter].b565D16);
        stfdebug(text);
        if (pD3D8->CheckDeviceType(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X1R5G5B5, D3DFMT_X1R5G5B5, FALSE) == D3D_OK)
            g_aDeviceInfo[device_table[i].adapter].b1555 = true;
        else
            g_aDeviceInfo[device_table[i].adapter].b1555 = false;
        if (g_aDeviceInfo[device_table[i].adapter].b1555 == true) {
            if (pD3D8->CheckDeviceType(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X1R5G5B5, D3DFMT_X1R5G5B5, TRUE) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b1555Windowed = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b1555Windowed = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X1R5G5B5, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D32) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b1555D32 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b1555D32 = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X1R5G5B5, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D24X8) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b1555D24 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b1555D24 = false;
            if (pD3D8->CheckDeviceFormat(device_table[i].adapter, D3DDEVTYPE_HAL, D3DFMT_X1R5G5B5, D3DUSAGE_DEPTHSTENCIL,
                                         D3DRTYPE_SURFACE, D3DFMT_D16) == D3D_OK)
                g_aDeviceInfo[device_table[i].adapter].b1555D16 = true;
            else
                g_aDeviceInfo[device_table[i].adapter].b1555D16 = false;
        }
        sprintf(text, "16Bit(1555) = %d, D32 = %d, D24 = %d, D16 = %d \n", g_aDeviceInfo[device_table[i].adapter].b1555,
                g_aDeviceInfo[device_table[i].adapter].b1555D32,
                g_aDeviceInfo[device_table[i].adapter].b1555D24, g_aDeviceInfo[device_table[i].adapter].b1555D16);
        stfdebug(text);
    }
    pD3D8->Release();
    return device_count;
}
