#include <string.h>  // strcpy, strlen, strncpy, strcmp (the real C runtime header)
#include "CEQSuiteTextureLoader.h"
// 0x004196a0 CEQSuiteTextureLoader_CreateTexture  member fn, ECX=this (ESI), RET 4, SEH local CXStr temp
// Mac (__ZN21CEQSuiteTextureLoader13CreateTextureERK14CUITextureInfo), PPC (CreateTexture__21CEQSuiteTextureLoaderFRC14CUITextureInfo)
// and MMOBUGS's list (EQClasses.h:1656, unsigned int (CUITextureInfo const&)); ours: loadTextureByName. It looks for the
// texture's name among the entries in use, else reuses a free entry, else appends one (addTextureEntry 0x00419b51); it
// stores the slot in the texture info's TextureSlot and returns it. Callers: 0x004358ac, 0x004358da, 0x00435ba8 (CSpellBookWnd/).
// Re-derived from assembly; accessor idiom mirrors twin 0x004195c0 SendCommandB6_trail


#include "CXStr.h"

struct TextureManager_0x419b51 {   // definer's declaration (?addTextureEntry@TextureManager_0x419b51@@QAEXPAX@Z, 0x00419b51)
    void addTextureEntry(void* textureEntryData);
};
#include "CUITextureInfo.h"   // GetName 0x00419c35 and TextureSlot (were the stand-in stub_0x00419c35 and the view SrcStr)

#include "ArrayClass.h"   // the real template (its fields m_array / m_count / field08 are ArrayClass.h's data / count / alloc, the same offsets)

unsigned int CEQSuiteTextureLoader::CreateTexture(const CUITextureInfo& info)   // 0x004196a0 (CUITextureInfo const&: Mac, PPC, MMOBUGS's list; ours was void*)
{
    char* name = info.GetName().operator char*();   // 0x00419c35 (definer takes the out-pointer; the by-value temporary kept)

    unsigned int savedCount = (unsigned int)Textures.count;
    int i;
    int j;

    for (i = 0; (unsigned int)i < savedCount; i++) {
        if (Textures[i].active == 1) {
            if (strcmp(Textures[i].name, name) == 0) {  // 0x005c6940
                info.TextureSlot = i;
                return (unsigned int)i;
            }
        }
    }

    for (j = 0; (unsigned int)j < savedCount; j++) {
        if (Textures[j].active == 0) {
            Textures[j].active = 1;
            if (strlen(name) < 0x80) {  // 0x005c69d0
                strcpy(Textures[j].name, name);  // 0x005c63c0
            } else {
                strncpy(Textures[j].name, name, 0x7f);  // 0x005c6f90
                Textures[j].term = 0;
            }
            info.TextureSlot = j;
            return (unsigned int)j;
        }
    }

    TextureEntry localEntry;
    localEntry.active = 1;
    if (strlen(name) < 0x80) {  // 0x005c69d0
        strcpy(localEntry.name, name);  // 0x005c63c0
    } else {
        strncpy(localEntry.name, name, 0x7f);  // 0x005c6f90
        localEntry.term = 0;
    }
    localEntry.renderCtx = 0;
    ((TextureManager_0x419b51*)&Textures)->addTextureEntry(&localEntry);   // 0x00419b51 (result unused; definer returns void)
    info.TextureSlot = savedCount;
    return savedCount;
}
