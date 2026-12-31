/* 0x10073640 CFontManager::Init: gets the screen's drawing context, makes one like it, the buffers and the table of fonts (each font
   only when it is first asked for). Gives 0, or -1 when one of them cannot be had; the destructor 0x10073480,
   which t3dInitFontManager 0x100707b0 then calls, crashes. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

#define SAFE_RELEASE(p) { if (p) { (p)->Release(); (p) = NULL; } }

/* the body of ReleaseVertexBuffer 0x100737f0, which the DLL has inline here too */
inline int CFontManager::ReleaseVertexBuffer()
{
    SAFE_RELEASE(indexBuffer);
    SAFE_RELEASE(vertexBuffer);
    return 0;
}

inline int CFontManager::CreateVertexBuffer()
{
    IDirect3DDevice8* device = d3dDevice;

    if (device != NULL) {
        HRESULT hr = device->CreateVertexBuffer(0x20000, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
            D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1, D3DPOOL_DEFAULT, &vertexBuffer);

        if (FAILED(hr)) {
            ReleaseVertexBuffer();
            return hr;
        }
        hr = device->CreateIndexBuffer(0x3000, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_DEFAULT, &indexBuffer);
        if (FAILED(hr)) {
            ReleaseVertexBuffer();
            return hr;
        }
    }
    return 0;
}

int CFontManager::Init()
{
    int result = -1;

    screenDC = GetDC(NULL);
    if (screenDC != NULL) {
        memoryDC = CreateCompatibleDC(screenDC);
        if (memoryDC != NULL) {
            if (SUCCEEDED(CreateVertexBuffer())) {
                InitializeFontArrays();
                result = 0;
            }
        }
    }
    return result;
}
