#include "CSpellGemWnd.h"
#include "EQPlayer.h"
// Zero-fill data defined in this object, each placed by its section name (the function below does not use it)

extern "C" {
#pragma bss_seg(".datz$0063d5fc")
class CSkillsSelectWnd; extern "C" { CSkillsSelectWnd* g_0x0063d5fc; }   // 0x0063d5fc zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063d684")
class CSocialEditWnd; extern "C" { CSocialEditWnd* g_0x0063d684; }   // 0x0063d684 zero-fill: placed by its section name
#pragma bss_seg()
    // each "extern" line in this block that names a data file is defined there
#pragma bss_seg(".datz$007cdd5c")
extern "C" { int g_0x007cdd5c; }   // 0x007cdd5c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd95c")
extern "C" { int g_0x007cd95c; }   // 0x007cd95c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd50")
extern "C" { int g_0x007cdd50; }   // 0x007cdd50 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd950")
extern "C" { int g_0x007cd950; }   // 0x007cd950 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd54")
extern "C" { int g_0x007cdd54; }   // 0x007cdd54 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd954")
extern "C" { int g_0x007cd954; }   // 0x007cd954 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd58")
extern "C" { int g_0x007cdd58; }   // 0x007cdd58 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd958")
extern "C" { int g_0x007cd958; }   // 0x007cd958 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd60")
extern "C" { int g_0x007cdd60; }   // 0x007cdd60 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd960")
extern "C" { int g_0x007cd960; }   // 0x007cd960 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd64")
extern "C" { int g_0x007cdd64; }   // 0x007cdd64 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd964")
extern "C" { int g_0x007cd964; }   // 0x007cd964 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd68")
extern "C" { int g_0x007cdd68; }   // 0x007cdd68 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd968")
extern "C" { int g_0x007cd968; }   // 0x007cd968 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd6c")
extern "C" { int g_0x007cdd6c; }   // 0x007cdd6c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd96c")
extern "C" { int g_0x007cd96c; }   // 0x007cd96c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd70")
extern "C" { int g_0x007cdd70; }   // 0x007cdd70 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd970")
extern "C" { int g_0x007cd970; }   // 0x007cd970 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdd74")
extern "C" { int g_0x007cdd74; }   // 0x007cdd74 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd974")
extern "C" { int g_0x007cd974; }   // 0x007cd974 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cdc6c")
extern "C" { int g_0x007cdc6c; }   // 0x007cdc6c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cd86c")
extern "C" { int g_0x007cd86c; }   // 0x007cd86c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0278")
extern "C" { int g_0x007d0278; }   // 0x007d0278 zero-fill: placed by its section name
#pragma bss_seg()
    /* g_0x00605438 removed: the address's definition is elsewhere */     // CurrentSocial
}

// 0x005a5f60 CSpellGemWnd::SetSpellIconIndex (Mac, MMOBUGS; our earlier name: SetSpellIcon): spellicon (-1 below 0) and textureIcon's cell (CTextureAnimation::SetCurCell 0x00596430)
#include "CTextureAnimation.h"
#pragma optimize("t", on)
// 0x005a5f60
void CSpellGemWnd::SetSpellIconIndex(int idx)   // 0x005a5f60
{
    spellicon = idx;
    if (idx < 0)
        spellicon = -1;
    if (textureIcon)
        textureIcon->SetCurCell(spellicon); // 0x00596430
}
#pragma optimize("", on)
