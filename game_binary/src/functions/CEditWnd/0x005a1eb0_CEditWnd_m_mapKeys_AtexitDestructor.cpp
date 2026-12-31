extern "C" unsigned char g_0x00809ff0[];   // container of the data around 0x00809ff0

// 0x005a1eb0 CEditWnd_m_mapKeys_AtexitDestructor: destroys CEditWnd::m_mapKeys (0x00809ff1) once, by mask 1 of its guard byte 0x00809ff0; its destructor is the empty function 0x005aac00
#pragma optimize("t", on)

struct CXMLDataManager {   // definer's declaration (?IndexAll@CXMLDataManager@@UAEXXZ, 0x005aac00)
    virtual void IndexAll();
};

void CEditWnd_m_mapKeys_AtexitDestructor()   // 0x005a1eb0
{
    // Left on purpose: 0x00809ff1 is a one-byte static object (an empty class) with no symbol of its own, byte 1 of the zero-fill g_0x00809ff0 (CComboWnd_data.cpp); byte 0 is its one-time guard. Its initializer 0x005c35f0 loads keyboard.txt and CEditWnd::HandleKeyboardMsg 0x005a3010 calls the key-to-character lookup 0x005c36d0 on it. MMOBUGS and Mac name it CEditWnd::m_mapKeys, a static CDIMap (EQClasses.h:1643; __ZN8CEditWnd9m_mapKeysE).
    if (((*(char*)((unsigned char*)&g_0x00809ff0 + 0x0)) & 1) == 0) {
        (*(char*)((unsigned char*)&g_0x00809ff0 + 0x0)) |= 1;
        ((CXMLDataManager *)0x00809ff1)->CXMLDataManager::IndexAll();   // 0x005aac00
    }
}
