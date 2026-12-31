extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" void* __cdecl memset(void*, int, unsigned int);



class bad_word_class {
public:
    char entries[0x320];     // +0x00, 25 entries of 0x20 each
    char filter[0x64];       // +0x320
    int count;               // +0x384
    int pad388;              // +0x388

    bad_word_class(char* mode);   // 0x005054e4
};

// 0x005054e4 bad_word_class::bad_word_class
// Mac __ZN14bad_word_classC2EPc, PPC __ct__14bad_word_classFPc, MMOBUGS bad_word_class::bad_word_class(char*); ours was
// bad_word_class::InitBadWords, which returned this.
bad_word_class::bad_word_class(char* mode)   // 0x005054e4
{
    pad388 = 0;
    memset(filter, 0, 0x64);

    if (*mode == 'n') {
        strcpy(entries + 0x000, "uck");   // 0x0060fc34
        strcpy(entries + 0x020, "shit");   // 0x0060fc2c
        strcpy(entries + 0x040, "ussy");   // 0x0060fc24
        strcpy(entries + 0x060, "fag");   // 0x0060fc20
        strcpy(entries + 0x080, "phuk");   // 0x0060fc18
        strcpy(entries + 0x0a0, "unt");   // 0x0060fc14
        strcpy(entries + 0x0c0, "jew");   // 0x0060fc10
        strcpy(entries + 0x0e0, "nigger");   // 0x0060fc08
        strcpy(entries + 0x100, "niger");   // 0x0060fc00
        strcpy(entries + 0x120, "fuc");   // 0x0060fbfc
        strcpy(entries + 0x140, "hole");   // 0x0060c568
        strcpy(entries + 0x160, "tits");   // 0x0060fbf4
        strcpy(entries + 0x180, "piss");   // 0x0060fbec
        strcpy(entries + 0x1a0, "ock");   // 0x0060fbe8
        strcpy(entries + 0x1c0, "fuk");   // 0x0060fbe4
        strcpy(entries + 0x1e0, "enis");   // 0x0060fbdc
        strcpy(entries + 0x200, "phag");   // 0x0060fbd4
        strcpy(entries + 0x220, "uhc");   // 0x0060fbd0
        strcpy(entries + 0x240, "phuc");   // 0x0060fbc8
        strcpy(entries + 0x260, "uhk");   // 0x0060fbc4
        strcpy(entries + 0x280, "nigga");   // 0x0060fbbc
        strcpy(entries + 0x2a0, "damien");   // 0x0060fbb4
        strcpy(entries + 0x2c0, "dpp");   // 0x0060fbb0
        strcpy(entries + 0x2e0, "labia");   // 0x0060fba8
        strcpy(entries + 0x300, "satan");   // 0x0060fba0
        count = 25;
    } else if (*mode == 'w') {
        strcpy(entries + 0x000, "fuck");   // 0x0060fb98
        strcpy(entries + 0x020, "shit");   // 0x0060fc2c
        strcpy(entries + 0x040, "piss");   // 0x0060fbec
        strcpy(entries + 0x060, "cock");   // 0x0060fb90
        strcpy(entries + 0x080, "penis");   // 0x0060fb88
        strcpy(entries + 0x0a0, "pussy");   // 0x0060fb80
        strcpy(entries + 0x0c0, "fag");   // 0x0060fc20
        strcpy(entries + 0x0e0, "cunt");   // 0x0060fb78
        strcpy(entries + 0x100, "kunt");   // 0x0060fb70
        strcpy(entries + 0x120, "nigger");   // 0x0060fc08
        strcpy(entries + 0x140, "niger");   // 0x0060fc00
        strcpy(entries + 0x160, "asshole");   // 0x0060fb68
        strcpy(entries + 0x180, "tits");   // 0x0060fbf4
        strcpy(entries + 0x1a0, "nigga");   // 0x0060fbbc
        strcpy(entries + 0x1c0, "jesus!");   // 0x0060fb60
        strcpy(entries + 0x1e0, "christ!");   // 0x0060fb58
        strcpy(entries + 0x200, "damn");   // 0x0060fb50
        strcpy(entries + 0x220, "dong");   // 0x0060fb48
        strcpy(entries + 0x240, "bitch");   // 0x0060fb40
        strcpy(entries + 0x260, "dickhead");   // 0x0060fb34
        count = 20;
    } else {
        count = 0;
    }

}
// was here: copies of 0x00505837 / 0x0050584c (the two bad_word_class static initializers) and 0x00505b7f BadWord -- each has its own
// file (EQNameGen/); the copies' names had no referencer or are defined by the own file too (a duplicate goes); they spelled the data
// C names _g_0x0060fc38 / _string_Word (0x0060fc40) / _g_0x0078bd20 / _g_0x0078c0c8 / _g_0x0078c44c, which no file defines (not-in-audit unit).
