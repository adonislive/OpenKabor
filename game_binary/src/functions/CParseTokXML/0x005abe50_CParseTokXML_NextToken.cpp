// CParseTokXML::NextToken (0x005abe50) -- reads the next token: its type, its text (and as an int / bool / float); entities in text
// and strings through GetEntityRef 0x005abd00
// (Mac ETokTypeXML NextToken(); MMOBUGS EQClasses.h:3651, commented out there)
#include <stdlib.h>  // atoi, atof (the real C runtime header)
#pragma optimize("t", on)

#include "CXStr.h"
#include "CParseTokXML.h"
extern "C" char strings_False[];   // 0x005fb6e8



ETokTypeXML CParseTokXML::NextToken()   // 0x005abe50
{
    char buffer[0x2000];
    char* p;
    int state;
    int numericFlags;
    char c;
    char trimFlag;

    p = buffer;
    trimFlag = 0;
    if (HasPushback) {
        HasPushback = 0;
        return (ETokTypeXML)TokenType;
    }
    state = 0;
    numericFlags = 0;
    TokenType = 0;

read:
    {
        char currentChar;
        if (PushbackChar != 0) {
            currentChar = PushbackChar;
            PushbackChar = 0;
        } else if (Position < BufferSize) {
            currentChar = Buffer[Position++];
        } else {
            currentChar = 0;
        }
        c = currentChar;
    }
    if (c == '\n') {
        Line++;
        c = ' ';
    } else if (c == '\r' || c == '\t') {
        c = ' ';
    }

    switch (state) {
    case 0:
        TokenText.BlankPreAllocate(0x1f); // 0x005770b0
        switch (c) {
        case '>':
            TokenType = 3;
            state = 0x16;
            break;
        case '"':
            TokenType = 0xb;
            state = 3;
            break;
        case '?':
            *p++ = c;
            state = 0x18;
            break;
        case '/':
            *p++ = c;
            state = 0x17;
            break;
        case '<':
            *p++ = c;
            state = 0xa;
            break;
        case '0':
            *p++ = c;
            numericFlags = 0;
            state = 2;
            break;
        case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            *p++ = c;
            numericFlags = 0;
            state = 2;
            break;
        case '=':
            *p++ = c;
            TokenType = 0xa;
            goto emit;
        case ':':
            *p++ = c;
            TokenType = 8;
            goto emit;
        case 0:
            goto emit_type11;
        case ' ':
            break;
        default:
            if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
                *p++ = c;
                state = 1;
            } else {
                goto append_type0_out;
            }
        }
        goto read;
    case 0xa:
        if (c == '/') { *p++ = c; TokenType = 2; goto emit; }
        if (c == '?') { *p++ = c; TokenType = 6; goto emit; }
        if (c != '!') { PushbackChar = c; TokenType = 1; goto emit; }
        *p++ = c;
        state = 0xb;
        goto read;
    case 0xb:
        if (c != '-') goto append_type0_out;
        *p++ = c;
        state = 0xc;
        goto read;
    case 0xc:
        if (c != '-') goto set_type0_out;
        TokenText.BlankPreAllocate(0x1f); // 0x005770b0
        p = buffer;
        state = 0xd;
        goto read;
    case 0xd:
        if (c == '-') { TokenType = 5; state = 0x14; goto read; }
        *p++ = c;
        goto read;
    case 0x14:
        if (c == '-') { state = 0x15; }
        else {
            *p = '-';
            p++;
            PushbackChar = c;
            state = 0xd;
        }
        goto read;
    case 0x15:
        TokenType = ((c != '>') - 1) & 5;
        goto emit;
    case 0x17:
        if (c == '>') { *p++ = c; TokenType = 4; goto emit; }
        goto set_type0_out;
    case 0x18:
        if (c == '>') { *p++ = c; TokenType = 7; goto emit; }
append_type0_out:
        *p++ = c;
set_type0_out:
        TokenType = 0;
        goto emit;
    case 0x16:
        if (c == 0) { PushbackChar = 0; TokenType = 3; trimFlag = 1; goto emit; }
        if (c == '&') {
            if (GetEntityRef(c)) { *p++ = c; goto read; }
            goto set_type0_out;
        }
        if (c == '<') { PushbackChar = '<'; TokenType = 3; trimFlag = 1; goto emit; }
        goto append_loop;
    case 3:
        if (c == '"') { TokenType = 0xb; goto emit; }
        if (c == 0) {
emit_type11:
            TokenType = 0x11;
            goto emit;
        }
        if (c != '&') { *p++ = c; goto read; }
        if (GetEntityRef(c)) { *p++ = c; goto read; }
        goto set_type0_out;
    case 1:
        switch (c) {
        case '\t': case '\n': case '(': case ')': case '*': case '+':
        case ',': case '-': case '/': case ':': case ';': case '<':
        case '=': case '>': case '[': case ']': case '{': case '}':
            PushbackChar = c;
            /* fall through */
        case 0: case ' ': {
            CXStr* s = &TokenText;
            TokenType = 9;
            *p = 0;
            s->operator=(buffer); // 0x00576190
            if (s->operator==((unsigned char*)("ON")) || s->operator==((unsigned char*)("TRUE")) || s->operator==((unsigned char*)("true"))) {   // 0x00600ae0; 0x00603d60; 0x005fb6d0
                TokenType = 0xc;
                TokenBool = 1;
            } else if (s->operator==((unsigned char*)("OFF")) || s->operator==((unsigned char*)("FALSE")) || s->operator==((unsigned char*)(strings_False))) {   // 0x005fb6e8; 0x00600adc; 0x00603da4
                TokenType = 0xc;
                TokenBool = 0;
            }
            goto emit;
        }
        default:
            *p++ = c;
            goto read;
        }
    case 2:
        switch (c) {
        case '+': case '-': case '.': case 'E': case 'e':
            numericFlags++;
            /* fall through */
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            *p++ = c;
            goto read;
        default:
            PushbackChar = c;
            TokenType = (numericFlags <= 0) + 0xd;
            *p = 0;
            TokenText = buffer; // 0x00576190
            {
                double dval;
                if (TokenType == 0xd) {
                    dval = atof(TokenText.operator char*());  // 0x005c92a0; 0x00577e80
                } else {
                    int v = atoi(TokenText.operator char*());  // 0x005c67f6; 0x00577e80
                    TokenInt = v;
                    dval = v;
                }
                TokenFloat = (float)dval;
            }
            goto emit;
        }
        break;
    default:
        if (state == 99) goto emit;
        goto read;
    }
    goto read;

append_loop:
    *p++ = c;
    goto read;

emit:
    *p = 0;
    TokenText = buffer; // 0x00576190
    if (trimFlag) {
        TokenText.Strip(0x20);
    }
    return (ETokTypeXML)TokenType;
}
