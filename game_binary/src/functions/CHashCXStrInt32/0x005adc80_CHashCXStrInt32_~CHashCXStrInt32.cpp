// CHashCXStrInt32::~CHashCXStrInt32 (0x005adc80) -- its bins' dtor (their Reset inline)
// (Mac, MMOBUGS EQClasses.h:2271 ~CHashCXStrInt32())
#include "CHashCXStrInt32.h"   // before the pragma: its inline CKeyCXStrValueInt32 dtor (fold 0x00402247) compiles /Os
#pragma optimize("t", on)

CHashCXStrInt32::~CHashCXStrInt32()   // 0x005adc80
{
}
#pragma optimize("", on)   // its out-of-line copies (0x00402193 ~ArrayClass2<CKeyCXStrValueInt32>: jmp Reset) compile /Os
