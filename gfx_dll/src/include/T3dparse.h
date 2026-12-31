/* T3dparse.h -- reading a world file that is not a binary one: the file (Parsfile), the two scanners that cut it into tokens
   (Scanasc for text, Scanbin for tokens written as bytes), the lexer that goes from one included file to the next (T3dlex) and the
   parser (T3dparse). The module names are hints from the Mac client's file list (SRC/newparse), whose functions stand in the same
   order; the names of the contexts and of the list are those in its symbols. */
#ifndef T3DPARSE_H
#define T3DPARSE_H

#include <stddef.h>
#include "WorldFile.h"                  /* the world, and the handles of a pack file and of a file in it */

typedef struct ParseFile {              /* an open file, 0x18 bytes; our name, after the functions' */
    int kind;                           /* 0x00 what it is: 0 a file in a pack, 1 a Windows handle, 2 a FILE* */
    FastFilePack* packFile;             /* 0x04 the pack */
    void* handle;                       /* 0x08 the open file */
    char* name;                         /* 0x0C */
    int size;                           /* 0x10 kind 0 only */
    int position;                       /* 0x14 how much of it is read (kind 0), where the FILE* stood (kind 2) */
} ParseFile;

typedef struct _T3D_PARSECONTEXT T3D_PARSECONTEXT;

typedef struct _T3D_SCANCONTEXT T3D_SCANCONTEXT;
struct _T3D_SCANCONTEXT {               /* a scanner at work on one file, 0x1C bytes for a binary one */
    int (__cdecl *getToken)(T3D_SCANCONTEXT* scan);     /* 0x00 the next token; 0 at the end, 1 or less than 0 after an error */
    void (__cdecl *destroy)(T3D_SCANCONTEXT* scan);     /* 0x04 frees it */
    T3D_SCANCONTEXT* includedFrom;      /* 0x08 the one of the file that includes this one */
    ParseFile* file;                    /* 0x0C */
    int line;                           /* 0x10 0 in a binary file */
    int column;                         /* 0x14 */
    T3D_PARSECONTEXT* parser;           /* 0x18 */
};

typedef struct _T3D_MKSLEXCONTEXT {     /* the scanner of a text file, 0x3444 bytes; it starts as any other */
    int (__cdecl *getToken)(T3D_SCANCONTEXT* scan); /* 0x00 */
    void (__cdecl *destroy)(T3D_SCANCONTEXT* scan);     /* 0x04 */
    T3D_SCANCONTEXT* includedFrom;      /* 0x08 */
    ParseFile* file;                    /* 0x0C */
    int line;                           /* 0x10 */
    int column;                         /* 0x14 */
    T3D_PARSECONTEXT* parser;           /* 0x18 */
    int bUserDataNamed;                 /* 0x1C 1 between the name of a USERDATA and its hex digits */
    char buffer[0x2000];                /* 0x20 the read buffer */
    char* bufferNext;                   /* 0x2020 the next character in it */
    char* bufferEnd;                    /* 0x2024 the end of what it holds */
    char text[0x401];                   /* 0x2028 the token's */
    int states[0x401];                  /* 0x242C the one after each of its characters */
    int pushbackEnd;                    /* 0x3430 how many characters of text are read already */
    int startState;                     /* 0x3434 0, but 4 after USERDATA and 8 after RENDERMETHOD */
    int previousChar;                   /* 0x3438 the last one of the token before */
    int textLength;                     /* 0x343C */
    char savedChar;                     /* 0x3440 the character that stood where the text's end is now */
} T3D_MKSLEXCONTEXT;

typedef struct _T3D_LEXCONTEXT T3D_LEXCONTEXT;
struct _T3D_LEXCONTEXT {                /* the lexer, 0x14 bytes; our name, after the other contexts' */
    int (__cdecl *getToken)(T3D_LEXCONTEXT* lex);                               /* 0x00 _t3dLexGetToken */
    int (__cdecl *openIncludeFile)(T3D_LEXCONTEXT* lex, const char* name);      /* 0x04 _t3dLexOpenIncludeFile */
    T3D_PARSECONTEXT* parser;           /* 0x08 */
    T3D_SCANCONTEXT* scanner;           /* 0x0C the one of the file it is in */
    char* includePath;                  /* 0x10 where include files are searched */
};

struct _T3D_PARSECONTEXT {              /* the parser, 0x40 bytes */
    T3D_WORLD* world;                   /* 0x00 */
    FastFilePack* packFile;             /* 0x04 the pack the file is in */
    int numErrors;                      /* 0x08 */
    char tokenValue[0x1C - 0x0C];       /* 0x0C yacc's yylval, a YYSTYPE of _t3dParseTokenStream */
    T3D_LEXCONTEXT* lexer;              /* 0x1C */
    int numCallbackWarnings;            /* 0x20 after the first it warns no more of a callback it can't find */
    struct T3D_REGION* refRegion;       /* 0x24 _t3dParseRefRegion's: the region being read, or 0; nothing reads this */
    int refRegionNumber;                /* 0x28 and its number; nothing reads this either */
    void* palette;                      /* 0x2C t3dParseReadWorld's */
    unsigned int loadFlags;             /* 0x30 and its flags; nothing reads this */
    WorldLoadCallback callback;         /* 0x34 and its callback */
    void* callbackData;                 /* 0x38 what it hands that */
    int numDone;                        /* 0x3C how many objects it has told the callback of */
};

typedef struct List {                   /* a list that grows by 10, 0x10 bytes; the name is the Mac and PPC clients' */
    int room;                           /* 0x00 how many items it has room for */
    int itemSize;                       /* 0x04 */
    int length;                         /* 0x08 how many items there are */
    char* items;                        /* 0x0C */
} List;

void* __cdecl t3dAllocateMemory(unsigned int size);                                                 /* 0x10081140 */
void* __cdecl t3dReallocateMemory(void* old, unsigned int size);                                    /* 0x10081280 */
void __cdecl t3dFreeMemory(void* memory);                                                           /* 0x100813a0 */
FastFile* __cdecl t3dFastFileOpen(FastFilePack* pack, const char* name);                            /* 0x1002a150 */
int __cdecl t3dFastFileClose(FastFile* file);                                                       /* 0x1002a2e0 */
int __cdecl t3dFastFileRead(FastFile* file, void* to, int size);                                    /* 0x1002a320 */
int __cdecl t3dFastFileSeek(FastFile* file, int offset, int from);                                  /* 0x1002a350 */
int __cdecl t3dFastFileTell(FastFile* file);                                                        /* 0x1002a3f0 */
int __cdecl _t3dLoadBinaryWorld(const char* name, T3D_WORLD* world, FastFilePack* pack, unsigned int flags,
                             WorldLoadCallback callback, void* data);                               /* 0x1002ac00 */

void __cdecl _t3dParseError(T3D_PARSECONTEXT* parser, const char* format, ...);                     /* 0x10037130 */

/* Newparse */
int __cdecl t3dParseReadWorld(const char* name, T3D_WORLD* world, FastFilePack* pack, void* palette, unsigned int flags,
                              WorldLoadCallback callback, void* data);                              /* 0x1002ff60 */
int __cdecl _t3dParseOnError(T3D_PARSECONTEXT* parser, const char* text);                           /* 0x10030150 */

/* Parsfile */
ParseFile* __cdecl _t3dParseFileOpen(const char* name, FastFilePack* pack);                         /* 0x100301d0 */
ParseFile* __cdecl createParseFileFromStream(void* stream, const char* name, int unused, FastFilePack* pack);   /* 0x100302c0 */
void __cdecl _t3dParseFileDestroy(ParseFile* file);                                                 /* 0x10030360 */
void __cdecl _t3dParseFileClose(ParseFile* file);                                                   /* 0x10030380 */
int __cdecl _t3dParseFileRead(ParseFile* file, void* to, int size);                                 /* 0x100303c0 */
int __cdecl _t3dParseFileSeek(ParseFile* file, int offset, int from);                               /* 0x10030450 */
int __cdecl _t3dParseFileTell(ParseFile* file);                                                     /* 0x100304b0 */
char* __cdecl _t3dParseFileName(ParseFile* file);                                                   /* 0x100304f0 */

/* Scanasc */
int __cdecl _t3dScanAsciiGetToken(T3D_SCANCONTEXT* scan);                                           /* 0x10030500 */
T3D_SCANCONTEXT* __cdecl _t3dScanAsciiCreateContext(T3D_PARSECONTEXT* parser, ParseFile* file);     /* 0x10035fe0 */
int __cdecl _t3dScanAsciiFormatOK(ParseFile* file);                                                 /* 0x10036060 */

/* Scanbin */
T3D_SCANCONTEXT* __cdecl _t3dScanBinaryCreateContext(T3D_PARSECONTEXT* parser, ParseFile* file);    /* 0x100363a0 */
void __cdecl _t3dScanAsciiDestroyContext(T3D_SCANCONTEXT* scan);                                    /* 0x100363f0: one body for */
void __cdecl _t3dScanBinaryDestroyContext(T3D_SCANCONTEXT* scan);                                   /* these three */
void __cdecl _t3dParseDestroyContext(T3D_PARSECONTEXT* parser);
int __cdecl _t3dScanBinaryFormatOK(ParseFile* file);                                                /* 0x10036400 */
int __cdecl _t3dScanBinaryGetToken(T3D_SCANCONTEXT* scan);                                          /* 0x10036470 */

/* reading from the scanner's file; returns 1 after an error. The DLL has it as a function of its own (readBinaryDataWithErrorHandling
   0x10036d30), and the functions that read a token have its code in them; the name of the copy is ours. */
static __inline int readBytes(T3D_SCANCONTEXT* scan, void* to, int size)
{
    int count = _t3dParseFileRead(scan->file, to, size);

    if (count == size)
        return 0;
    _t3dParseError(scan->parser, count == 0 ? "binary scanner: incomplete token in WLD file" : "binary scanner: read error");
    return 1;
}

/* T3dlex */
T3D_LEXCONTEXT* __cdecl _t3dLexCreateContext(T3D_PARSECONTEXT* parser, ParseFile* file, const char* path);   /* 0x10036d80 */
void __cdecl _t3dLexDestroyContext(T3D_LEXCONTEXT* lex);                                            /* 0x10036ef0 */
int __cdecl _t3dLexGetToken(T3D_LEXCONTEXT* lex);                                                   /* 0x10036f60 */
int __cdecl _t3dLexOpenIncludeFile(T3D_LEXCONTEXT* lex, const char* name);                          /* 0x10036fc0 */
ParseFile* __cdecl _t3dLexGetCurrentFile(T3D_LEXCONTEXT* lex);                                      /* 0x100370c0 */
int __cdecl _t3dLexGetCurrentLine(T3D_LEXCONTEXT* lex);                                             /* 0x100370d0 */

/* the scanner for a file. _t3dLexCreateContext and _t3dLexOpenIncludeFile both have this code; the Mac client has it as a function of
   its own, with this name. */
static __inline T3D_SCANCONTEXT* t3dLexCreateScannerContext(T3D_LEXCONTEXT* lex, ParseFile* file)
{
    T3D_SCANCONTEXT* scan;

    if (_t3dScanBinaryFormatOK(file)) {
        scan = _t3dScanBinaryCreateContext(lex->parser, file);
    } else if (_t3dScanAsciiFormatOK(file)) {
        scan = _t3dScanAsciiCreateContext(lex->parser, file);
    } else {
        _t3dParseError(lex->parser, "unrecognized file format");
        return NULL;
    }
    if (!scan)
        _t3dParseError(lex->parser, "out of memory");
    return scan;
}

/* the end of an included file: back to the one that includes it. _t3dLexDestroyContext and _t3dLexGetToken both have this code; that
   it was one inline function is our reading. */
static __inline void closeIncludeFile(T3D_LEXCONTEXT* lex)
{
    T3D_SCANCONTEXT* scan = lex->scanner;

    if (scan->includedFrom) {
        lex->scanner = scan->includedFrom;
        _t3dParseFileClose(scan->file);
        _t3dParseFileDestroy(scan->file);
        scan->destroy(scan);
    }
}

/* T3dparse */
T3D_PARSECONTEXT* __cdecl _t3dParseCreateContext(T3D_WORLD* world, FastFilePack* pack);             /* 0x100370e0 */
int __cdecl _t3dParseTokenStream(T3D_PARSECONTEXT* parser, T3D_LEXCONTEXT* lex);                    /* 0x100371e0 */

/* The lists of the parser. Each of these stands in the DLL as a function of its own too, and AddToRenderList and its two
   neighbours have the code of growList and addListItem in them, as inline copies; the names of the copies are ours. */
int __cdecl reallocList(List* list, int room);                                                      /* 0x1003e0f0 */
void* __cdecl getListData(List* list, int index);                                                   /* 0x1003e1a0 */
void* __cdecl nextListData(List* list);                                                             /* 0x1003e1c0 */

static __inline int growList(List* list, int room)         /* returns 1 without memory */
{
    if (room > list->room) {
        if (list->items)
            list->items = (char*)t3dReallocateMemory(list->items, list->itemSize * room);
        else
            list->items = (char*)t3dAllocateMemory(list->itemSize * room);
        list->room = room;
    }
    return list->items == NULL;
}

static __inline void* getListItem(List* list, int index)
{
    if (index >= 0 && index < list->room)
        return list->items + list->itemSize * index;
    return NULL;
}

static __inline void* addListItem(List* list)
{
    void* item;

    if (list->length >= list->room && growList(list, list->length + 10))
        return NULL;
    item = getListItem(list, list->length);
    list->length++;
    return item;
}

#endif
