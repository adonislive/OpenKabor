/* 0x1006ebe0 t3dSwitchD3DVideoMode: sets the card to the size, color depth, refresh rate and window or full screen that stand in
   _t3dgGlobals.device. The back buffer, the vertex buffers and the fonts don't last through that; they are given up before and made again
   after it. When the card refuses, it tries again, at last without a back buffer that can be locked. A call while another one is at work
   does nothing and gives 0. Otherwise 0, or -1 when no 3D device was started, Direct3D can't tell the desktop's mode, the card refuses
   every try, or the particles' vertex buffer or the viewport can't be made. But for the first of these, the buffers and fonts are gone
   then or only partly made again.
   The DLL's own mistake: it asks the first card for the desktop's colors, also when the device is on another one. That matters only in a
   window, when the desktops of the two have different color formats. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "T3ddevi.h"

extern "C" HRESULT __stdcall D3DXGetErrorStringA(HRESULT hr, char* text, UINT size);     /* 0x1008bb05 */

extern "C" int t3dSwitchD3DVideoMode(void)
{
#pragma bss_seg(".datz$10638120")
    static int bAlreadyInHere;
#pragma bss_seg()
    bool b565;
    int tries;
    HRESULT hr;
    D3DDISPLAYMODE mode;
    D3DPRESENT_PARAMETERS parameters;
    RECT rect;
    char text[256];

    if (bAlreadyInHere == TRUE) {
        stfdebug("t3dSwitchD3DVideoMode: bAlreadyInHere = TRUE.\n");
        return 0;
    }
    bAlreadyInHere = TRUE;
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        b565 = false;
        t3dClearDevTextureCache(&_t3dgGlobals.device);
        if (_t3dgGlobals.device.pD3DDevice8)
            _t3dgGlobals.device.pD3DDevice8->SetTexture(0, NULL);
        if (_t3dgGlobals.device.pBackBuffer) {
            _t3dgGlobals.device.pBackBuffer->Release();
            _t3dgGlobals.device.pBackBuffer = NULL;
        }
        _t3dParticleSystemReleaseBuffers();
        t3dReleaseD3DBuffers();
        _t3dInvalidateFonts();
        _t3dInvalidateCachedFonts();

        if (_t3dgGlobals.device.pD3D8->GetAdapterDisplayMode(0, &mode) < 0) {
            stfdebug("t3dSwitchVideoMode: GetAdapterDisplayMode failed.\n");
            bAlreadyInHere = FALSE;
            return -1;
        }
        if (_t3dgGlobals.device.depth == 16)
            b565 = g_aDeviceInfo[_t3dgGlobals.device.entry.adapter].b565 == true;

        if (_t3dgGlobals.device.bFullScreen != TRUE) {
            SetWindowLong(_t3dgGlobals.device.hWnd, GWL_STYLE, WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX);
            rect.left = 0;
            rect.top = 0;
            rect.right = _t3dgGlobals.device.width;
            rect.bottom = _t3dgGlobals.device.height;
            AdjustWindowRect(&rect, WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);
            SetWindowPos(_t3dgGlobals.device.hWnd, HWND_NOTOPMOST, 0, 0, rect.right - rect.left, rect.bottom - rect.top, SWP_NOMOVE);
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
            parameters.FullScreen_RefreshRateInHz = _t3dgGlobals.device.refresh;
            parameters.FullScreen_PresentationInterval = D3DPRESENT_INTERVAL_DEFAULT;
        }
        parameters.MultiSampleType = D3DMULTISAMPLE_NONE;
        parameters.EnableAutoDepthStencil = TRUE;
        parameters.AutoDepthStencilFormat = _t3dGetDepthBits(_t3dgGlobals.device.depth, &g_aDeviceInfo[_t3dgGlobals.device.entry.adapter],
                                                                   g_iDesiredDepthBits);
        parameters.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;

        tries = 0;
        while ((hr = _t3dgGlobals.device.pD3DDevice8->Reset(&parameters)) < 0) {
            if (tries == 0) {
                if (parameters.Windowed) {
                    if (_t3dgGlobals.device.pD3D8->GetAdapterDisplayMode(0, &mode) < 0) {
                        stfdebug("t3dSwitchVideoMode: GetAdapterDisplayMode failed.\n");
                        bAlreadyInHere = FALSE;
                        return -1;
                    }
                    parameters.BackBufferFormat = mode.Format;
                } else {
                    tries = 1;
                    parameters.Flags = 0;
                }
                tries++;
            } else if (tries == 1) {
                parameters.Flags = 0;
                tries++;
            } else {
                D3DXGetErrorStringA(hr, text, sizeof(text));
                strcat(text, "\n");
                stfdebug("t3dSwitchD3DVideoMode: D3DD8->Reset failed.\n");
                stfdebug(text);
                bAlreadyInHere = FALSE;
                return -1;
            }
        }

        SetCursor(NULL);
        _t3dgGlobals.device.pD3DDevice8->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &_t3dgGlobals.device.pBackBuffer);
        _t3dgGlobals.device.pD3DDevice8->GetDeviceCaps(&_t3dgGlobals.device.caps);
        _t3dgGlobals.device.b565 = b565 == true;
        if (_t3dgGlobals.device.entry.bForceCutTextures == TRUE) {
            _t3dgGlobals.device.caps.MaxTextureWidth = 256;
            _t3dgGlobals.device.caps.MaxTextureHeight = 256;
        }
        _t3dRestoreFonts();
        _t3dRestoreCachedFonts();
        t3dD3DSetDefaultRenderState();
        t3dInitD3DBuffers();
        if (_t3dParticleSystemCreateBuffers() < 0) {
            stfdebug("t3dSwitchD3DVideoMode: _t3dParticleSystemCreateBuffers failed.\n");
            bAlreadyInHere = FALSE;
            return -1;
        }

        memset(&_t3dgGlobals.device.viewport, 0, sizeof(_t3dgGlobals.device.viewport));
        _t3dgGlobals.device.viewport.X = 0;
        _t3dgGlobals.device.viewport.Y = 0;
        _t3dgGlobals.device.viewport.Width = _t3dgGlobals.device.width;
        _t3dgGlobals.device.viewport.Height = _t3dgGlobals.device.height;
        _t3dgGlobals.device.viewport.MinZ = 0.0f;
        _t3dgGlobals.device.viewport.MaxZ = 1.0f;
        if (_t3dgGlobals.device.pD3DDevice8->SetViewport(&_t3dgGlobals.device.viewport) < 0) {
            stfdebug("t3dSwitchD3DVideoMode: t3dD3DCreateViewport failed.\n");
            bAlreadyInHere = FALSE;
            return -1;
        }
        _t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
        _t3dgGlobals.device.pD3DDevice8->Present(NULL, NULL, NULL, NULL);
        _t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET, 0, 1.0f, 0);
        _t3dgGlobals.device.pD3DDevice8->Present(NULL, NULL, NULL, NULL);
        _t3dgGlobals.device.textureMemory = _t3dgGlobals.device.pD3DDevice8->GetAvailableTextureMem();
        bAlreadyInHere = FALSE;
        return 0;
    }
    bAlreadyInHere = FALSE;
    return -1;
}
