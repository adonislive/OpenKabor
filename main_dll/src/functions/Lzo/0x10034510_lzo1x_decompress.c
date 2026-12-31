#include "Lzo.h"

/* minilzo's copyright text, which in the mini version is only LZO_VERSION_STRING; only lzo_copyright() reads it. The linker drops
   that function, the text stays in .rdata (0x10051514: "1.07" and its padding). */
static const unsigned char __lzo_copyright[] = "1.07";

const unsigned char * __cdecl lzo_copyright(void)
{
    return __lzo_copyright;
}

// 0x10034510 lzo1x_decompress (the library's name) -- unpacks in_len bytes; out_len gets the unpacked size. Returns LZO_E_OK, or a number below 0
// when it didn't stop exactly at the end of in. Neither buffer's size is checked on the way, and wrkmem isn't used.
int __cdecl lzo1x_decompress(const unsigned char *in, unsigned int in_len, unsigned char *out, unsigned int *out_len, void *wrkmem)
{
    register unsigned char *op;
    register const unsigned char *ip;
    register unsigned int t;
    register const unsigned char *m_pos;
    const unsigned char * const ip_end = in + in_len;

    *out_len = 0;

    op = out;
    ip = in;

    if (*ip > 17) {
        t = *ip++ - 17;
        if (t < 4)
            goto match_next;
        do *op++ = *ip++; while (--t > 0);
        goto first_literal_run;
    }

    while (1) {
        t = *ip++;
        if (t >= 16)
            goto match;
        /* a literal run */
        if (t == 0) {
            while (*ip == 0) {
                t += 255;
                ip++;
            }
            t += 15 + *ip++;
        }
        /* copy literals */
        *(unsigned int *)op = *(const unsigned int *)ip;
        op += 4; ip += 4;
        if (--t > 0) {
            if (t >= 4) {
                do {
                    *(unsigned int *)op = *(const unsigned int *)ip;
                    op += 4; ip += 4; t -= 4;
                } while (t >= 4);
                if (t > 0) do *op++ = *ip++; while (--t > 0);
            }
            else
                do *op++ = *ip++; while (--t > 0);
        }

first_literal_run:
        t = *ip++;
        if (t >= 16)
            goto match;
        m_pos = op - 0x0801;
        m_pos -= t >> 2;
        m_pos -= *ip++ << 2;
        *op++ = *m_pos++; *op++ = *m_pos++; *op++ = *m_pos;
        goto match_done;

        /* handle matches */
        while (1) {
match:
            if (t >= 64) {              /* a M2 match */
                m_pos = op - 1;
                m_pos -= (t >> 2) & 7;
                m_pos -= *ip++ << 3;
                t = (t >> 5) - 1;
                goto copy_match;
            }
            else if (t >= 32) {         /* a M3 match */
                t &= 31;
                if (t == 0) {
                    while (*ip == 0) {
                        t += 255;
                        ip++;
                    }
                    t += 31 + *ip++;
                }
                m_pos = op - 1;
                m_pos -= (*(const unsigned short *)ip) >> 2;
                ip += 2;
            }
            else if (t >= 16) {         /* a M4 match */
                m_pos = op;
                m_pos -= (t & 8) << 11;
                t &= 7;
                if (t == 0) {
                    while (*ip == 0) {
                        t += 255;
                        ip++;
                    }
                    t += 7 + *ip++;
                }
                m_pos -= (*(const unsigned short *)ip) >> 2;
                ip += 2;
                if (m_pos == op)
                    goto eof_found;
                m_pos -= 0x4000;
            }
            else {                      /* a M1 match */
                m_pos = op - 1;
                m_pos -= t >> 2;
                m_pos -= *ip++ << 2;
                *op++ = *m_pos++; *op++ = *m_pos;
                goto match_done;
            }

            /* copy match */
            if (t >= 2 * 4 - (3 - 1) && (op - m_pos) >= 4) {
                *(unsigned int *)op = *(const unsigned int *)m_pos;
                op += 4; m_pos += 4; t -= 4 - (3 - 1);
                do {
                    *(unsigned int *)op = *(const unsigned int *)m_pos;
                    op += 4; m_pos += 4; t -= 4;
                } while (t >= 4);
                if (t > 0) do *op++ = *m_pos++; while (--t > 0);
            }
            else {
copy_match:
                *op++ = *m_pos++; *op++ = *m_pos++;
                do *op++ = *m_pos++; while (--t > 0);
            }

match_done:
            t = ip[-2] & 3;
            if (t == 0)
                break;

            /* copy literals */
match_next:
            do *op++ = *ip++; while (--t > 0);
            t = *ip++;
        }
    }

eof_found:
    *out_len = op - out;
    return (ip == ip_end ? LZO_E_OK :
           (ip < ip_end  ? LZO_E_INPUT_NOT_CONSUMED : LZO_E_INPUT_OVERRUN));
}
