#include "EQ_PC.h"
#include "CTrackingWnd.h"
// 0x004f9b3b /trackfilter
// TWO NESTED while(1) LOOPS, ONE BUILD PER LOOP EXIT.
// Measured this session: the ONLY construct that keeps a multi-predecessor block at L instead of
// letting the layout pass sink it to the last-laid feeder (G) is being a while(1) LOOP-EXIT block
// (t115 -- 336b + sprintf + print + newui dispatch all land at L, and the shrink-wrap survives).
// Source pinning does not do it (t194), goto-into-clause does not (t191), duplicating the build
// alone does not (t192), duplicating the set-arm tail does not (t197) -- all of those normalise to
// the same 824 output with both builds at G.
// So: give 336c its own loop exit. INNER while(1) exit = the 336b build (reached by the CLEAR arms'
// `break`, which sit on the test's fall-through path -- the glue condition). OUTER while(1) exit =
// the 336c build (reached by the SET arms via one `goto SET_ARM;` stub that breaks the outer loop).
// The SET stub sits immediately after the inner exit, so the outer exit should land immediately
// after the 336b build -- i.e. 336b at +0x191, 336c at +0x1ab, which is the original.
// Everything else is t115 verbatim: ONE dispatch, plain if/else, no function-scope goto labels.
extern "C" unsigned char g_0x008092d8;   // is_new_ui

extern "C" int   __cdecl UTF8_stricmp(const char*, const char*);  // 0x00555d15; UTF8_stricmp
extern "C" char* __cdecl strcpy(char*, const char*);  // 0x005c63c0 _strcpy (the library_names.h prototype)

#include "StringTable.h"
#include "EQ_Main.h"
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

#define TOGGLE(BIT, ID) \
    filter_name = g_pStringTable->getString(ID, (bool*)(zero)); /* 0x007f9490; 0x00550efe */ \
    strcpy(filter_name_buffer, filter_name); /* 0x005c63c0 */ \
    if (g_TrackFilter & BIT) { \
        g_TrackFilter &= ~BIT; \
        break; \
    } \
    g_TrackFilter |= BIT; \
    goto SET_ARM;

void __cdecl do_trackfilter(EQPlayer* unused_param, char* filter_command)   // 0x004f9b3b
{
    int zero = 0;
    char message_buffer[1024];
    char filter_name_buffer[128];
    char* chat_msg;
    char* filter_name;

    if (g_pCharInfo == (EQ_PC*)zero) {
        return;
    }
    if ((char)g_pCharInfo->Class == CLASS_RANGER) {
        while (1) {
            while (1) {
                if ((*filter_command == 'G') || (*filter_command == 'g')) goto G_handler;
                if (UTF8_stricmp(filter_command, g_pStringTable->getString(STR_GREEN, (bool*)(zero))) == 0) goto G_handler; // 0x00555d15; 0x007f9490; 0x00550efe
                if ((*filter_command == 'B') || (*filter_command == 'b')) goto B_handler;
                if (UTF8_stricmp(filter_command, g_pStringTable->getString(STR_BLUE, (bool*)(zero))) == 0) goto B_handler; // 0x00555d15; 0x007f9490; 0x00550efe
                if ((*filter_command == 'W') || (*filter_command == 'w')) goto W_handler;
                if (UTF8_stricmp(filter_command, g_pStringTable->getString(STR_WHITE, (bool*)(zero))) == 0) goto W_handler; // 0x00555d15; 0x007f9490; 0x00550efe
                if ((*filter_command == 'Y') || (*filter_command == 'y')) goto Y_handler;
                if (UTF8_stricmp(filter_command, g_pStringTable->getString(STR_YELLOW, (bool*)(zero))) == 0) goto Y_handler; // 0x00555d15; 0x007f9490; 0x00550efe
                if ((*filter_command == 'R') || (*filter_command == 'r')) goto R_handler;
                if (UTF8_stricmp(filter_command, g_pStringTable->getString(STR_RED, (bool*)(zero))) == 0) goto R_handler; // 0x00555d15; 0x007f9490; 0x00550efe
                if ((*filter_command == 'L') || (*filter_command == 'l')) goto L_handler;
                if (UTF8_stricmp(filter_command, g_pStringTable->getString(STR_LBLUE, (bool*)(zero))) == 0) goto L_handler; // 0x00555d15; 0x007f9490; 0x00550efe

                chat_msg = g_pStringTable->getString(STR_FORMAT_TRACKFILTER_RED_YELLOW_WHITE_BLUE, (bool*)(zero)); // 0x007f9490; 0x00550efe
                goto LAB_print;

            G_handler:
                TOGGLE(0x1, 0x3364)
            B_handler:
                TOGGLE(0x2, 0x3365)
            W_handler:
                TOGGLE(0x4, 0x3366)
            Y_handler:
                TOGGLE(0x8, 0x3368)
            R_handler:
                TOGGLE(0x10, 0x3367)
            L_handler:
                TOGGLE(0x20, 0x3369)
            }
            build_token_string_PARAM((char*)(message_buffer), (int)(STR_YOU_WILL_SEE_NPCS_WHEN_TRACKING), (char*)(filter_name_buffer), 0, 0, 0, 0, 0, 0, 0, 0);
            chat_msg = message_buffer;
            goto LAB_print;
        SET_ARM:
            break;
        }
        build_token_string_PARAM((char*)(message_buffer), (int)(STR_YOU_WILL_NOT_SEE_NPCS_WHEN), (char*)(filter_name_buffer), 0, 0, 0, 0, 0, 0, 0, 0);
        chat_msg = message_buffer;
LAB_print:
        g_pEverQuest->dsp_chat(chat_msg); // 0x005380fd
        if (g_bNewUI != zero) {
            g_pTrackingWnd->DoTrackFilter(1); // 0x00438d53
        }
        else {
            g_pEQMain->DoTrackFilter(); // 0x00485464
        }
    }
    else {
        chat_msg = g_pStringTable->getString(STR_ONLY_AVAILABLE_TO_RANGERS, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(chat_msg); // 0x005380fd
    }
}
