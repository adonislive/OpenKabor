#include "EQ_Spell.h"
#include <io.h>  // _filelength (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fread (the real C runtime header)
#include <stdlib.h>  // malloc (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern SpellParticleRecord* g_0x006ec6dc; // the spell particle table this function loads
// 0x004d77a6 loadSpellEffectsFromFile
// Our name stays under the hint rule: Mac (__Z11GetEffFilesv) and PPC (GetEffFiles__Fv) call it GetEffFiles, a
// short form that says less. It reads spells.eff (writing it when missing, WriteSpellEffects 0x004d796b) and SpellsNew.eff.
// Caller: LoadAllEffects 0x004d725d.

extern "C" SpellEffectRecord g_0x0063dec8[];
extern "C" unsigned int g_0x006ec6e0;

struct EQFILE_lsef {
    char pad[0x10];
    int file_handle;
};


int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
int __cdecl WriteSpellEffects();   // definer's C++ declaration; 0x004d796b

int __cdecl loadSpellEffectsFromFile()   // 0x004d77a6
{
    EQFILE_lsef* fp = ((EQFILE_lsef*)fopen("spells.eff", "rb"));  // 0x005c7486; 0x00608e94; 0x005fd168
    int zero = 0;
    if (fp != 0) {
        if (((int)fread(g_0x0063dec8, sizeof(SpellEffectRecord), (size_t)(0x100), (FILE *)(fp))) != 0x100) {  // 0x005c733e
            fdebug("Error reading spell effect table\n");   // 0x00564b10; 0x00608e70
        }
        fclose((FILE *)(fp));  // 0x005c72c1
    } else {
        WriteSpellEffects();   // 0x004d796b
    }

    EQFILE_lsef* fp2 = ((EQFILE_lsef*)fopen("SpellsNew.eff", "rb"));  // 0x005c7486; 0x00608e60; 0x005fd168
    if (fp2 != 0) {
        unsigned int filesize = ((unsigned int)_filelength(fp2->file_handle));  // 0x005c96b4
        g_0x006ec6e0 = filesize / 0x10c;
        g_0x006ec6dc = (SpellParticleRecord*)malloc(filesize);  // 0x005c8414
        if (g_0x006ec6dc == 0) {
            fdebug("Error allocating new spell effect table.\n");   // 0x00564b10; 0x00608e34
            return -1;
        }
        if (((int)fread(g_0x006ec6dc, (size_t)(filesize), (size_t)(1), (FILE *)(fp2))) != 1) {  // 0x005c733e
            fdebug("Error reading new spell effect table\n");   // 0x00564b10; 0x00608e0c
        }
        fclose((FILE *)(fp2));  // 0x005c72c1
    } else {
        g_0x006ec6e0 = 2;
        g_0x006ec6dc = (SpellParticleRecord*)malloc(0x218);  // 0x005c8414
        strcpy(g_0x006ec6dc[0].name, "None");  // 0x005c63c0; 0x00608e04
        int b = 0;
        do {
            g_0x006ec6dc[0].blocks[b].soundId = zero;
            int n = 4;
            int s = 0;
            do {
                g_0x006ec6dc[0].blocks[b].slots[s].particleId = zero;
                g_0x006ec6dc[0].blocks[b].slots[s].minCasterLevel = zero;
                g_0x006ec6dc[0].blocks[b].slots[s].attachTarget = 1;
                g_0x006ec6dc[0].blocks[b].slots[s].attachPoint = zero;
                s++;
                n--;
            } while (n != 0);
            b++;
        } while (b < 3);

        strcpy(g_0x006ec6dc[1].name, "Blank Spell Effect");  // 0x005c63c0; 0x00608df0

        int b2 = 0;
        do {
            g_0x006ec6dc[1].blocks[b2].soundId = zero;
            int m = 4;
            int s2 = 0;
            do {
                g_0x006ec6dc[1].blocks[b2].slots[s2].particleId = zero;
                g_0x006ec6dc[1].blocks[b2].slots[s2].minCasterLevel = zero;
                g_0x006ec6dc[1].blocks[b2].slots[s2].attachTarget = 1;
                g_0x006ec6dc[1].blocks[b2].slots[s2].attachPoint = zero;
                s2++;
                m--;
            } while (m != 0);
            b2++;
        } while (b2 < 3);
    }

    return 0;
}
