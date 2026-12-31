/* d3dfont.h -- CD3DFont, the sample class of the DirectX 8 SDK, changed for this DLL: the font is always Arial, the texture
   always 256 x 256, and the text is in wide characters. The names of the class, its functions and members are the sample's;
   the functions' names are also in the Mac client's symbols. */
#ifndef D3DFONT_H
#define D3DFONT_H
#include <d3d8.h>

#define D3DFONT_BOLD     0x0001
#define D3DFONT_ITALIC   0x0002
#define D3DFONT_FILTERED 0x0004

class CD3DFont {
    char m_strFontName[160];
    DWORD m_dwFontHeight;
    DWORD m_dwFontFlags;
    LPDIRECT3DDEVICE8 m_pd3dDevice;
    LPDIRECT3DTEXTURE8 m_pTexture;
    LPDIRECT3DVERTEXBUFFER8 m_pVB;
    DWORD m_dwTexWidth;
    DWORD m_dwTexHeight;
    FLOAT m_fTextScale;
    FLOAT m_fTexCoords[4000][4];        /* +0xc0; left, top, right, bottom of each character from 32 on */
    DWORD field_FAC0;                   /* not in the sample, and no function uses it; the Mac client's record has it in the same place, unused too */
    DWORD m_dwSavedStateBlock;
    DWORD m_dwDrawTextStateBlock;

public:
    CD3DFont(const WCHAR* strFontName, DWORD dwHeight, DWORD dwFlags);                  /* 0x10071af0 */
    HRESULT InitDeviceObjects(LPDIRECT3DDEVICE8 pd3dDevice);                            /* 0x10071b50 */
    HRESULT RestoreDeviceObjects();                                                     /* 0x10071ee0 */
    HRESULT InvalidateDeviceObjects();                                                  /* 0x10071f10 */
    HRESULT DeleteDeviceObjects();                                                      /* 0x10071f50 */
    HRESULT DrawText(FLOAT sx, FLOAT sy, DWORD dwColor, WCHAR* strText, DWORD dwFlags); /* 0x10071f80; windows.h makes it DrawTextA */
};
#endif
