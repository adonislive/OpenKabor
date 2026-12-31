/* 0x100710f0 CXStr::Assure: gives the string room for `length` characters (in UTF-8: bytes), the 0 at the end counted, and a record of its
   own when others share it. The text stays and is changed to the encoding. Without memory the string is empty afterwards.
   The DLL's own mistakes: it tells Utf8ToUnicode the room in bytes, not in characters, so with a `length` shorter than the text it could write
   behind its memory. And UnicodeToUtf8 0x10071a40 wants one byte more than the room worked out here: a text that fills its new record to the last
   byte would come out empty. Nothing in the DLL calls it like that: it never changes a text to UTF-8 that it still needs. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "CXStrLock.h"

inline int CXStr::LenUnicodeToUtf8(const wchar_t* from)
{
    int length = 0;

    while (*from != 0) {
        if (*from < 0x80)
            length++;
        else if (*from < 0x800)
            length += 2;
        else
            length += 3;
        from++;
    }
    return length;
}

void CXStr::Assure(long length, EStringEncoding encoding)
{
    int size = (encoding == StringEncodingUnicode) ? length * 2 : length;

    if (rep == 0) {
        CMutexLockCounted lock(&gCXStrAccess);   /* 0x10646560 */
        rep = AllocRepNoLock(size, encoding);
    } else if (rep->refcount > 1 || rep->encoding != encoding || rep->alloc < size) {
        CMutexLockCounted lock(&gCXStrAccess);   /* 0x10646560 */
        if (size < rep->alloc)
            size = rep->alloc;
        if (rep->encoding == StringEncodingUnicode && encoding == StringEncodingUtf8) {
            int need = LenUnicodeToUtf8(rep->unicode) + 1;
            if (size < need)
                size = need;
        }
        CStrRep* made = AllocRepNoLock(size, encoding);
        if (made) {
            if (made->encoding == StringEncodingUtf8) {
                if (rep->encoding == StringEncodingUtf8) {
                    memcpy(made->utf8, rep->utf8, rep->length + 1);
                    made->length = rep->length;
                } else if (rep->encoding == StringEncodingUnicode) {
                    int written = UnicodeToUtf8(rep->unicode, made->utf8, made->alloc);
                    if (written < 0) {
                        made->unicode[0] = 0;
                        made->length = 0;
                    } else
                        made->length = written;
                }
            } else if (made->encoding == StringEncodingUnicode) {
                if (rep->encoding == StringEncodingUnicode) {
                    memcpy(made->unicode, rep->unicode, rep->length * 2 + 2);
                    made->length = rep->length;
                } else if (rep->encoding == StringEncodingUtf8) {
                    int written = Utf8ToUnicode(rep->utf8, made->unicode, made->alloc);
                    if (written < 0) {
                        made->unicode[0] = 0;
                        made->length = 0;
                    } else
                        made->length = written;
                }
            }
        }
        FreeRepNoLock(rep);
        rep = made;
    }
}
