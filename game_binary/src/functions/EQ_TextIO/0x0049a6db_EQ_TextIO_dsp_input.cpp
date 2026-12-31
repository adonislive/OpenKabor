#include "EQMisc.h"

// 0x0049a6db EQ_TextIO_dsp_input
#include "EQ_TextIO.h"
void EQ_TextIO::dsp_input(char* a)   // 0x0049a6db (char*: Mac, PPC; was int)
{
    draw(a); // 0x0049a6e7
}
