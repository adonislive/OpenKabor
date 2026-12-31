#include <stdlib.h>
#define REGISTERENTRY_THROW throw()   // the DLL has no exception frame in this function
#include "ItemList.h"
#include "Registration.h"

// 0x100316b0 -- reads the entries of s989reg.txt. Returns 1, or 0 when that fails. An entry whose number isn't over 1 has only its text
int RegStrings::loadEntries()
{
    int size = 0;
    wchar_t *text = 0;
    if (!readTextFile(&text, &size))
        return 0;
    if (size == 0)
        return 0;
    wchar_t *at = text;
    count = parseIntegerFromBuffer(&at);
    entries = (RegisterEntry **)malloc(count * sizeof(RegisterEntry *));
    if (entries == 0)
        return 0;
    for (int i = 0; i < count; i++) {
        wchar_t *name = extractNextLine(&at);
        int itemCount = parseIntegerFromBuffer(&at);
        entries[i] = new RegisterEntry(name, itemCount);
        if (itemCount > 1) {
            for (int j = 0; j < itemCount; j++)
                entries[i]->addItemToList(extractNextLine(&at));
        }
    }
    free(text);
    return 1;
}
