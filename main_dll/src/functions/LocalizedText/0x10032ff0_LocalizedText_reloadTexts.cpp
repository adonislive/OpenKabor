#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LocalizedText.h"
#include "Language.h"
#include "ConfigFile.h"

// 0x10032ff0 -- reads the texts again after the language was changed, in the same way as the constructor (0x10031b20); the pointers in strings stay
// valid. When the file is missing the program ends. Mistake of the DLL: with more than 0x200 texts in the file each further one is written past the end
// of texts, onto pcDelay
void LocalizedText::reloadTexts()
{
    count = 0;
    memset(texts, 0, sizeof(texts));
    bool done = false;
    getConfigFileReader(true, "eqfecfg.cfg")->language = getConfigFileReader(true, "eqfecfg.cfg")->getConfigValue("[LANGUAGE]");
    if (getConfigFileReader(true, "eqfecfg.cfg")->language == -1) {
        getConfigFileReader(true, "eqfecfg.cfg")->language = LANGUAGE_ENGLISH;
        getConfigFileReader(true, "eqfecfg.cfg")->updateConfigValue("[LANGUAGE]", getConfigFileReader(true, "eqfecfg.cfg")->language);
    }
    FILE *file = fopen(getLocalizedFileName("eqtext.txt"), "r");
    if (file == 0)
        exit(-1);
    while (!done || !feof(file)) {   // done makes no difference to the texts; without it the bytes differ
        char character;
        while ((character = fgetc(file)) != '"' && !feof(file))
            ;
        if (character == '"') {
            int length = 0;
            while ((character = fgetc(file)) != '"' && !feof(file)) {
                if (length < 0x3fe) {
                    if (character == '\\') {
                        character = fgetc(file);
                        switch (character) {   // the DLL has code for \\, \?, \' and \" too, though they stay as they are
                        case 'n':
                            character = '\n';
                            break;
                        case '\\':
                            character = '\\';
                            break;
                        case 't':
                            character = '\t';
                            break;
                        case 'v':
                            character = '\v';
                            break;
                        case 'b':
                            character = '\b';
                            break;
                        case 'r':
                            character = '\r';
                            break;
                        case 'f':
                            character = '\f';
                            break;
                        case 'a':
                            character = '\a';
                            break;
                        case '?':
                            character = '\?';
                            break;
                        case '\'':
                            character = '\'';
                            break;
                        case '"':
                            character = '"';
                            break;
                        case '0':
                            character = '\0';
                            break;
                        }
                    }
                    texts[count][length++] = character;
                } else {
                    done = true;
                }
            }
            if (character == '"') {
                if (count < 0x200)
                    count++;
            } else {
                done = true;
            }
        } else {
            done = true;
        }
    }
    fclose(file);
    convertTextBufferToWideStrings();
}
