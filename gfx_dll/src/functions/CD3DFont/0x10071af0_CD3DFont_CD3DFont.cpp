/* 0x10071af0 CD3DFont::CD3DFont (Microsoft's sample class, changed here: see d3dfont.h): notes down the font's height in pixels and its flags;
   InitDeviceObjects makes the font. The name is noted too, but nothing uses it: the font is always Arial. t3dCreateFont 0x1006af50 even hands
   over a text of single bytes as wide characters, so what is noted is not the name. */
// COMPILE_FLAGS: /O2
#include "d3dfont.h"

CD3DFont::CD3DFont(const WCHAR* strFontName, DWORD dwHeight, DWORD dwFlags)
{
    WideCharToMultiByte(CP_ACP, 0, strFontName, wcslen(strFontName), m_strFontName, sizeof(m_strFontName), NULL, NULL);
    m_dwFontHeight = dwHeight;
    m_dwFontFlags = dwFlags;
    m_pd3dDevice = NULL;
    m_pTexture = NULL;
    m_pVB = NULL;
    m_dwSavedStateBlock = 0L;
    m_dwDrawTextStateBlock = 0L;
}
