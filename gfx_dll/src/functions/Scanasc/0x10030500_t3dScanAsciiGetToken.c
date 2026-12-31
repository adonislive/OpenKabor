/* COMPILE_FLAGS: /O2 */
/* 0x10030500 _t3dScanAsciiGetToken: the next token of a text file; 0 at the end, 1 for a character that belongs to no token or a wrong
   USERDATA string, -2 when a token is too long. The machine is the one MKS lex writes (yylex), with its state in the scanner; the names
   of its tables are the Mac client's. The case numbers are lex's rules, and the word at each one is read from its tables, as is where
   they count: 334 to 473 only after RENDERMETHOD, 483 to 485 only after USERDATA, all others elsewhere. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "T3dparse.h"

#define YYLMAX 0x400                /* the longest token */
#define YYNEWLINE 10
#define YY_LA_SIZE 415              /* the bytes of one set in yy_look: a bit for each of the 3317 states */
#define YY_ENDST 0xCF4              /* the last state: no character leads on from it */
#define YY_NXTMAX 0x1381            /* the last place in yy_next that is looked at */

extern FILE* yyin;                  /* 0x102099f0; Scanasc_data.c has these */
extern FILE* yyout;                 /* 0x102099f4 */
extern int yylineno;                /* 0x100f1b30 */
extern unsigned int yy_la_act[];    /* 0x100db630 */
extern int yy_final[];              /* 0x100de36c */
extern int yy_begin[];              /* 0x100e1740 */
extern int yy_next[];               /* 0x100e176c */
extern int yy_check[];              /* 0x100e6578 */
extern int yy_default[];            /* 0x100eb384 */
extern int yy_base[];               /* 0x100ee758 */
extern unsigned char yy_look[];     /* 0x102099e0 */

int __cdecl yywrap(void);           /* 0x10036060; _t3dScanAsciiFormatOK has the same code */
unsigned char* __cdecl _t3dLexAsciiGetUserData(T3D_PARSECONTEXT* parser, const char* text);   /* 0x100361c0 */
char* __cdecl _t3dLexAsciiGetNameValStr(T3D_MKSLEXCONTEXT* scan);                           /* 0x10036140 */

/* before a rule: ends the token's text with a 0; after it: puts back the character that stood there */
#define YY_USER (lex->savedChar = yytext[lex->textLength], yytext[lex->textLength] = 0)
#define YY_SCANNER (yytext[lex->textLength] = lex->savedChar)

int __cdecl _t3dScanAsciiInput(T3D_MKSLEXCONTEXT* scan);   /* 0x10036070, called; the machine has the same code built in, readNextChar */

static __inline int readNextChar(T3D_MKSLEXCONTEXT* scan)   /* 0x10036070 */
{
    int count;

    if (scan->bufferNext < scan->bufferEnd)
        return *scan->bufferNext++;
    count = _t3dParseFileRead(scan->file, scan->buffer, sizeof(scan->buffer));
    if (count > 0) {
        scan->bufferEnd = scan->buffer + count;
        scan->bufferNext = scan->buffer + 1;
        return scan->buffer[0];
    }
    if (count < 0)
        _t3dParseError(scan->parser, "ASCII scanner: read error");
    return -1;
}

__inline void count(T3D_MKSLEXCONTEXT* scan)   /* 0x100360e0 */
{
    char* text = scan->text;
    int i;
    char c;

    for (i = 0; text[i]; i++) {
        c = text[i];
        if (c == '\n') {
            scan->column = 0;
            continue;
        }
        if (c == '\t') {
            scan->column += 8 - scan->column % 8;
            continue;
        }
        scan->column++;
    }
}

int __cdecl _t3dScanAsciiGetToken(T3D_SCANCONTEXT* scan)   /* 0x10030500 */
{
    T3D_MKSLEXCONTEXT* lex = (T3D_MKSLEXCONTEXT*)scan;
    T3D_PARSECONTEXT* parser = lex->parser;
    char* value = parser->tokenValue;           /* yylval */
    char* yytext = lex->text;
    int c, i, yybase;
    int yyst;
    int yyfmin, yyfmax;
    int yyoldi, yyoleng;
    int yyeof;

    if (yyin == NULL)
        yyin = stdin;
    if (yyout == NULL)
        yyout = stdout;
    i = lex->textLength;
    yyeof = 0;
    YY_SCANNER;

yy_again:
    if ((lex->textLength = i) > 0) {
        lex->previousChar = yytext[i - 1];
        while (i > 0)
            if (yytext[--i] == YYNEWLINE)
                yylineno++;
    }
    lex->pushbackEnd -= lex->textLength;
    if (lex->pushbackEnd > 0)
        memmove(yytext, yytext + lex->textLength, lex->pushbackEnd);
    i = 0;
    yyoldi = i;

    yyst = yy_begin[lex->startState + (lex->previousChar == YYNEWLINE ? 1 : 0)];
    lex->states[i] = yyst;
    do {
        if (i >= YYLMAX) {
            _t3dParseError(parser, "lex: %s", "Token buffer overflow");
            return -2;
        }
        if (i < lex->pushbackEnd)
            c = yytext[i];
        else if (!yyeof && (c = readNextChar(lex)) != EOF) {
            lex->pushbackEnd = i + 1;
            yytext[i] = (char)c;
        } else {
            c = EOF;
            if (i == yyoldi) {
                yyeof = 0;
                if (yywrap())
                    return 0;
                else
                    goto yy_again;
            }
            yyeof = 1;
            break;
        }
        while ((yybase = yy_base[yyst] + (unsigned char)c) > YY_NXTMAX || yy_check[yybase] != yyst) {
            if (yyst == YY_ENDST)
                goto yy_jammed;
            yyst = yy_default[yyst];
        }
        yyst = yy_next[yybase];
yy_jammed:
        lex->states[++i] = yyst;
    } while (!(yyst == YY_ENDST || yy_base[yyst] > YY_NXTMAX && yy_default[yyst] == YY_ENDST));
    if (yyst != YY_ENDST)
        ++i;

    while (--i > yyoldi) {
        yyst = lex->states[i];
        if ((yyfmin = yy_final[yyst]) < (yyfmax = yy_final[yyst + 1]))
            goto yy_found;
    }
    i = yyoldi + 1;
    putc(yytext[yyoldi], yyout);
    goto yy_again;

yy_found:
    yyoleng = i;
    if ((c = (int)(yy_la_act[yyfmin] >> 9) - 1) >= 0) {
        unsigned char* bv = yy_look + c * YY_LA_SIZE;
        static unsigned char bits[8] = { 1 << 0, 1 << 1, 1 << 2, 1 << 3, 1 << 4, 1 << 5, 1 << 6, 1 << 7 };      /* 0x100f1b38 */

        while (1) {
            if (--i < yyoldi) {
                i = yyoleng;
                break;
            }
            yyst = lex->states[i];
            if (bv[(unsigned)yyst / 8] & bits[(unsigned)yyst % 8])
                break;
        }
    }

    lex->textLength = i;
    YY_USER;
    for (;;) {      /* never comes round; without it the compiler shares the ends of the rules another way */
    switch (yy_la_act[yyfmin] & 0777) {
    case 0:   /* a comment */
        {
            int c;

            while ((c = _t3dScanAsciiInput(lex)) != '\n' && c > 0)
                ;
            lex->line++;
            break;
        }
        break;
    case 1:   /* 2DSPRITE */
        {
        count(lex);
        return 0x9D;
        }
        break;
    case 2:   /* 2DSPRITEDEF */
        {
        count(lex);
        return 0x9E;
        }
        break;
    case 3:   /* 2DSPRITETAG */
        {
        count(lex);
        return 0x9F;
        }
        break;
    case 4:   /* 3DSPRITE */
        {
        count(lex);
        return 0xA0;
        }
        break;
    case 5:   /* 3DSPRITEDEF */
        {
        count(lex);
        return 0xA1;
        }
        break;
    case 6:   /* 3DSPRITETAG */
        {
        count(lex);
        return 0xA2;
        }
        break;
    case 7:   /* 4DSPRITE */
        {
        count(lex);
        return 0xA3;
        }
        break;
    case 8:   /* 4DSPRITEDEF */
        {
        count(lex);
        return 0xA4;
        }
        break;
    case 9:   /* 4DSPRITETAG */
        {
        count(lex);
        return 0xA5;
        }
        break;
    case 10:  /* ACTION */
        {
        count(lex);
        return 0x23;
        }
        break;
    case 11:  /* ACTIVE */
        {
        count(lex);
        return 0xA6;
        }
        break;
    case 12:  /* ACTIVEGEOMETRY */
        {
        count(lex);
        return 0xA7;
        }
        break;
    case 13:  /* ACTIVEGEOMETRYREGION */
        {
        count(lex);
        return 0xA8;
        }
        break;
    case 14:  /* ACTORDEF */
        {
        count(lex);
        return 0xA9;
        }
        break;
    case 15:  /* ACTORINST */
        {
        count(lex);
        return 0xAA;
        }
        break;
    case 16:  /* ACTORTAG */
        {
        count(lex);
        return 0xAB;
        }
        break;
    case 17:  /* AMBIENTLIGHT */
        {
        count(lex);
        return 0x24;
        }
        break;
    case 18:  /* BACKTREE */
        {
        count(lex);
        return 0x25;
        }
        break;
    case 19:  /* BEGINFILE */
        {
        count(lex);
        return 0x2;
        }
        break;
    case 20:  /* BEGINTIME */
        {
        count(lex);
        return 0xAC;
        }
        break;
    case 21:  /* BLITSPRITE */
        {
        count(lex);
        return 0x12D;
        }
        break;
    case 22:  /* BLITSPRITEDEFINITION */
        {
        count(lex);
        return 0x12E;
        }
        break;
    case 23:  /* BMINFO */
        {
        count(lex);
        return 0x124;
        }
        break;
    case 24:  /* BOUNDINGRADIUS */
        {
        count(lex);
        return 0x26;
        }
        break;
    case 25:  /* BRIGHTNESS */
        {
        count(lex);
        return 0x27;
        }
        break;
    case 26:  /* BSPNODE */
        {
        count(lex);
        return 0x28;
        }
        break;
    case 27:  /* CALLBACK */
        {
        count(lex);
        return 0xAD;
        }
        break;
    case 28:  /* CENTEROFFSET */
        {
        count(lex);
        return 0xAE;
        }
        break;
    case 29:  /* COLOR */
        {
        count(lex);
        return 0x135;
        }
        break;
    case 30:  /* COMPONENT */
        {
        count(lex);
        return 0x29;
        }
        break;
    case 31:  /* COMPOSITESPRITE */
        {
        count(lex);
        return 0xAF;
        }
        break;
    case 32:  /* COMPOSITESPRITEDEF */
        {
        count(lex);
        return 0xB0;
        }
        break;
    case 33:  /* COMPOSITESPRITETAG */
        {
        count(lex);
        return 0xB1;
        }
        break;
    case 34:  /* CONSTANT */
        {
        count(lex);
        return 0xB2;
        }
        break;
    case 35:  /* CPIWORLD */
        {
        count(lex);
        return 0x82;
        }
        break;
    case 36:  /* CURRENTACTION */
        {
        count(lex);
        return 0x2A;
        }
        break;
    case 37:  /* CURRENTFRAME */
        {
        count(lex);
        return 0x2B;
        }
        break;
    case 38:  /* DAG */
        {
        count(lex);
        return 0x2C;
        }
        break;
    case 39:  /* DEFAULTPALETTEFILE */
        {
        count(lex);
        return 0xB3;
        }
        break;
    case 40:  /* DEFINITION */
        {
        count(lex);
        return 0x2D;
        }
        break;
    case 41:  /* DELTATIME */
        {
        count(lex);
        return 0xB4;
        }
        break;
    case 42:  /* DEPTHSCALE */
        {
        count(lex);
        return 0x127;
        }
        break;
    case 43:  /* DESTROYTIME */
        {
        count(lex);
        return 0xB5;
        }
        break;
    case 44:  /* DIRECTIONALLIGHT */
        {
        count(lex);
        return 0x129;
        }
        break;
    case 45:  /* DISTANCE */
        {
        count(lex);
        return 0x11D;
        }
        break;
    case 46:  /* DOPPLER */
        {
        count(lex);
        return 0xB7;
        }
        break;
    case 47:  /* DRYWAVE */
        {
        count(lex);
        return 0xB8;
        }
        break;
    case 48:  /* DYNAMIC */
        {
        count(lex);
        return 0x2E;
        }
        break;
    case 49:  /* EDGEPOLYGON */
        {
        count(lex);
        return 0x2F;
        }
        break;
    case 50:  /* EDGEWALL */
        {
        count(lex);
        return 0x30;
        }
        break;
    case 51:  /* ENABLEGOURAUD2 */
        {
        count(lex);
        return 0xB9;
        }
        break;
    case 52:  /* ENCODEDVISIBILITY */
        {
        count(lex);
        return 0x137;
        }
        break;
    case 53:  /* END2DSPRITEDEF */
        {
        count(lex);
        return 0xBA;
        }
        break;
    case 54:  /* END3DSPRITEDEF */
        {
        count(lex);
        return 0xBB;
        }
        break;
    case 55:  /* END4DSPRITEDEF */
        {
        count(lex);
        return 0xBC;
        }
        break;
    case 56:  /* ENDACTION */
        {
        count(lex);
        return 0xBD;
        }
        break;
    case 57:  /* ENDACTORDEF */
        {
        count(lex);
        return 0xBE;
        }
        break;
    case 58:  /* ENDACTORINST */
        {
        count(lex);
        return 0xBF;
        }
        break;
    case 59:  /* ENDAMBIENTLIGHT */
        {
        count(lex);
        return 0x136;
        }
        break;
    case 60:  /* ENDBLITSPRITEDEFINITION */
        {
        count(lex);
        return 0x12F;
        }
        break;
    case 61:  /* ENDBSPNODE */
        {
        count(lex);
        return 0xC0;
        }
        break;
    case 62:  /* ENDCOMPONENT */
        {
        count(lex);
        return 0xC1;
        }
        break;
    case 63:  /* ENDCOMPOSITESPRITEDEF */
        {
        count(lex);
        return 0xC2;
        }
        break;
    case 64:  /* ENDDAG */
        {
        count(lex);
        return 0xC3;
        }
        break;
    case 65:  /* ENDDIRECTIONALLIGHT */
        {
        count(lex);
        return 0x12C;
        }
        break;
    case 66:  /* ENDFACE */
        {
        count(lex);
        return 0xC4;
        }
        break;
    case 67:  /* ENDFILE */
        {
        count(lex);
        return 0;
        }
        break;
    case 68:  /* ENDHEADING */
        {
        count(lex);
        return 0xC5;
        }
        break;
    case 69:  /* ENDHIERARCHICALSPRITEDEF */
        {
        count(lex);
        return 0xC6;
        }
        break;
    case 70:  /* ENDLEVELOFDETAIL */
        {
        count(lex);
        return 0xC7;
        }
        break;
    case 71:  /* ENDLIGHTDEFINITION */
        {
        count(lex);
        return 0xC8;
        }
        break;
    case 72:  /* ENDOBSTACLE */
        {
        count(lex);
        return 0xC9;
        }
        break;
    case 73:  /* ENDPARTICLESPRITEDEF */
        {
        count(lex);
        return 0xCA;
        }
        break;
    case 74:  /* ENDPITCH */
        {
        count(lex);
        return 0xCB;
        }
        break;
    case 75:  /* ENDPOINTLIGHT */
        {
        count(lex);
        return 0xCC;
        }
        break;
    case 76:  /* ENDPOLYHEDRON */
        {
        count(lex);
        return 0xCD;
        }
        break;
    case 77:  /* ENDPOLYHEDRONDEFINITION */
        {
        count(lex);
        return 0xCE;
        }
        break;
    case 78:  /* ENDREGION */
        {
        count(lex);
        return 0xCF;
        }
        break;
    case 79:  /* ENDRENDERINFO */
        {
        count(lex);
        return 0xD0;
        }
        break;
    case 80:  /* ENDSIMPLESPRITEDEF */
        {
        count(lex);
        return 0xD3;
        }
        break;
    case 81:  /* ENDSIMPLESPRITEINST */
        {
        count(lex);
        return 0xD4;
        }
        break;
    case 82:  /* ENDSOUNDDEFINITION */
        {
        count(lex);
        return 0xD1;
        }
        break;
    case 83:  /* ENDSOUNDINSTANCE */
        {
        count(lex);
        return 0xD2;
        }
        break;
    case 84:  /* ENDSPHERELIST */
        {
        count(lex);
        return 0x120;
        }
        break;
    case 85:  /* ENDSPHERELISTDEFINITION */
        {
        count(lex);
        return 0x122;
        }
        break;
    case 86:  /* ENDTRACKDEFINITION */
        {
        count(lex);
        return 0xD5;
        }
        break;
    case 87:  /* ENDTRACKINSTANCE */
        {
        count(lex);
        return 0xD6;
        }
        break;
    case 88:  /* ENDVISIBLELIST */
        {
        count(lex);
        return 0xD8;
        }
        break;
    case 89:  /* ENDVISNODE */
        {
        count(lex);
        return 0xD7;
        }
        break;
    case 90:  /* ENDVISTREE */
        {
        count(lex);
        return 0xD9;
        }
        break;
    case 91:  /* ENDWALL */
        {
        count(lex);
        return 0xDA;
        }
        break;
    case 92:  /* ENDWORLD */
        {
        count(lex);
        return 0x83;
        }
        break;
    case 93:  /* ENDWORLDNODE */
        {
        count(lex);
        return 0x31;
        }
        break;
    case 94:  /* ENDWORLDTREE */
        {
        count(lex);
        return 0xDB;
        }
        break;
    case 95:  /* ENDZONE */
        {
        count(lex);
        return 0x134;
        }
        break;
    case 96:  /* FACE */
        {
        count(lex);
        return 0x32;
        }
        break;
    case 97:  /* FLOOR */
        {
        count(lex);
        return 0xDC;
        }
        break;
    case 98:  /* FOGDISTANCE */
        {
        count(lex);
        return 0x119;
        }
        break;
    case 99:  /* FRAME */
        {
        count(lex);
        return 0xDD;
        }
        break;
    case 100: /* FRAMETRANSFORM */
        {
        count(lex);
        return 0xDE;
        }
        break;
    case 101: /* FRONTTREE */
        {
        count(lex);
        return 0x33;
        }
        break;
    case 102: /* GEOMETRYCUTTINGOBSTACLE */
        {
        count(lex);
        return 0xDF;
        }
        break;
    case 103: /* HEADING */
        {
        count(lex);
        return 0x34;
        }
        break;
    case 104: /* HEADINGCAP */
        {
        count(lex);
        return 0xE0;
        }
        break;
    case 105: /* HIERARCHICALSPRITE */
        {
        count(lex);
        return 0xE1;
        }
        break;
    case 106: /* HIERARCHICALSPRITEDEF */
        {
        count(lex);
        return 0xE2;
        }
        break;
    case 107: /* IMMEDIATE */
        {
        count(lex);
        return 0xE3;
        }
        break;
    case 108: /* INCLUDE */
        {
        count(lex);
        return 0xE4;
        }
        break;
    case 109: /* INTERPOLATE */
        {
        count(lex);
        return 0x35;
        }
        break;
    case 110: /* INTERRUPT */
        {
        count(lex);
        return 0xE5;
        }
        break;
    case 111: /* LARGEDOTS */
        {
        count(lex);
        return 0x11B;
        }
        break;
    case 112: /* LEVELOFDETAIL */
        {
        count(lex);
        return 0x36;
        }
        break;
    case 113: /* LIGHT */
        {
        count(lex);
        return 0xE6;
        }
        break;
    case 114: /* LIGHTDEFINITION */
        {
        count(lex);
        return 0xE7;
        }
        break;
    case 115: /* LIGHTLEVELS */
        {
        count(lex);
        return 0xE8;
        }
        break;
    case 116: /* LOCATION */
        {
        count(lex);
        return 0x37;
        }
        break;
    case 117: /* LOOP */
        {
        count(lex);
        return 0xE9;
        }
        break;
    case 118: /* MAXDISTANCE */
        {
        count(lex);
        return 0x11D;
        }
        break;
    case 119: /* MINDISTANCE */
        {
        count(lex);
        return 0x11C;
        }
        break;
    case 120: /* NEXTREGION */
        {
        count(lex);
        return 0x38;
        }
        break;
    case 121: /* NORMAL */
        {
        count(lex);
        return 0x12A;
        }
        break;
    case 122: /* NORMALABCD */
        {
        count(lex);
        return 0xEA;
        }
        break;
    case 123: /* NULLSPRITE */
        {
        count(lex);
        return 0x39;
        }
        break;
    case 124: /* NUMACTIONS */
        {
        count(lex);
        return 0x3A;
        }
        break;
    case 125: /* NUMBSPNODES */
        {
        count(lex);
        return 0x3B;
        }
        break;
    case 126: /* NUMBUFFERS */
        {
        count(lex);
        return 0xEB;
        }
        break;
    case 127: /* NUMCOMPONENTS */
        {
        count(lex);
        return 0x3C;
        }
        break;
    case 128: /* NUMCUTTINGOBSTACLES */
        {
        count(lex);
        return 0x3D;
        }
        break;
    case 129: /* NUMDAGS */
        {
        count(lex);
        return 0x3E;
        }
        break;
    case 130: /* NUMFACES */
        {
        count(lex);
        return 0x3F;
        }
        break;
    case 131: /* NUMFRAMES */
        {
        count(lex);
        return 0x40;
        }
        break;
    case 132: /* NUMHEADINGS */
        {
        count(lex);
        return 0x41;
        }
        break;
    case 133: /* NUMLEVELSOFDETAIL */
        {
        count(lex);
        return 0x42;
        }
        break;
    case 134: /* NUMOBSTACLES */
        {
        count(lex);
        return 0x43;
        }
        break;
    case 135: /* NUMPITCHES */
        {
        count(lex);
        return 0x44;
        }
        break;
    case 136: /* NUMPROXIMALREGIONS */
        {
        count(lex);
        return 0x45;
        }
        break;
    case 137: /* NUMREGIONS */
        {
        count(lex);
        return 0xEC;
        }
        break;
    case 138: /* NUMREGIONVERTEX */
        {
        count(lex);
        return 0x47;
        }
        break;
    case 139: /* NUMRENDERVERTICES */
        {
        count(lex);
        return 0x46;
        }
        break;
    case 140: /* NUMSPHERES */
        {
        count(lex);
        return 0x11E;
        }
        break;
    case 141: /* NUMSUBDAGS */
        {
        count(lex);
        return 0x48;
        }
        break;
    case 142: /* NUMVERTICES */
        {
        count(lex);
        return 0x49;
        }
        break;
    case 143: /* NUMVISLIST */
        {
        count(lex);
        return 0x4A;
        }
        break;
    case 144: /* NUMVISNODE */
        {
        count(lex);
        return 0x4B;
        }
        break;
    case 145: /* NUMWALLS */
        {
        count(lex);
        return 0x4C;
        }
        break;
    case 146: /* NUMWORLDNODES */
        {
        count(lex);
        return 0xED;
        }
        break;
    case 147: /* OBSTACLE */
        {
        count(lex);
        return 0x4D;
        }
        break;
    case 148: /* OFF */
        {
        count(lex);
        return 0x4E;
        }
        break;
    case 149: /* ON */
        {
        count(lex);
        return 0x4F;
        }
        break;
    case 150: /* PAN */
        {
        count(lex);
        return 0xEE;
        }
        break;
    case 151: /* PARTICLESPRITE */
        {
        count(lex);
        return 0xEF;
        }
        break;
    case 152: /* PARTICLESPRITEDEF */
        {
        count(lex);
        return 0xF0;
        }
        break;
    case 153: /* PARTICLESPRITETAG */
        {
        count(lex);
        return 0xF1;
        }
        break;
    case 154: /* PASSABLE */
        {
        count(lex);
        return 0xF2;
        }
        break;
    case 155: /* PEN */
        {
        count(lex);
        return 0x50;
        }
        break;
    case 156: /* PITCH */
        {
        count(lex);
        return 0xF3;
        }
        break;
    case 157: /* PITCHCAP */
        {
        count(lex);
        return 0xF4;
        }
        break;
    case 158: /* PLANE */
        {
        count(lex);
        return 0xF5;
        }
        break;
    case 159: /* POINTLIGHT */
        {
        count(lex);
        return 0xF6;
        }
        break;
    case 160: /* POLYHEDRON */
        {
        count(lex);
        return 0xF7;
        }
        break;
    case 161: /* POLYHEDRONDEFINITION */
        {
        count(lex);
        return 0xF8;
        }
        break;
    case 162: /* POSITIONBASED */
        {
        count(lex);
        return 0xF9;
        }
        break;
    case 163: /* PROXIMALREGION */
        {
        count(lex);
        return 0x51;
        }
        break;
    case 164: /* RANGE */
        {
        count(lex);
        return 0xFA;
        }
        break;
    case 165: /* RADIUSOFINFLUENCE */
        {
        count(lex);
        return 0x52;
        }
        break;
    case 166: /* REGION */
        {
        count(lex);
        return 0x53;
        }
        break;
    case 167: /* REGIONFOG */
        {
        count(lex);
        return 0xFB;
        }
        break;
    case 168: /* REGIONS */
        {
        count(lex);
        return 0x12B;
        }
        break;
    case 169: /* REGIONTAG */
        {
        count(lex);
        return 0xFC;
        }
        break;
    case 170: /* RENDERINFO */
        {
        count(lex);
        return 0x54;
        }
        break;
    case 171: /* RENDERMETHOD */
        {
        count(lex);
        lex->startState = 8;
        return 0x55;
        }
        break;
    case 172: /* REVERB */
        {
        count(lex);
        return 0xFD;
        }
        break;
    case 173: /* REVERBVOLUME */
        {
        count(lex);
        return 0xFF;
        }
        break;
    case 174: /* REVERBOFFSET */
        {
        count(lex);
        return 0xFE;
        }
        break;
    case 175: /* REVERSE */
        {
        count(lex);
        return 0x56;
        }
        break;
    case 176: /* RGBPEN */
        {
        count(lex);
        return 0x125;
        }
        break;
    case 177: /* SCALEDAMBIENT */
        {
        count(lex);
        return 0x101;
        }
        break;
    case 178: /* SCALEFACTOR */
        {
        count(lex);
        return 0x57;
        }
        break;
    case 179: /* SPHERE */
        {
        count(lex);
        return 0x5A;
        }
        break;
    case 180: /* SIMPLESPRITE */
        {
        count(lex);
        return 0x102;
        }
        break;
    case 181: /* SIMPLESPRITEDEF */
        {
        count(lex);
        return 0x107;
        }
        break;
    case 182: /* SIMPLESPRITEINST */
        {
        count(lex);
        return 0x109;
        }
        break;
    case 183: /* SIMPLESPRITETAG */
        {
        count(lex);
        return 0x108;
        }
        break;
    case 184: /* SKIPFRAMES */
        {
        count(lex);
        return 0x11A;
        }
        break;
    case 185: /* SKYREGION */
        {
        count(lex);
        return 0x103;
        }
        break;
    case 186: /* SLEEP */
        {
        count(lex);
        return 0x58;
        }
        break;
    case 187: /* SOUND */
        {
        count(lex);
        return 0x59;
        }
        break;
    case 188: /* SOUNDDEFINITION */
        {
        count(lex);
        return 0x104;
        }
        break;
    case 189: /* SOUNDINSTANCE */
        {
        count(lex);
        return 0x105;
        }
        break;
    case 190: /* SPHERELIST */
        {
        count(lex);
        return 0x11F;
        }
        break;
    case 191: /* SPHERELISTDEFINITION */
        {
        count(lex);
        return 0x121;
        }
        break;
    case 192: /* SPRITESIZE */
        {
        count(lex);
        return 0x106;
        }
        break;
    case 193: /* SPRITEVOLUMEONLY */
        {
        count(lex);
        return 0x123;
        }
        break;
    case 194: /* SSPRITEINSTTAG */
        {
        count(lex);
        return 0x10A;
        }
        break;
    case 195: /* STATIC */
        {
        count(lex);
        return 0x131;
        }
        break;
    case 196: /* STATICINFLUENCE */
        {
        count(lex);
        return 0x132;
        }
        break;
    case 197: /* SUBDAGLIST */
        {
        count(lex);
        return 0x5B;
        }
        break;
    case 198: /* SYNC */
        {
        count(lex);
        return 0x10B;
        }
        break;
    case 199: /* TAG */
        {
        count(lex);
        return 0x5C;
        }
        break;
    case 200: /* TEMPORARY */
        {
        count(lex);
        return 0x10C;
        }
        break;
    case 201: /* TOPORBOTTOMVIEW */
        {
        count(lex);
        return 0x128;
        }
        break;
    case 202: /* TRACK */
        {
        count(lex);
        return 0x5D;
        }
        break;
    case 203: /* TRACKDEFINITION */
        {
        count(lex);
        return 0x10D;
        }
        break;
    case 204: /* TRACKINSTANCE */
        {
        count(lex);
        return 0x10E;
        }
        break;
    case 205: /* TRANSPARENT */
        {
        count(lex);
        return 0x130;
        }
        break;
    case 206: /* TWOSIDED */
        {
        count(lex);
        return 0x5E;
        }
        break;
    case 207: /* UAXIS */
        {
        count(lex);
        return 0x5F;
        }
        break;
    case 208: /* UPDATE */
        {
        count(lex);
        return 0x10F;
        }
        break;
    case 209: /* USERDATA */
        {
        count(lex);
        lex->startState = 4;
        }
        break;
    case 210: /* UV */
        {
        count(lex);
        return 0x60;
        }
        break;
    case 211: /* UVORIGIN */
        {
        count(lex);
        return 0x61;
        }
        break;
    case 212: /* VAXIS */
        {
        count(lex);
        return 0x62;
        }
        break;
    case 213: /* VERTEXLIST */
        {
        count(lex);
        return 0x63;
        }
        break;
    case 214: /* VISIBLELIST */
        {
        count(lex);
        return 0x64;
        }
        break;
    case 215: /* VISLISTINDEX */
        {
        count(lex);
        return 0x112;
        }
        break;
    case 216: /* VISNODE */
        {
        count(lex);
        return 0x65;
        }
        break;
    case 217: /* VISTREE */
        {
        count(lex);
        return 0x111;
        }
        break;
    case 218: /* VOLUME */
        {
        count(lex);
        return 0x113;
        }
        break;
    case 219: /* WALL */
        {
        count(lex);
        return 0x66;
        }
        break;
    case 220: /* WETWAVE */
        {
        count(lex);
        return 0x114;
        }
        break;
    case 221: /* WORLDNODE */
        {
        count(lex);
        return 0x67;
        }
        break;
    case 222: /* WORLDREGIONTAG */
        {
        count(lex);
        return 0x115;
        }
        break;
    case 223: /* WORLDTREE */
        {
        count(lex);
        return 0x116;
        }
        break;
    case 224: /* XYZ */
        {
        count(lex);
        return 0x6D;
        }
        break;
    case 225: /* XYZPEN */
        {
        count(lex);
        return 0x6B;
        }
        break;
    case 226: /* XYZRGBPEN */
        {
        count(lex);
        return 0x126;
        }
        break;
    case 227: /* XYZ_EDGE */
        {
        count(lex);
        return 0x6A;
        }
        break;
    case 228: /* XYZ_VERTEX */
        {
        count(lex);
        return 0x6C;
        }
        break;
    case 229: /* XY_EDGE */
        {
        count(lex);
        return 0x68;
        }
        break;
    case 230: /* XY_LINE */
        {
        count(lex);
        return 0x117;
        }
        break;
    case 231: /* XY_VERTEX */
        {
        count(lex);
        return 0x69;
        }
        break;
    case 232: /* ZONE */
        {
        count(lex);
        return 0x133;
        }
        break;
    case 233: /* MATERIALDEFINITION */
        {
        count(lex);
        return 0x190;
        }
        break;
    case 234: /* ENDMATERIALDEFINITION */
        {
        count(lex);
        return 0x191;
        }
        break;
    case 235: /* MATERIALPALETTE */
        {
        count(lex);
        return 0x19B;
        }
        break;
    case 236: /* ENDMATERIALPALETTE */
        {
        count(lex);
        return 0x19C;
        }
        break;
    case 237: /* MATERIAL */
        {
        count(lex);
        return 0x192;
        }
        break;
    case 238: /* NUMMATERIALS */
        {
        count(lex);
        return 0x193;
        }
        break;
    case 239: /* DMSPRITEDEF */
        {
        count(lex);
        return 0x194;
        }
        break;
    case 240: /* ENDDMSPRITEDEF */
        {
        count(lex);
        return 0x195;
        }
        break;
    case 241: /* DMFACE */
        {
        count(lex);
        return 0x196;
        }
        break;
    case 242: /* ENDDMFACE */
        {
        count(lex);
        return 0x197;
        }
        break;
    case 243: /* NUMUVS */
        {
        count(lex);
        return 0x198;
        }
        break;
    case 244: /* NUMVERTEXNORMALS */
        {
        count(lex);
        return 0x199;
        }
        break;
    case 245: /* SKINASSIGNMENTGROUPS */
        {
        count(lex);
        return 0x19A;
        }
        break;
    case 246: /* MATERIALINDEX */
        {
        count(lex);
        return 0x19D;
        }
        break;
    case 247: /* DEFORMATIONTRACKDEF */
        {
        count(lex);
        return 0x19E;
        }
        break;
    case 248: /* ENDDEFORMATIONTRACKDEF */
        {
        count(lex);
        return 0x19F;
        }
        break;
    case 249: /* XYZDEFORMATIONFRAME */
        {
        count(lex);
        return 0x1A3;
        }
        break;
    case 250: /* ENDXYZDEFORMATIONFRAME */
        {
        count(lex);
        return 0x1A4;
        }
        break;
    case 251: /* NUMATTACHEDSKINS */
        {
        count(lex);
        return 0x1A1;
        }
        break;
    case 252: /* DMSPRITE */
        {
        count(lex);
        return 0x1A2;
        }
        break;
    case 253: /* TRIANGLE */
        {
        count(lex);
        return 0x1A5;
        }
        break;
    case 254: /* LINKSKINUPDATESTODAGINDEX */
        {
        count(lex);
        return 0x1A6;
        }
        break;
    case 255: /* DEFORMATIONTRACK */
        {
        count(lex);
        return 0x1A0;
        }
        break;
    case 256: /* VCHAINS */
        {
        count(lex);
        return 0x1A7;
        }
        break;
    case 257: /* SEGMENTCHAIN */
        {
        count(lex);
        return 0x1A9;
        }
        break;
    case 258: /* NUMVERTEXCHAINS */
        {
        count(lex);
        return 0x1A8;
        }
        break;
    case 259: /* NUMMESHOPS */
        {
        count(lex);
        return 0x1AA;
        }
        break;
    case 260: /* MESHOP_FA */
        {
        count(lex);
        return 0x1AB;
        }
        break;
    case 261: /* MESHOP_SW */
        {
        count(lex);
        return 0x1AC;
        }
        break;
    case 262: /* MESHOP_EL */
        {
        count(lex);
        return 0x1AD;
        }
        break;
    case 263: /* MESHOP_VA */
        {
        count(lex);
        return 0x1AE;
        }
        break;
    case 264: /* RGB */
        {
        count(lex);
        return 0x1AF;
        }
        break;
    case 265: /* NUMRGBS */
        {
        count(lex);
        return 0x1B0;
        }
        break;
    case 266: /* FACEMATERIALGROUPS */
        {
        count(lex);
        return 0x1B1;
        }
        break;
    case 267: /* VERTEXMATERIALGROUPS */
        {
        count(lex);
        return 0x1B2;
        }
        break;
    case 268: /* RGBDEFORMATIONTRACKDEF */
        {
        count(lex);
        return 0x1B3;
        }
        break;
    case 269: /* ENDRGBDEFORMATIONTRACKDEF */
        {
        count(lex);
        return 0x1B4;
        }
        break;
    case 270: /* RGBDEFORMATIONFRAME */
        {
        count(lex);
        return 0x1B5;
        }
        break;
    case 271: /* ENDRGBDEFORMATIONFRAME */
        {
        count(lex);
        return 0x1B6;
        }
        break;
    case 272: /* RGBDEFORMATIONTRACK */
        {
        count(lex);
        return 0x1B7;
        }
        break;
    case 273: /* LIGHTSDYNAMICSCENE */
        {
        count(lex);
        return 0x1B8;
        }
        break;
    case 274: /* HOTSPOT */
        {
        count(lex);
        return 0x1B9;
        }
        break;
    case 275: /* BOUNDINGBOX */
        {
        count(lex);
        return 0x1BA;
        }
        break;
    case 276: /* USEBOUNDINGBOX */
        {
        count(lex);
        return 0x1BB;
        }
        break;
    case 277: /* PCLOUDDEFINITION */
        {
        count(lex);
        return 0x1BC;
        }
        break;
    case 278: /* ENDPCLOUDDEFINITION */
        {
        count(lex);
        return 0x1BD;
        }
        break;
    case 279: /* MAXPCLOUDSIZE */
        {
        count(lex);
        return 0x1BE;
        }
        break;
    case 280: /* PARTICLETYPE */
        {
        count(lex);
        return 0x1BF;
        }
        break;
    case 281: /* POINT */
        {
        count(lex);
        return 0x1C0;
        }
        break;
    case 282: /* LINE */
        {
        count(lex);
        return 0x1C1;
        }
        break;
    case 283: /* SPLASH */
        {
        count(lex);
        return 0x1C2;
        }
        break;
    case 284: /* AUTODESTROY */
        {
        count(lex);
        return 0x1C3;
        }
        break;
    case 285: /* COLLIDE */
        {
        count(lex);
        return 0x1C4;
        }
        break;
    case 286: /* RESPAWN */
        {
        count(lex);
        return 0x1C5;
        }
        break;
    case 287: /* VIEWRELX */
        {
        count(lex);
        return 0x1C6;
        }
        break;
    case 288: /* VIEWRELY */
        {
        count(lex);
        return 0x1C7;
        }
        break;
    case 289: /* VIEWRELZ */
        {
        count(lex);
        return 0x1C8;
        }
        break;
    case 290: /* BROWNIAN */
        {
        count(lex);
        return 0x1C9;
        }
        break;
    case 291: /* FADE */
        {
        count(lex);
        return 0x1CA;
        }
        break;
    case 292: /* UPDATEBBOX */
        {
        count(lex);
        return 0x1CB;
        }
        break;
    case 293: /* POINTGRAVITY */
        {
        count(lex);
        return 0x1CC;
        }
        break;
    case 294: /* SPAWNTYPE */
        {
        count(lex);
        return 0x1CD;
        }
        break;
    case 295: /* BOX */
        {
        count(lex);
        return 0x1CE;
        }
        break;
    case 296: /* RING */
        {
        count(lex);
        return 0x1CF;
        }
        break;
    case 297: /* SPRAY */
        {
        count(lex);
        return 0x1D0;
        }
        break;
    case 298: /* DISK */
        {
        count(lex);
        return 0x1D1;
        }
        break;
    case 299: /* RING2 */
        {
        count(lex);
        return 0x1D2;
        }
        break;
    case 300: /* GRAVITYMULT */
        {
        count(lex);
        return 0x1D3;
        }
        break;
    case 301: /* GRAVITYXYZ */
        {
        count(lex);
        return 0x1D4;
        }
        break;
    case 302: /* PCLOUDDURATION */
        {
        count(lex);
        return 0x1D5;
        }
        break;
    case 303: /* SPAWNBOX */
        {
        count(lex);
        return 0x1D6;
        }
        break;
    case 304: /* SPAWNRADIUS */
        {
        count(lex);
        return 0x1D7;
        }
        break;
    case 305: /* SPAWNANGLE */
        {
        count(lex);
        return 0x1D8;
        }
        break;
    case 306: /* LIFESPAN */
        {
        count(lex);
        return 0x1D9;
        }
        break;
    case 307: /* SPAWNVELOCITYXYZ */
        {
        count(lex);
        return 0x1DA;
        }
        break;
    case 308: /* SPAWNVELOCITYMULT */
        {
        count(lex);
        return 0x1DB;
        }
        break;
    case 309: /* SPAWNRATE */
        {
        count(lex);
        return 0x1DC;
        }
        break;
    case 310: /* SPAWNNEVER */
        {
        count(lex);
        return 0x1DD;
        }
        break;
    case 311: /* SPAWNSCALE */
        {
        count(lex);
        return 0x1DE;
        }
        break;
    case 312: /* TINT */
        {
        count(lex);
        return 0x1DF;
        }
        break;
    case 313: /* PCLOUDINSTANCE */
        {
        count(lex);
        return 0x1E0;
        }
        break;
    case 314: /* ENDPCLOUDINSTANCE */
        {
        count(lex);
        return 0x1E1;
        }
        break;
    case 315: /* OBJECTRELATIVE */
        {
        count(lex);
        return 0x1E2;
        }
        break;
    case 316: /* PARENTOBJECTRELATIVE */
        {
        count(lex);
        return 0x1E3;
        }
        break;
    case 317: /* SPAWNSCALERELATIVE */
        {
        count(lex);
        return 0x1E4;
        }
        break;
    case 318: /* HIDEWITHSPAWNOBJECT */
        {
        count(lex);
        return 0x1E5;
        }
        break;
    case 319: /* RGBA */
        {
        count(lex);
        return 0x1E6;
        }
        break;
    case 320: /* NUMRGBAS */
        {
        count(lex);
        return 0x1E7;
        }
        break;
    case 321: /* CONSTANTAMBIENT */
        {
        count(lex);
        return 0x1E8;
        }
        break;
    case 322: /* UVSHIFTPERMS */
        {
        count(lex);
        return 0x1E9;
        }
        break;
    case 323: /* DMFACE2 */
        {
        count(lex);
        return 0x1EA;
        }
        break;
    case 324: /* ENDDMFACE2 */
        {
        count(lex);
        return 0x1EB;
        }
        break;
    case 325: /* NUMFACE2S */
        {
        count(lex);
        return 0x1EC;
        }
        break;
    case 326: /* DMSPRITEDEF2 */
        {
        count(lex);
        return 0x1ED;
        }
        break;
    case 327: /* ENDDMSPRITEDEF2 */
        {
        count(lex);
        return 0x1EE;
        }
        break;
    case 328: /* FPSCALE */
        {
        count(lex);
        return 0x1EF;
        }
        break;
    case 329: /* ENCODEDVISIBILITY2 */
        {
        count(lex);
        return 0x1F0;
        }
        break;
    case 330: /* DEFORMATIONTRACKDEF2 */
        {
        count(lex);
        return 0x1F1;
        }
        break;
    case 331: /* ENDDEFORMATIONTRACKDEF2 */
        {
        count(lex);
        return 0x1F2;
        }
        break;
    case 332: /* SPRITEDEFPOLYHEDRON */
        {
        count(lex);
        return 0x1F3;
        }
        break;
    case 333: /* DAGCOLLISIONS */
        {
        count(lex);
        return 0x1F4;
        }
        break;
    case 334: /* TRANSPARENT */
        {
        count(lex);
        *(int*)value = 0;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 335: /* WIREFRAME */
        {
        count(lex);
        *(int*)value = 6;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 336: /* WIREFRAMEZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 2;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 337: /* WIREFRAMECONSTANT */
        {
        count(lex);
        *(int*)value = 0xA;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 338: /* WIREFRAMEAMBIENT */
        {
        count(lex);
        *(int*)value = 0x12;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 339: /* WIREFRAMESCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x16;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 340: /* SOLIDFILL */
        {
        count(lex);
        *(int*)value = 7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 341: /* SOLIDFILLZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 342: /* SOLIDFILLCONSTANT */
        {
        count(lex);
        *(int*)value = 0xB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 343: /* SOLIDFILLAMBIENT */
        {
        count(lex);
        *(int*)value = 0x13;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 344: /* SOLIDFILLSCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x17;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 345: /* SOLIDFILLGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x43;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 346: /* SOLIDFILLGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x63;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 347: /* SOLIDFILLCONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x4B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 348: /* SOLIDFILLCONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x6B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 349: /* SOLIDFILLAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x53;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 350: /* SOLIDFILLAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x73;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 351: /* SOLIDFILLSCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x57;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 352: /* SOLIDFILLSCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x77;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 353: /* TEXTURE1 */
        {
        count(lex);
        *(int*)value = 0x107;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 354: /* TEXTURE1ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 355: /* TEXTURE1CONSTANT */
        {
        count(lex);
        *(int*)value = 0x10B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 356: /* TEXTURE1AMBIENT */
        {
        count(lex);
        *(int*)value = 0x113;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 357: /* TEXTURE1SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x117;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 358: /* TEXTURE1GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x143;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 359: /* TEXTURE1GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x163;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 360: /* TEXTURE1CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x14B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 361: /* TEXTURE1CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x16B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 362: /* TEXTURE1AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x153;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 363: /* TEXTURE1AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x173;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 364: /* TEXTURE1SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x157;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 365: /* TEXTURE1SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x177;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 366: /* TRANSTEXTURE1 */
        {
        count(lex);
        *(int*)value = 0x187;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 367: /* TRANSTEXTURE1ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 0x183;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 368: /* TRANSTEXTURE1CONSTANT */
        {
        count(lex);
        *(int*)value = 0x18B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 369: /* TRANSTEXTURE1AMBIENT */
        {
        count(lex);
        *(int*)value = 0x193;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 370: /* TRANSTEXTURE1SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x197;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 371: /* TRANSTEXTURE1GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x1C3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 372: /* TRANSTEXTURE1GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x1E3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 373: /* TRANSTEXTURE1CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x1CB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 374: /* TRANSTEXTURE1CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x1EB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 375: /* TRANSTEXTURE1AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x1D3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 376: /* TRANSTEXTURE1AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x1F3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 377: /* TRANSTEXTURE1SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x1D7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 378: /* TRANSTEXTURE1SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x1F7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 379: /* TEXTURE2 */
        {
        count(lex);
        *(int*)value = 0x207;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 380: /* TEXTURE2ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 381: /* TEXTURE2CONSTANT */
        {
        count(lex);
        *(int*)value = 0x20B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 382: /* TEXTURE2AMBIENT */
        {
        count(lex);
        *(int*)value = 0x213;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 383: /* TEXTURE2SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x217;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 384: /* TEXTURE2GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x243;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 385: /* TEXTURE2GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x263;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 386: /* TEXTURE2CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x24B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 387: /* TEXTURE2CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x26B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 388: /* TEXTURE2AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x253;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 389: /* TEXTURE2AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x273;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 390: /* TEXTURE2SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x257;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 391: /* TEXTURE2SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x277;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 392: /* TRANSTEXTURE2 */
        {
        count(lex);
        *(int*)value = 0x287;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 393: /* TRANSTEXTURE2ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 0x283;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 394: /* TRANSTEXTURE2CONSTANT */
        {
        count(lex);
        *(int*)value = 0x28B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 395: /* TRANSTEXTURE2AMBIENT */
        {
        count(lex);
        *(int*)value = 0x293;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 396: /* TRANSTEXTURE2SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x297;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 397: /* TRANSTEXTURE2GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x2C3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 398: /* TRANSTEXTURE2GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x2E3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 399: /* TRANSTEXTURE2CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x2CB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 400: /* TRANSTEXTURE2CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x2EB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 401: /* TRANSTEXTURE2AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x2D3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 402: /* TRANSTEXTURE2AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x2F3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 403: /* TRANSTEXTURE2SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x2D7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 404: /* TRANSTEXTURE2SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x2F7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 405: /* TEXTURE3 */
        {
        count(lex);
        *(int*)value = 0x307;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 406: /* TEXTURE3ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 407: /* TEXTURE3CONSTANT */
        {
        count(lex);
        *(int*)value = 0x30B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 408: /* TEXTURE3AMBIENT */
        {
        count(lex);
        *(int*)value = 0x313;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 409: /* TEXTURE3SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x317;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 410: /* TEXTURE3GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x343;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 411: /* TEXTURE3GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x363;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 412: /* TEXTURE3CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x34B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 413: /* TEXTURE3CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x36B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 414: /* TEXTURE3AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x353;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 415: /* TEXTURE3AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x373;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 416: /* TEXTURE3SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x357;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 417: /* TEXTURE3SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x377;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 418: /* TEXTURE4 */
        {
        count(lex);
        *(int*)value = 0x407;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 419: /* TEXTURE4ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 420: /* TEXTURE4CONSTANT */
        {
        count(lex);
        *(int*)value = 0x40B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 421: /* TEXTURE4AMBIENT */
        {
        count(lex);
        *(int*)value = 0x413;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 422: /* TEXTURE4SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x417;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 423: /* TEXTURE4GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x443;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 424: /* TEXTURE4GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x463;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 425: /* TEXTURE4CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x44B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 426: /* TEXTURE4CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x46B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 427: /* TEXTURE4AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x453;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 428: /* TEXTURE4AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x473;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 429: /* TEXTURE4SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x457;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 430: /* TEXTURE4SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x477;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 431: /* TRANSTEXTURE4 */
        {
        count(lex);
        *(int*)value = 0x487;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 432: /* TRANSTEXTURE4ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 0x483;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 433: /* TRANSTEXTURE4CONSTANT */
        {
        count(lex);
        *(int*)value = 0x48B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 434: /* TRANSTEXTURE4AMBIENT */
        {
        count(lex);
        *(int*)value = 0x493;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 435: /* TRANSTEXTURE4SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x497;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 436: /* TRANSTEXTURE4GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x4C3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 437: /* TRANSTEXTURE4GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x4E3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 438: /* TRANSTEXTURE4CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x4CB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 439: /* TRANSTEXTURE4CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x4EB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 440: /* TRANSTEXTURE4AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x4D3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 441: /* TRANSTEXTURE4AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x4F3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 442: /* TRANSTEXTURE4SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x4D7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 443: /* TRANSTEXTURE4SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x4F7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 444: /* TEXTURE5 */
        {
        count(lex);
        *(int*)value = 0x507;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 445: /* TEXTURE5ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 446: /* TEXTURE5CONSTANT */
        {
        count(lex);
        *(int*)value = 0x50B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 447: /* TEXTURE5AMBIENT */
        {
        count(lex);
        *(int*)value = 0x513;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 448: /* TEXTURE5SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x517;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 449: /* TEXTURE5GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x543;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 450: /* TEXTURE5GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x563;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 451: /* TEXTURE5CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x54B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 452: /* TEXTURE5CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x56B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 453: /* TEXTURE5AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x553;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 454: /* TEXTURE5AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x573;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 455: /* TEXTURE5SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x557;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 456: /* TEXTURE5SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x577;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 457: /* TRANSTEXTURE5 */
        {
        count(lex);
        *(int*)value = 0x587;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 458: /* TRANSTEXTURE5ZEROINTENSITY */
        {
        count(lex);
        *(int*)value = 0x583;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 459: /* TRANSTEXTURE5CONSTANT */
        {
        count(lex);
        *(int*)value = 0x58B;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 460: /* TRANSTEXTURE5AMBIENT */
        {
        count(lex);
        *(int*)value = 0x593;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 461: /* TRANSTEXTURE5SCALEDAMBIENT */
        {
        count(lex);
        *(int*)value = 0x597;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 462: /* TRANSTEXTURE5GOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x5C3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 463: /* TRANSTEXTURE5GOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x5E3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 464: /* TRANSTEXTURE5CONSTANTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x5CB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 465: /* TRANSTEXTURE5CONSTANTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x5EB;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 466: /* TRANSTEXTURE5AMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x5D3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 467: /* TRANSTEXTURE5AMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x5F3;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 468: /* TRANSTEXTURE5SCALEDAMBIENTGOURAUD1 */
        {
        count(lex);
        *(int*)value = 0x5D7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 469: /* TRANSTEXTURE5SCALEDAMBIENTGOURAUD2 */
        {
        count(lex);
        *(int*)value = 0x5F7;
        lex->startState = 0;
        return 0x70;
        }
        break;
    case 470: /* USERDEFINED */
        {
        count(lex);
        *(int*)value = 0x80000000;
        lex->startState = 0;
        return 0x6E;
        }
        break;
    case 471: /* spaces and tabs (after RENDERMETHOD) */
        break;
    case 472: /* a new line (after RENDERMETHOD) */
        {
        lex->line++;
        }
        break;
    case 473: /* anything else (after RENDERMETHOD) */
        {
        _t3dParseError(parser, "ascii scanner: illegal character in file");
        return 1;
        }
        break;
    case 474: /* a name */
        {
        char* text;
        char* copy;
        char* result;

        count(lex);
        text = lex->text;
        copy = (char*)t3dAllocateMemory(strlen(text) + 1);
        if (!copy) {
            _t3dParseError(lex->parser, "out of memory");
            result = NULL;
        } else {
            strcpy(copy, text);
            result = copy;
        }
        *(char**)value = result;
        return *(char**)value ? 4 : 1;
        }
        break;
    case 475: /* a whole number */
        {
        count(lex);
        *(int*)value = atoi(yytext);
        return 10;
        }
        break;
    case 476: /* a number like 0E0 */
    case 477: /* a number like .0 */
    case 478: /* a number like 0. */
        {
        count(lex);
        *(float*)value = (float)atof(yytext);
        return 12;
        }
        break;
    case 479: /* a string */
        {
        count(lex);
        *(char**)value = _t3dLexAsciiGetNameValStr(lex);
        return *(char**)value ? 0x90 : 1;
        }
        break;
    case 480: /* spaces and tabs */
        break;
    case 481: /* a new line */
        {
        lex->line++;
        }
        break;
    case 482: /* anything else */
        {
        _t3dParseError(parser, "ascii scanner: illegal character in file");
        return 1;
        }
        break;
    case 483: /* spaces and tabs (after USERDATA) */
        break;
    case 484: /* the name, then the hex digits of USERDATA */
        {
        if (!lex->bUserDataNamed)
            lex->bUserDataNamed = 1;
        else {
            *(void**)value = _t3dLexAsciiGetUserData(parser, yytext);
            lex->bUserDataNamed = 0;
            lex->startState = 0;
            return *(void**)value ? 0x98 : 1;
        }
        }
        break;
    case 485: /* a string of USERDATA */
        {
        *(char**)value = _t3dLexAsciiGetNameValStr(lex);
        lex->bUserDataNamed = 0;
        lex->startState = 0;
        return *(char**)value ? 0x98 : 1;
        }
        break;
    }
    YY_SCANNER;
    i = lex->textLength;
    goto yy_again;
    }
}
