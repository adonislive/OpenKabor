/* 0x10071f10 CD3DFont::InvalidateDeviceObjects: releases the vertex buffer, as it has to be before the device is reset. Always S_OK. */
// COMPILE_FLAGS: /O2
#include "d3dfont.h"

HRESULT CD3DFont::InvalidateDeviceObjects()
{
    if (m_pVB) {
        m_pVB->Release();
        m_pVB = NULL;
    }
    m_dwSavedStateBlock = 0L;
    m_dwDrawTextStateBlock = 0L;
    return S_OK;
}
