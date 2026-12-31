#include "CFacePick.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPlayer.h"
class EQPlayer;
#include "CDisplay.h"




#pragma optimize("y", off)
void CFacePick::CycleThroughFHEB(int direction, int wrap)   // 0x0041a8d0
{
    struct { char b0; char found; unsigned char retry; char min_val; } pk;
    char &found = pk.found;
    unsigned char &retry = pk.retry;
    char &min_val = pk.min_val;
    found = 0;
    min_val = 0;
    char original_mode = (char)Mode;
    char max_val = 0x1d;
    char* sel;   // the selection being cycled; every `sel = (char*)&X` below reads the unsigned char field as a signed char on purpose (measured: unsigned char* sel changes the code)
    int result;
    int cur_val;
    char face_val;

    switch ((unsigned char)original_mode) {
    case 1:
        if (wrap != 0) {
            if (g_pSelf->Race != RACE_BARBARIAN) return;
            min_val = 0;
            max_val = 8;
            sel = (char*)&BaseFace;
            break;
        }
        sel = (char*)&FaceSel;
        FaceSel = (char)g_pSelf->GetBaseFaceNbr( // 0x005203e6
            FaceSel, 0);
        min_val = 0;
        max_val = 7;
        break;

    case 2:
        if (!g_pSelf->HasAttachedHair()) return; // 0x0052049a
        if (g_pSelf->Race == RACE_ERUDITE) {
            if (wrap != 0) return;
            min_val = 0;
            original_mode = 1;
            wrap = 1;
            max_val = (g_pSelf->Gender == GENDER_MALE) ? 5 : 8;
        set_baseFace:
            sel = (char*)&BaseFace;
            break;
        }
        if (wrap != 0) {
            max_val = 0x17;
            sel = (char*)&HairColorSel;
        } else {
            result = g_pSelf->CanBeBald(); // 0x00520929
            max_val = (char)(result + 2);
            sel = (char*)&HairStyleSel;
        }
        break;

    case 3:
        if (wrap != 0) return;
        sel = (char*)&EyeColor2Sel;
        min_val = 1;
        max_val = 0x14;
        break;

    case 4:
    {
        char beard = g_pSelf->HasAttachedBeard(); // 0x00520436
        if (beard == 2) {
            if (wrap != 0) goto do_beardColor;
            min_val = 0;
            original_mode = 1;
            wrap = 1;
            max_val = (g_pSelf->Race == RACE_DWARF) ? 1 : 3;
            goto set_baseFace;
        }
        if (beard == 0) return;
        if (wrap != 0) goto do_beardColor;
        sel = (char*)&BeardStyleSel;
        break;
    do_beardColor:
        max_val = 0x17;
        sel = (char*)&BeardColorSel;
        break;
    }

    default:
        return;
    }

    retry = 0;
    if (direction == 0) {
        if (*sel == min_val)
            *sel = max_val;
        else
            (*sel)--;

        cur_val = (unsigned char)*sel;
        int min_int = (unsigned char)min_val;

        while (cur_val >= min_int) {
            {
                int max_int = (unsigned char)max_val;
                if (cur_val > max_int)
                    cur_val = max_int;

                if (wrap != 0) {
                    result = ((g_pDisplay)->*(int (CDisplay::*)(int, char, char))&CDisplay::SetFHEB_Color)(   // 0x004a0015 (re-typed: the caller's int / char / char arguments kept)
                        (int)g_pSelf, cur_val, original_mode);
                } else {
                    if (original_mode == 1 && BaseFace > 0) {
                        face_val = (char)(BaseFace * 10 + (char)cur_val);
                    } else {
                        face_val = (char)cur_val;
                    }
                    result = g_pDisplay->SetFHEB( (EQPlayer*)(// 0x0049f915
                        (int)g_pSelf), face_val, original_mode);
                }

                if (result != 0) { found = 1; goto store_result; }
                if (cur_val == min_int) break;
                cur_val--;
            }
        }
    } else {
        (*sel)++;
        if ((unsigned char)*sel > (unsigned char)max_val)
            *sel = min_val;

        cur_val = (unsigned char)*sel;
        int max_int = (unsigned char)max_val;

        while (cur_val <= max_int) {
            {
                if (wrap != 0) {
                    result = ((g_pDisplay)->*(int (CDisplay::*)(int, char, char))&CDisplay::SetFHEB_Color)(   // 0x004a0015 (re-typed: the caller's int / char / char arguments kept)
                        (int)g_pSelf, cur_val, original_mode);
                    if (result != 0) { found = 1; goto store_result; }
                } else {
                    if (original_mode == 1 && BaseFace > 0) {
                        face_val = (char)(BaseFace * 10 + (char)cur_val);
                    } else {
                        face_val = (char)cur_val;
                    }
                    result = g_pDisplay->SetFHEB( (EQPlayer*)(// 0x0049f915
                        (int)g_pSelf), face_val, original_mode);
                    if (result != 0) { found = 1; goto store_result; }
                    if (cur_val == max_int) {
                        if (original_mode == 3) {
                            goto wrap_to_min;
                        } else if (original_mode == 2) {
                            if (g_pSelf->CanBeBald() != 0) // 0x00520929
                                goto loop_continue;
                        } else if (original_mode == 4) {
                            if (g_pSelf->Race != RACE_DWARF)
                                goto loop_continue;
                            if (g_pSelf->Gender != GENDER_MALE)
                                goto loop_continue;
                        } else {
                            goto loop_continue;
                        }
                    wrap_to_min:
                        cur_val = (unsigned char)min_val - 1;
                        retry++;
                    }
                }
            loop_continue:
                if (retry > 1) goto store_result;
                cur_val++;
            }
        }
    }

store_result:
    *sel = (char)cur_val;

    if (original_mode == 3) {
        EyeColor1Sel = EyeColor2Sel;
        return;
    }
    if (original_mode == 1 && wrap != 0) {
        if (found) return;
        *sel = 0;
        return;
    }
    if (found == 1) {
        if (original_mode == 2) {
            ((g_pDisplay)->*(int (CDisplay::*)(int, char, char))&CDisplay::SetFHEB_Color)(   // 0x004a0015 (re-typed: the caller's int / char / char arguments kept)
                (int)g_pSelf, HairColorSel, 2);
        } else if (original_mode == 4) {
            ((g_pDisplay)->*(int (CDisplay::*)(int, char, char))&CDisplay::SetFHEB_Color)(   // 0x004a0015 (re-typed: the caller's int / char / char arguments kept)
                (int)g_pSelf, BeardColorSel, 4);
        }
    } else {
        if (original_mode == 2) {
            if (g_pSelf->CanBeBald() != 1) return; // 0x00520929
        } else if (original_mode == 4) {
            if (g_pSelf->Race == RACE_DWARF) return;
        } else {
            return;
        }
        *sel = (char)0xFF;
    }
}
#pragma optimize("y", on)
