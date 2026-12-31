/* 0x1006dd80 t3dInitializeDevice: makes the 3D device for entry, one of the list t3dEnumDevices 0x1006f580 filled, and gives the window
   hWnd its style, and its size when it isn't the full screen. The size of the picture stands in _t3dgGlobals.device before the call; a
   width of 42 there means the size of the desktop, but 1024 x 768 when that is larger and 640 x 480 when it is smaller. bFullScreen 0
   asks for a window; it becomes the full screen when the card can't draw in a window at this color depth. *depth, 16 or 32, is the color
   depth and comes back as 16 when the card can't do 32.
   When the card refuses, it tries again with a 16-bit depth buffer (only at 16-bit color with a 24-bit one), then with vertices computed
   in software, then without a back buffer that can be locked. A card whose entry already asks for software goes straight to the last of
   these. The refresh rate isn't used here, only by t3dSwitchD3DVideoMode 0x1006ebe0. An entry of type 0 makes no device. Gives 0; -1 for
   an entry of an unknown type, when there is no Direct3D or it can't tell the desktop's mode, when the card refuses all of these tries,
   or when the viewport or the particles' vertex buffer can't be made.
   The DLL's own mistake: desktopDepth is set to the wanted color depth when the card can draw in a window at it, so the later test of the
   wanted depth against the desktop's never finds a difference, and in a window *depth stays as it was also when the desktop has another
   color depth. */
// COMPILE_FLAGS: /O2
#include "T3ddevi.h"

extern "C" int t3dInitializeDevice(T3DDeviceEntry* entry, HWND hWnd, int bFullScreen, int* depth, int bUseCompressedTextures)
{
    bool b565;
    int tries;
    D3DFORMAT format;
    DWORD behavior;
    RECT rect;
    D3DDISPLAYMODE mode;
    D3DPRESENT_PARAMETERS parameters;

    t3dInitDevTextureCacheLinks();
    t3dInitDevRFrameLinks();
    _t3dgGlobals.device.renderNumber = 1;
    _t3dgGlobals.device.bFogEnabled = 1;
    _t3dgGlobals.device.fogColor = 0xFFFFFF;
    _t3dgGlobals.device.fogStartDistance = 0.0f;
    _t3dgGlobals.device.fogEndDistance = 600.0f;
    _t3dgGlobals.device.colorKey = 0xFF00FF;
    _t3dgGlobals.device.gamma = 1.0f;
    if (_t3dgGlobals.device.width == 42) {
        _t3dgGlobals.device.width = _t3dgGlobals.device.desktopWidth;
        _t3dgGlobals.device.height = _t3dgGlobals.device.desktopHeight;
        _t3dgGlobals.device.refresh = _t3dgGlobals.device.desktopRefresh;
        if (_t3dgGlobals.device.width > 1024 || _t3dgGlobals.device.height > 768) {
            _t3dgGlobals.device.width = 1024;
            _t3dgGlobals.device.height = 768;
        }
        if (_t3dgGlobals.device.width < 640 || _t3dgGlobals.device.height < 480) {
            _t3dgGlobals.device.width = 640;
            _t3dgGlobals.device.height = 480;
        }
    }
    _t3dgGlobals.device.bAutoMipMap = 0;
    _t3dgGlobals.device.depth = *depth;
    g_bUseD3DCompressedTextures = bUseCompressedTextures;
    _t3dgGlobals.device.bDXT1 = 0;
    _t3dgGlobals.device.bDXT3 = 0;
    _t3dgGlobals.device.bA4R4G4B4 = 0;
    g_iMemoryUsedForGlobalTextures = 0;
    g_iMemoryUsedForZoneTextures = 0;
    g_iMemoryUsedForUITextures = 0;
    g_iNumberOfTexturesGlobal = 0;
    g_iNumberOfTexturesZone = 0;
    g_iNumberOfTexturesUI = 0;

    switch (entry->type) {
    case T3D_DEVICE_D3D:
        b565 = false;
        _t3dgGlobals.device.pD3D8 = Direct3DCreate8(D3D_SDK_VERSION);
        if (_t3dgGlobals.device.pD3D8 == NULL) {
            stfdebug("t3dInitializeDevice: Direct3DCreate8 failed.\n");
            return -1;
        }
        if (_t3dgGlobals.device.pD3D8->GetAdapterDisplayMode(entry->adapter, &mode) < 0) {
            stfdebug("t3dInitializeDevice: GetAdapterDisplayMode failed.\n");
            return -1;
        }
        _t3dgGlobals.device.type = T3D_DEVICE_D3D;

        if (_t3dgGlobals.device.depth == 16) {
            if (g_aDeviceInfo[entry->adapter].b565 == true) {
                b565 = true;
                stfdebug("t3dInitializeDevice: Using 16bit 565 mode.\n");
            } else {
                b565 = false;
                stfdebug("t3dInitializeDevice: Using 16bit 1555 mode.\n");
            }
        }
        if (_t3dgGlobals.device.depth == 32) {
            if (!g_aDeviceInfo[entry->adapter].b32Bit) {
                stfdebug("t3dInitializeDevice: Asked for 32bit, but card doesn't support it. Reverting to 16bit.\n");
                _t3dgGlobals.device.depth = 16;
                *depth = 16;
            } else {
                stfdebug("t3dInitializeDevice: Using 32bit mode.\n");
            }
        }

        _t3dgGlobals.device.bCanRenderWindowed = 0;
        if (_t3dgGlobals.device.depth == 32) {
            if (g_aDeviceInfo[entry->adapter].b32Bit == true && g_aDeviceInfo[entry->adapter].b32BitWindowed == true) {
                _t3dgGlobals.device.desktopDepth = 32;
                _t3dgGlobals.device.bCanRenderWindowed = 1;
            }
        } else if (_t3dgGlobals.device.depth == 16) {
            if (b565 == true) {
                if (g_aDeviceInfo[entry->adapter].b565 == true && g_aDeviceInfo[entry->adapter].b565Windowed == true) {
                    _t3dgGlobals.device.desktopDepth = 16;
                    _t3dgGlobals.device.bCanRenderWindowed = 1;
                }
            } else if (b565 == false) {
                if (g_aDeviceInfo[entry->adapter].b1555 == true && g_aDeviceInfo[entry->adapter].b1555Windowed == true) {
                    _t3dgGlobals.device.desktopDepth = 16;
                    _t3dgGlobals.device.bCanRenderWindowed = 1;
                }
            }
        }
        _t3dgGlobals.device.bWantFullScreen = bFullScreen;
        _t3dgGlobals.device.bFullScreen = bFullScreen;
        if (!_t3dgGlobals.device.bCanRenderWindowed)
            _t3dgGlobals.device.bFullScreen = 1;
        _t3dgGlobals.device.bFPSEnabled = 0;
        _t3dgGlobals.device.hWnd = hWnd;
        _t3dgGlobals.device.entry = *entry;
        _t3dgGlobals.device.resolutions = entry->resolutions;

        if (_t3dgGlobals.device.bFullScreen == TRUE) {
            SetWindowLong(hWnd, GWL_STYLE, WS_POPUP | WS_VISIBLE | WS_MAXIMIZE);
        } else {
            if (_t3dgGlobals.device.depth != _t3dgGlobals.device.desktopDepth) {
                _t3dgGlobals.device.depth = _t3dgGlobals.device.desktopDepth;
                *depth = _t3dgGlobals.device.desktopDepth;
            }
            SetWindowLong(hWnd, GWL_STYLE, WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX);
            rect.left = 0;
            rect.top = 0;
            rect.right = _t3dgGlobals.device.width;
            rect.bottom = _t3dgGlobals.device.height;
            AdjustWindowRect(&rect, WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);
            SetWindowPos(hWnd, HWND_NOTOPMOST, 0, 0, rect.right - rect.left, rect.bottom - rect.top, SWP_NOMOVE);
        }

        memset(&parameters, 0, sizeof(parameters));
        parameters.Windowed = _t3dgGlobals.device.bFullScreen == FALSE;
        parameters.SwapEffect = D3DSWAPEFFECT_DISCARD;
        parameters.BackBufferWidth = _t3dgGlobals.device.width;
        parameters.BackBufferHeight = _t3dgGlobals.device.height;
        parameters.BackBufferCount = 1;
        if (parameters.Windowed) {
            parameters.BackBufferFormat = mode.Format;
        } else {
            if (_t3dgGlobals.device.depth == 16) {
                if (b565 == true)
                    parameters.BackBufferFormat = D3DFMT_R5G6B5;
                else
                    parameters.BackBufferFormat = D3DFMT_X1R5G5B5;
            } else {
                parameters.BackBufferFormat = D3DFMT_X8R8G8B8;
            }
        }

        format = parameters.BackBufferFormat;
        if (_t3dgGlobals.device.pD3D8->CheckDeviceFormat(entry->adapter, D3DDEVTYPE_HAL, format, 0, D3DRTYPE_TEXTURE,
                                                         D3DFMT_A4R4G4B4) == D3D_OK)
            _t3dgGlobals.device.bA4R4G4B4 = 1;
        if (_t3dgGlobals.device.pD3D8->CheckDeviceFormat(entry->adapter, D3DDEVTYPE_HAL, format, 0, D3DRTYPE_TEXTURE,
                                                         D3DFMT_DXT1) == D3D_OK)
            _t3dgGlobals.device.bDXT1 = 1;
        if (_t3dgGlobals.device.pD3D8->CheckDeviceFormat(entry->adapter, D3DDEVTYPE_HAL, format, 0, D3DRTYPE_TEXTURE,
                                                         D3DFMT_DXT3) == D3D_OK)
            _t3dgGlobals.device.bDXT3 = 1;

        parameters.MultiSampleType = D3DMULTISAMPLE_NONE;
        parameters.EnableAutoDepthStencil = TRUE;
        parameters.AutoDepthStencilFormat = _t3dGetDepthBits(_t3dgGlobals.device.depth, &g_aDeviceInfo[entry->adapter], g_iDesiredDepthBits);
        if (parameters.AutoDepthStencilFormat == D3DFMT_D16)
            stfdebug("t3dInitializeDevice: Using 16bit depth buffer.\n");
        else if (parameters.AutoDepthStencilFormat == D3DFMT_D32)
            stfdebug("t3dInitializeDevice: Using 32bit depth buffer.\n");
        else if (parameters.AutoDepthStencilFormat == D3DFMT_D24X8)
            stfdebug("t3dInitializeDevice: Using 24bit depth buffer.\n");
        parameters.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;

        if (s_bAllowATISVPChange == true)
            behavior = D3DCREATE_MIXED_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
        else
            behavior = D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
        tries = 0;
        if (entry->bForceSoftwareTnL == TRUE) {
            behavior = D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
            tries = 1;
            g_bUseTnL = 0;
            stfdebug("t3dInitializeDevice: Using Software Vertex processing. (forced)\n");
        }
        while (_t3dgGlobals.device.pD3D8->CreateDevice(entry->adapter, D3DDEVTYPE_HAL, _t3dgGlobals.device.hWnd, behavior, &parameters,
                                                       &_t3dgGlobals.device.pD3DDevice8) < 0) {
            if (tries == 0) {
                if (parameters.BackBufferFormat == D3DFMT_R5G6B5 && parameters.AutoDepthStencilFormat == D3DFMT_D24X8) {
                    parameters.AutoDepthStencilFormat = D3DFMT_D16;
                    stfdebug("t3dInitializeDevice: Failed 24bit Z with 16Bit Color, Retrying with 16bit Z.\n");
                    g_aDeviceInfo[entry->adapter].b565D24 = false;
                } else if (parameters.BackBufferFormat == D3DFMT_X1R5G5B5 && parameters.AutoDepthStencilFormat == D3DFMT_D24X8) {
                    parameters.AutoDepthStencilFormat = D3DFMT_D16;
                    stfdebug("t3dInitializeDevice: Failed 24bit Z with 16Bit Color, Retrying with 16bit Z.\n");
                    g_aDeviceInfo[entry->adapter].b1555D24 = false;
                } else {
                    behavior = D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
                    stfdebug("t3dInitializeDevice: Using Software Vertex processing.\n");
                    g_bUseTnL = 0;
                    g_bSoftwareTnL = 1;
                    tries = 1;
                }
            } else if (tries == 1) {
                stfdebug("t3dInitializeDevice: Retrying without lockable backbuffer.\n");
                parameters.Flags = 0;
                tries = 2;
            } else {
                stfdebug("t3dInitializeDevice: CreateDevice failed.\n");
                return -1;
            }
        }

        SetCursor(NULL);
        _t3dgGlobals.device.pD3DDevice8->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &_t3dgGlobals.device.pBackBuffer);
        _t3dgGlobals.device.pD3DDevice8->GetDeviceCaps(&_t3dgGlobals.device.caps);
        _t3dgGlobals.device.b565 = b565 == true;
        if (entry->bForceCutTextures == TRUE) {
            _t3dgGlobals.device.caps.MaxTextureWidth = 256;
            _t3dgGlobals.device.caps.MaxTextureHeight = 256;
        }
        _t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
        _t3dgGlobals.device.pD3DDevice8->Present(NULL, NULL, NULL, NULL);
        _t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET, 0, 1.0f, 0);
        _t3dgGlobals.device.pD3DDevice8->Present(NULL, NULL, NULL, NULL);
        if (s_bAllowATISVPChange == true)
            g_bUseSVP = (_t3dgGlobals.device.caps.PrimitiveMiscCaps & D3DPMISCCAPS_CLIPTLVERTS) == 0;
        else
            g_bUseSVP = 0;

        memset(&_t3dgGlobals.device.viewport, 0, sizeof(_t3dgGlobals.device.viewport));
        _t3dgGlobals.device.viewport.X = 0;
        _t3dgGlobals.device.viewport.Y = 0;
        _t3dgGlobals.device.viewport.Width = _t3dgGlobals.device.width;
        _t3dgGlobals.device.viewport.Height = _t3dgGlobals.device.height;
        _t3dgGlobals.device.viewport.MinZ = 0.0f;
        _t3dgGlobals.device.viewport.MaxZ = 1.0f;
        if (_t3dgGlobals.device.pD3DDevice8->SetViewport(&_t3dgGlobals.device.viewport) < 0) {
            stfdebug("t3dInitializeDevice: t3dD3DCreateViewport failed.\n");
            return -1;
        }
        _t3dgGlobals.device.field_2D8 = 0;
        _t3dgGlobals.device.field_2DC = 0;
        _t3dgGlobals.device.field_2E0 = 0;
        _t3dgGlobals.device.field_2E4 = 0;
        _t3dgGlobals.device.bDisableAlphaFog = 0;
        if (_t3dgGlobals.device.caps.TextureCaps & D3DPTEXTURECAPS_MIPMAP) {
            _t3dgGlobals.device.bMipMap = 1;
            _t3dgGlobals.device.bTrilinear = (_t3dgGlobals.device.caps.TextureFilterCaps & D3DPTFILTERCAPS_MIPFLINEAR) != 0;
        }
        t3dD3DSetDefaultRenderState();
        t3dInitD3DBuffers();
        _t3dParticleSystemSetDevice(_t3dgGlobals.device.pD3DDevice8);
        if (_t3dParticleSystemCreateBuffers() < 0) {
            stfdebug("t3dInitializeDevice: _t3dParticleSystemCreateBuffers failed.\n");
            return -1;
        }
        _t3dgGlobals.device.textureMemory = _t3dgGlobals.device.pD3DDevice8->GetAvailableTextureMem();
        break;
    case 0:
        _t3dgGlobals.device.type = 0;
        break;
    default:
        stfdebug("t3dInitializeDevice: Unknown device type.\n");
        return -1;
    }
    stfdebug("t3dInitializeDevice completed successfully.\n");
    return 0;
}
