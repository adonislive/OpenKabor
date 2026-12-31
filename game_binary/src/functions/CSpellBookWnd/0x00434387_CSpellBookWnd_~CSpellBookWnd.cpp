
// 0x00434387 CSpellBookWnd_~CSpellBookWnd


#include "CSpellBookWnd.h"
#include "CButtonWnd.h"
#include "CTextureAnimation.h"
typedef char CSpellBookWnd_size_check[sizeof(CSpellBookWnd) == 0x23C ? 1 : -1];

// 0x00434387
CSpellBookWnd::~CSpellBookWnd()   // 0x00434387 (0x0056e680)
{
    for (int i = 0; i < 16; i++) {
        CButtonWnd* button = Spell[i];
        if (button) {
            button->ButtonTemplate.NormalDecal = 0;
            delete TextureAnim[i];
        }
    }
}
