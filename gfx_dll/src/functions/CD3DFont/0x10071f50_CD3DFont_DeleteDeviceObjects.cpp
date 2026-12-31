/* 0x10071f50 CD3DFont::DeleteDeviceObjects: releases the texture and forgets the device. Always S_OK. */
// COMPILE_FLAGS: /O2
#include "d3dfont.h"

HRESULT CD3DFont::DeleteDeviceObjects()
{
    if (m_pTexture) {
        m_pTexture->Release();
        m_pTexture = NULL;
    }
    m_pd3dDevice = NULL;
    return S_OK;
}
