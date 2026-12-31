/* 0x10073ad0 CFontManager::DeleteCachedFont: destroys a font with its textures and takes it off the list; its entry can make it anew.
   The name is the PPC client's, whose function takes the entry's number instead of the node. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

inline void CFontManager::DeleteCachedFont(CCachedFontNode* node) const
{
    if (node != NULL) {
        CCachedFont* font = node->font;

        if (font != NULL) {
            logFonts[font->logFontNumber].fontNode = NULL;
            fonts.Delete(node);
            delete font;
        }
    }
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) void (CFontManager::*g_writeOut_CFontManager_DeleteCachedFont)(CCachedFontNode*) const = &CFontManager::DeleteCachedFont;
