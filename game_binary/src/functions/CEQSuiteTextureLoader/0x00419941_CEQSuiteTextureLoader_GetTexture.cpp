#include "CEQSuiteTextureLoader.h"
// 0x00419941 CEQSuiteTextureLoader_GetTexture
// Mac (__ZN21CEQSuiteTextureLoader10GetTextureERK14CUITextureInfo), PPC (GetTexture__21CEQSuiteTextureLoaderFRC14CUITextureInfo)
// and MMOBUGS's list (EQClasses.h:1655, T3D_tagBMINFO* (CUITextureInfo const&); ours returns int); ours: getTextureRenderContext.
// The texture's loaded bitmap: on first use it loads the file from the skin's folder, else from UIFiles\Default\, through
// t3dDefineBMInfo 0x007f9938, and keeps it in the entry. Callers: 0x004358ac, 0x004358da, 0x00435ba8 (CSpellBookWnd/).
// member fn, ECX=this (ESI), RET 4 (1 stack param p), SEH __EH_prolog (CXStr locals)
// returns int render context

extern "C" int g_0x0063d3c0;

extern "C" void __cdecl LogUIError(char* msg);   // 0x00435eae; LogUIError
#include "EQGfx_Dx8.h"   // t3dDefineBMInfo

#include "CXStr.h"
#include "EQMisc.h"   // DoesFileExist 0x004f2aa1

#include "CUITextureInfo.h"   // GetName 0x00419c35

struct RenderCtx {
    char pad[0xc];
    int flags;              // 0xc
};

struct Loaded {
    RenderCtx* ctx;         // 0x0
};

#include "ArrayClass.h"   // the real template

int CEQSuiteTextureLoader::GetTexture(const CUITextureInfo& info)   // 0x00419941 (CUITextureInfo const&: Mac, PPC, MMOBUGS's list; ours was void*)
{
    int result = 0;
    if (World != 0) {
        int count = Textures.count;
        int index = info.TextureSlot;   // the texture info the callers pass
        if (index != -1 && (unsigned)index < (unsigned)count) {
        result = Textures[index].renderCtx;
        if (result == 0) {

        CXStr filePath((const char*)&g_0x0063d3c0);
        filePath += info.GetName();   // 0x00419c35 (definer takes the out-pointer; the CXStr is a temporary)

        if (!DoesFileExist((const char*)(filePath.operator char*()))) {
            CXStr errStr;
            errStr = "Warning: file ";   // 0x005fcc68
            errStr += filePath;
            errStr += " not found in directory ";   // 0x005fcc4c
            errStr += (const char*)&g_0x0063d3c0;
            errStr += ".  Attempting to use file from Default skin.";   // 0x005fcc1c
            LogUIError(errStr.operator char*());   // 0x00435eae
            filePath = "UIFiles\\Default\\";   // 0x00602370
            filePath += info.GetName();   // 0x00419c35 (definer takes the out-pointer; the CXStr is a temporary)
        }

        Loaded* loaded = (Loaded*)t3dDefineBMInfo(World,   // 0x007f9938
                info.GetName().operator char*(),   // 0x00419c35 (definer takes the out-pointer; the CXStr is a temporary)
                filePath.operator char*(), 0);

        if (loaded) {
            RenderCtx* ctx = loaded->ctx;
            result = (int)ctx;
            ctx->flags |= 0x10;
            Textures[index].renderCtx = (int)ctx;
        }
        }
        }
    }

    return result;
}
