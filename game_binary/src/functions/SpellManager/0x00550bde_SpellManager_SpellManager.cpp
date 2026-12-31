#include <ctype.h>  // isdigit (the real C runtime header)
#include "TextFileReader.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
// 0x00550bde SpellManager_SpellManager

typedef unsigned int size_t;

extern "C" void* __cdecl memset(void* dst, int val, size_t n);


unsigned int __cdecl crc32mem(char* buffer, long length);   // definer's C++ declaration; 0x0054ce78
extern "C" void __cdecl Swizzle_EQ_Spell(int* p);   // 0x00550bb5
int  __cdecl ParserGetIntField(char** cursor, char delim);   // 0x005563a1

// 0x00550bde
SpellManager::SpellManager(char* filename)
{
    char buffer[0x1000];

    memset(Spells, 0, 0x3e80);
    memset(Crcs,   0, 0x3e80);

    DefaultSpell = new EQ_Spell(0);
    DefaultCrc   = crc32mem((char*)(DefaultSpell), 0xf0);   // 0x0054ce78
    Swizzle_EQ_Spell(&DefaultCrc);   // 0x00550bb5

    for (int i = 0; i < 4000; i++) {
        Spells[i] = DefaultSpell;
        Crcs[i]   = DefaultCrc;
    }

    TextFileReader* reader = new TextFileReader(filename, '^');   // 0x0055623a TextFileReader.h ctor
    char open = reader->IsOpen(); // 0x0055634b
    if (open) {
        while (reader->ReadLine() > 0) { // 0x005562b7
            reader->GetLine(buffer, 0x1000);   // 0x00556334
            if (isdigit((int)(signed char)buffer[0])) {  // 0x005c85a4
                filename = buffer;
                int idx = ParserGetIntField(&filename, '^');   // 0x005563a1
                EQ_Spell* spell = new EQ_Spell(buffer);   // the EQ_Spell ctor
                Spells[idx] = spell;
                Crcs[idx]   = crc32mem((char*)(spell), 0xce);   // 0x0054ce78
                Swizzle_EQ_Spell(&Crcs[idx]);   // 0x00550bb5
            }
        }
    }

    delete reader;   // 0x005562a9 TextFileReader.h dtor + operator delete
}
