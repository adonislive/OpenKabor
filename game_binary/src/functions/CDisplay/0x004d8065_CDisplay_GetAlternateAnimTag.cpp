#include <string.h>  // _strnicmp, strcpy (the real C runtime header)
// 0x004d8065 CDisplay_GetAlternateAnimTag
// Mac (__ZN8CDisplay19GetAlternateAnimTagEPcS0_h) and PPC (GetAlternateAnimTag__8CDisplayFPcPcUc) name it; ours was
// mapCharacterPrefixToRaceCode (its old note: [EQ] __stdcall RET 0xc). It copies a model tag and maps some ("ERO", "SIR",
// "HAG", "ABH", ...) to the tag whose animations they share.
// faithful transcription of Ghidra decompile; result-byte funnel via char result.



#include "CDisplay.h"
// 0x004d8065
char CDisplay::GetAlternateAnimTag(char* sourcePrefixPtr, char* destParam, unsigned char isTunicEnabled)
{
    char* destCodePtr = destParam;
    char result = 0;

    strcpy(destCodePtr, sourcePrefixPtr);  // 0x005c63c0
    if (((((_strnicmp(sourcePrefixPtr, "ERO", 3)) == 0) ||  // 0x005d6660; 0x006091dc
         (_strnicmp(sourcePrefixPtr, "SIR", 3) == 0)) ||  // 0x005d6660; 0x006091d8
        (_strnicmp(sourcePrefixPtr, "HAG", 3) == 0)) ||  // 0x005d6660; 0x006091d4
       (_strnicmp(sourcePrefixPtr, "ABH", 3) == 0)) {  // 0x005d6660; 0x006091d0
        destCodePtr[0] = 'E';
        destCodePtr[1] = 'L';
LAB_004d8c99:
        destCodePtr[2] = 'F';
        goto LAB_set1;
    }
    if (((_strnicmp(sourcePrefixPtr, "BRI", 3)) == 0) || (_strnicmp(sourcePrefixPtr, "COK", 3) == 0)) {  // 0x005d6660; 0x006091cc; 0x006091c8
        destCodePtr[0] = 'D';
        destCodePtr[1] = 'W';
        destCodePtr[2] = 'M';
        goto LAB_set1;
    }
    {
        if ((((_strnicmp(sourcePrefixPtr, "DR2", 3)) == 0) || (_strnicmp(sourcePrefixPtr, "CCD", 3) == 0))  // 0x005d6660; 0x006091c4; 0x006091c0
           || ((_strnicmp(sourcePrefixPtr, "BWD", 3) == 0 ||  // 0x005d6660; 0x006091bc
               (_strnicmp(sourcePrefixPtr, "PRI", 3) == 0)))) {  // 0x005d6660; 0x00600ba4
            destCodePtr[0] = 'T';
LAB_004d8c7c:
            destCodePtr[1] = 'R';
            destCodePtr[2] = 'K';
            goto done;
        }
        if (_strnicmp(sourcePrefixPtr, "DA", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x006091b8
        if (_strnicmp(sourcePrefixPtr, "HI", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x006091b4
        if (_strnicmp(sourcePrefixPtr, "HA", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x006091b0
        if (_strnicmp(sourcePrefixPtr, "HH", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x006091ac
        if (_strnicmp(sourcePrefixPtr, "QC", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x006091a8
        if (_strnicmp(sourcePrefixPtr, "NG", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x006091a4
        if (_strnicmp(sourcePrefixPtr, "FP", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x006091a0
        if (_strnicmp(sourcePrefixPtr, "EG", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x0060919c
        if (_strnicmp(sourcePrefixPtr, "BR", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x00609198
        if (_strnicmp(sourcePrefixPtr, "HL", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x00609194
        if (_strnicmp(sourcePrefixPtr, "ZO", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x00609190
        if (_strnicmp(sourcePrefixPtr, "FEM", 3) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x0060918c
        if (_strnicmp(sourcePrefixPtr, "FEF", 3) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x00609188
        if (_strnicmp(sourcePrefixPtr, "IV", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x00609184
        if (_strnicmp(sourcePrefixPtr, "GHM", 3) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x00609180
        if (_strnicmp(sourcePrefixPtr, "GHF", 3) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x0060917c
        if (_strnicmp(sourcePrefixPtr, "GF", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x00609178
        if (_strnicmp(sourcePrefixPtr, "GE", 2) == 0) { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }  // 0x005d6660; 0x00609174
        if ((_strnicmp(sourcePrefixPtr, "HU", 2) == 0) ||  // 0x005d6660; 0x00609170
            (_strnicmp(sourcePrefixPtr, "ER", 2) == 0)) {  // 0x005d6660; 0x0060916c
            if (isTunicEnabled) {
                destCodePtr[0] = 'H';
                destCodePtr[1] = 'U';
                goto LAB_set1;
            }
            { destCodePtr[0] = 'E'; destCodePtr[1] = 'L'; goto LAB_set1; }
        }
        if (_strnicmp(sourcePrefixPtr, "BA", 2) == 0) {  // 0x005d6660; 0x00609168
            if (isTunicEnabled) goto done;
LAB_8353:
            destCodePtr[0] = 'E';
            destCodePtr[1] = 'L';
            if (destCodePtr[2] != 0) {
                result = 1;
                goto done;
            }
            goto LAB_set1;
        }
                    if (((((_strnicmp(sourcePrefixPtr, "GNM", 3)) == 0) ||  // 0x005d6660; 0x00609164
                         (_strnicmp(sourcePrefixPtr, "GNF", 3) == 0)) ||  // 0x005d6660; 0x00609160
                        (_strnicmp(sourcePrefixPtr, "CLM", 3) == 0)) ||  // 0x005d6660; 0x0060915c
                       (((((_strnicmp(sourcePrefixPtr, "CLF", 3) == 0  // 0x005d6660; 0x00609158
                           || (_strnicmp(sourcePrefixPtr, "HO", 2) == 0)) ||  // 0x005d6660; 0x00609154
                          ((_strnicmp(sourcePrefixPtr, "RIM", 3) == 0 ||  // 0x005d6660; 0x00609150
                           ((_strnicmp(sourcePrefixPtr, "RIF", 3) == 0 ||  // 0x005d6660; 0x0060914c
                            (_strnicmp(sourcePrefixPtr, "KAM", 3) == 0)))))) ||  // 0x005d6660; 0x00609148
                         (_strnicmp(sourcePrefixPtr, "KAF", 3) == 0)) ||  // 0x005d6660; 0x00609144
                        ((((_strnicmp(sourcePrefixPtr, "KA", 2) == 0 ||  // 0x005d6660; 0x00609140
                           (_strnicmp(sourcePrefixPtr, "GD", 2) == 0)) ||  // 0x005d6660; 0x0060913c
                          (_strnicmp(sourcePrefixPtr, "COM", 3) == 0)) ||  // 0x005d6660; 0x00609138
                         (_strnicmp(sourcePrefixPtr, "COF", 3) == 0)))))) {  // 0x005d6660; 0x00609134
                        destCodePtr[0] = 'D';
                        destCodePtr[1] = 'W';
                        goto LAB_set1;
                    }
                    if (((((_strnicmp(sourcePrefixPtr, "TRM", 3)) == 0) ||  // 0x005d6660; 0x00609130
                         (_strnicmp(sourcePrefixPtr, "OG", 2) == 0)) ||  // 0x005d6660; 0x0060912c
                        ((_strnicmp(sourcePrefixPtr, "TRF", 3) == 0 ||  // 0x005d6660; 0x00609128
                         ((_strnicmp(sourcePrefixPtr, "GRM", 3) == 0 ||  // 0x005d6660; 0x00609124
                          (_strnicmp(sourcePrefixPtr, "GRF", 3) == 0)))))) ||  // 0x005d6660; 0x00609120
                       ((_strnicmp(sourcePrefixPtr, "OKM", 3) == 0 ||  // 0x005d6660; 0x0060911c
                        (_strnicmp(sourcePrefixPtr, "OKF", 3) == 0)))) {  // 0x005d6660; 0x00609118
                        destCodePtr[0] = 'O';
                        destCodePtr[1] = 'G';
                        { destCodePtr[2] = 'F'; goto LAB_set1; }
                    }
                    if (_strnicmp(sourcePrefixPtr, "BGM", 3) == 0) goto LAB_004d8580;  // 0x005d6660; 0x00609114
                    if (_strnicmp(sourcePrefixPtr, "TRI", 3) == 0) goto LAB_004d8580;  // 0x005d6660; 0x00609110
                    if (_strnicmp(sourcePrefixPtr, "ENA", 3) == 0) goto LAB_004d8580;  // 0x005d6660; 0x0060910c
                    if (_strnicmp(sourcePrefixPtr, "SKE", 3) == 0) {  // 0x005d6660; 0x00609108
                        if (isTunicEnabled == 0) {
LAB_004d8580:
                            destCodePtr[0] = 'E';
                            destCodePtr[1] = 'L';
                            destCodePtr[2] = 'M';
                            goto LAB_set1b;
                        }
                        destCodePtr[0] = 'H';
                        destCodePtr[1] = 'U';
                        destCodePtr[2] = 'M';
                        goto LAB_set1;
                    }
                    {
                        {
                            if ((((_strnicmp(sourcePrefixPtr, "MIN", 3)) == 0) ||  // 0x005d6660; 0x00609104
                                (_strnicmp(sourcePrefixPtr, "CPM", 3) == 0)) ||  // 0x005d6660; 0x00609100
                               ((_strnicmp(sourcePrefixPtr, "YAK", 3) == 0 ||  // 0x005d6660; 0x006090fc
                                (_strnicmp(sourcePrefixPtr, "FAN", 3) == 0)))) {  // 0x005d6660; 0x006090f8
                                destCodePtr[0] = 'G';
                                destCodePtr[1] = 'N';
                                { destCodePtr[2] = 'N'; goto done; }
                            }
                            if ((_strnicmp(sourcePrefixPtr, "GHU", 3)) == 0) {  // 0x005d6660; 0x006090f4
                                destCodePtr[0] = 'G';
                                destCodePtr[1] = 'O';
                                destCodePtr[2] = 'B';
                                goto done;
                            }
                            if ((_strnicmp(sourcePrefixPtr, "FRG", 3)) == 0) {  // 0x005d6660; 0x006090f0
                                destCodePtr[0] = 'F';
                                destCodePtr[1] = 'R';
LAB_004d8632:
                                destCodePtr[2] = 'O';
                                goto done;
                            }
                            if ((((_strnicmp(sourcePrefixPtr, "LIF", 3)) == 0) ||  // 0x005d6660; 0x006090ec
                                (_strnicmp(sourcePrefixPtr, "PUM", 3) == 0)) ||  // 0x005d6660; 0x006090e8
                               ((_strnicmp(sourcePrefixPtr, "TIG", 3) == 0 ||  // 0x005d6660; 0x006090e4
                                ((_strnicmp(sourcePrefixPtr, "STC", 3) == 0 ||  // 0x005d6660; 0x006090e0
                                 (_strnicmp(sourcePrefixPtr, "MTC", 3) == 0)))))) {  // 0x005d6660; 0x006090dc
                                destCodePtr[0] = 'L';
                                destCodePtr[1] = 'I';
                            }
                            else {
                                if ((_strnicmp(sourcePrefixPtr, "CPF", 3)) == 0) {  // 0x005d6660; 0x006090d8
                                    destCodePtr[0] = 'C';
                                    destCodePtr[1] = 'P';
                                    goto LAB_004d8c41;
                                }
                                {
                                    if ((_strnicmp(sourcePrefixPtr, "SNE", 3)) == 0) {  // 0x005d6660; 0x006090d4
                                        destCodePtr[0] = 'S';
                                        destCodePtr[1] = 'N';
                                        destCodePtr[2] = 'A';
                                        goto LAB_doneb;
                                    }
                                    else {
                                        if ((_strnicmp(sourcePrefixPtr, "PIF", 3)) == 0) {  // 0x005d6660; 0x006090d0
                                            destCodePtr[0] = 'F';
                                            destCodePtr[1] = 'A';
                                            destCodePtr[2] = 'F';
                                            goto done;
                                        }
                                        if (((_strnicmp(sourcePrefixPtr, "SKU", 3)) == 0) ||  // 0x005d6660; 0x006090cc
                                           (_strnicmp(sourcePrefixPtr, "ARM", 3) == 0)) {  // 0x005d6660; 0x006090c8
                                            destCodePtr[0] = 'R';
                                            destCodePtr[1] = 'A';
                                            destCodePtr[2] = 'T';
                                            goto done;
                                        }
                                        if ((((_strnicmp(sourcePrefixPtr, "GRI", 3)) == 0) ||  // 0x005d6660; 0x006090c4
                                            (_strnicmp(sourcePrefixPtr, "SPH", 3) == 0)) ||  // 0x005d6660; 0x006090c0
                                           (_strnicmp(sourcePrefixPtr, "FMO", 3) == 0)) {  // 0x005d6660; 0x006090bc
                                            destCodePtr[0] = 'D';
                                            { destCodePtr[1] = 'R'; destCodePtr[2] = 'K'; goto done; }
                                        }
                                        if (((_strnicmp(sourcePrefixPtr, "GOL", 3)) != 0) &&  // 0x005d6660; 0x006090b8
                                           (_strnicmp(sourcePrefixPtr, "GOM", 3) != 0)) {  // 0x005d6660; 0x006090b4
                                            if ((_strnicmp(sourcePrefixPtr, "WO", 2)) == 0) {  // 0x005d6660; 0x006090b0
                                                destCodePtr[0] = 'W';
                                                destCodePtr[1] = 'O';
                                                { destCodePtr[2] = 'L'; goto done; }
                                            }
                                            if ((_strnicmp(sourcePrefixPtr, "KOB", 3)) == 0) {  // 0x005d6660; 0x006090ac
                                                destCodePtr[0] = 'W';
                                                destCodePtr[1] = 'E';
                                                destCodePtr[2] = 'R';
                                                goto LAB_doneb;
                                            }
                                            else {
                                                if (((_strnicmp(sourcePrefixPtr, "IMP", 3)) != 0) &&  // 0x005d6660; 0x006090a8
                                                   (_strnicmp(sourcePrefixPtr, "GAM", 3) != 0)) {  // 0x005d6660; 0x006090a4
                                                    if (((_strnicmp(sourcePrefixPtr, "BET", 3)) == 0) ||  // 0x005d6660; 0x006090a0
                                                       (_strnicmp(sourcePrefixPtr, "SPM", 3) == 0)) {  // 0x005d6660; 0x0060909c
                                                        destCodePtr[0] = 'S';
                                                        destCodePtr[1] = 'P';
                                                        { destCodePtr[2] = 'I'; goto done; }
                                                    }
                                                    if (((((_strnicmp(sourcePrefixPtr, "ICM", 3)) == 0) ||  // 0x005d6660; 0x00609098
                                                         (_strnicmp(sourcePrefixPtr, "ICN", 3) == 0)) ||  // 0x005d6660; 0x00609094
                                                        (_strnicmp(sourcePrefixPtr, "ICF", 3) == 0)) ||  // 0x005d6660; 0x00609090
                                                       ((_strnicmp(sourcePrefixPtr, "IKS", 3) == 0 ||  // 0x005d6660; 0x005fede4
                                                        (_strnicmp(sourcePrefixPtr, "IKF", 3) == 0)))) {  // 0x005d6660; 0x0060908c
                                                        destCodePtr[0] = 'I';
                                                        destCodePtr[1] = 'K';
                                                        destCodePtr[2] = 'M';
                                                        goto LAB_set1;
                                                    }
                                                    if ((_strnicmp(sourcePrefixPtr, "BGG", 3)) == 0) {  // 0x005d6660; 0x00609088
                                                        destCodePtr[0] = 'K';
                                                        destCodePtr[1] = 'G';
                                                        { destCodePtr[2] = 'O'; goto done; }
                                                    }
                                                    if ((_strnicmp(sourcePrefixPtr, "SSK", 3)) == 0) {  // 0x005d6660; 0x00609084
                                                        destCodePtr[0] = 'S';
                                                        destCodePtr[1] = 'R';
                                                        destCodePtr[2] = 'W';
                                                        goto done;
                                                    }
                                                    if ((_strnicmp(sourcePrefixPtr, "IKH", 3)) == 0) {  // 0x005d6660; 0x00609080
                                                        destCodePtr[0] = 'R';
                                                        destCodePtr[1] = 'E';
                                                    }
                                                    else {
                                                        if (((_strnicmp(sourcePrefixPtr, "WUR", 3)) == 0) ||  // 0x005d6660; 0x0060907c
                                                           (_strnicmp(sourcePrefixPtr, "GDR", 3) == 0)) {  // 0x005d6660; 0x00609078
                                                            destCodePtr[0] = 'D';
                                                            destCodePtr[1] = 'R';
                                                        }
                                                        else {
                                                            if ((_strnicmp(sourcePrefixPtr, "BTM", 3)) == 0) {  // 0x005d6660; 0x00609074
                                                                destCodePtr[0] = 'R';
                                                                destCodePtr[1] = 'H';
LAB_004d8c07:
                                                                destCodePtr[2] = 'I';
                                                                goto done;
                                                            }
                                                            if ((_strnicmp(sourcePrefixPtr, "SDE", 3)) == 0) {  // 0x005d6660; 0x00609070
                                                                destCodePtr[0] = 'D';
                                                                destCodePtr[1] = 'M';
                                                                { destCodePtr[2] = 'L'; goto done; }
                                                            }
                                                            if ((_strnicmp(sourcePrefixPtr, "TOT", 3)) == 0) {  // 0x005d6660; 0x0060906c
                                                                destCodePtr[0] = 'S';
                                                                destCodePtr[1] = 'C';
                                                                destCodePtr[2] = 'A';
                                                                goto done;
                                                            }
                                                            {
                                                                if ((_strnicmp(sourcePrefixPtr, "SPC", 3)) == 0) {  // 0x005d6660; 0x00609068
                                                                    destCodePtr[0] = 'S';
                                                                    destCodePtr[1] = 'P';
                                                                    destCodePtr[2] = 'E';
                                                                    goto done;
                                                                }
                                                                if (((_strnicmp(sourcePrefixPtr, "STG", 3)) == 0) ||  // 0x005d6660; 0x00609064
                                                                   (_strnicmp(sourcePrefixPtr, "STM", 3) == 0)) {  // 0x005d6660; 0x00609060
                                                                    destCodePtr[0] = 'F';
                                                                    destCodePtr[1] = 'S';
                                                                    destCodePtr[2] = 'G';
                                                                    goto done;
                                                                }
                                                                if ((_strnicmp(sourcePrefixPtr, "VRF", 3)) == 0) {  // 0x005d6660; 0x0060905c
                                                                    destCodePtr[0] = 'V';
                                                                    destCodePtr[1] = 'R';
                                                                    goto LAB_004d8c41;
                                                                }
                                                                if ((_strnicmp(sourcePrefixPtr, "AVM", 3)) == 0) {  // 0x005d6660; 0x00609058
                                                                    destCodePtr[0] = 'A';
                                                                    destCodePtr[1] = 'V';
                                                                    { destCodePtr[2] = 'I'; goto done; }
                                                                }
                                                                if ((_strnicmp(sourcePrefixPtr, "TEM", 3)) == 0) {  // 0x005d6660; 0x00609054
                                                                    destCodePtr[0] = 'T';
                                                                    destCodePtr[1] = 'E';
LAB_004d8c4e:
                                                                    destCodePtr[2] = 'N';
                                                                    goto done;
                                                                }
                                                                if (((_strnicmp(sourcePrefixPtr, "WAM", 3)) == 0) ||  // 0x005d6660; 0x00609050
                                                                   (_strnicmp(sourcePrefixPtr, "WAF", 3) == 0)) {  // 0x005d6660; 0x0060904c
                                                                    destCodePtr[0] = 'W';
                                                                    destCodePtr[1] = 'A';
LAB_004d87cf:
                                                                    destCodePtr[2] = 'L';
                                                                    goto done;
                                                                }
                                                                if (((_strnicmp(sourcePrefixPtr, "SHN", 3)) == 0) ||  // 0x005d6660; 0x00609048
                                                                   (_strnicmp(sourcePrefixPtr, "SHF", 3) == 0)) {  // 0x005d6660; 0x00609044
                                                                    destCodePtr[0] = 'S';
                                                                    destCodePtr[1] = 'H';
                                                                }
                                                                else {
                                                                    if ((_strnicmp(sourcePrefixPtr, "GMM", 3)) == 0) {  // 0x005d6660; 0x00609040
                                                                        destCodePtr[0] = 'G';
                                                                        destCodePtr[1] = 'M';
                                                                        { destCodePtr[2] = 'N'; goto done; }
                                                                    }
                                                                    if (((_strnicmp(sourcePrefixPtr, "WEL", 3)) == 0) ||  // 0x005d6660; 0x0060903c
                                                                       (_strnicmp(sourcePrefixPtr, "FEL", 3) == 0)) {  // 0x005d6660; 0x00609038
                                                                        destCodePtr[0] = 'A';
                                                                        destCodePtr[1] = 'E';
                                                                        { destCodePtr[2] = 'L'; goto done; }
                                                                    }
                                                                    if ((_strnicmp(sourcePrefixPtr, "SDF", 3)) == 0) {  // 0x005d6660; 0x00609034
                                                                        destCodePtr[0] = 'S';
                                                                        destCodePtr[1] = 'D';
                                                                    }
                                                                    else {
                                                                        if ((((_strnicmp(sourcePrefixPtr, "KES", 3)) == 0) ||  // 0x005d6660; 0x00609030
                                                                            (_strnicmp(sourcePrefixPtr, "VSG", 3) == 0)) ||  // 0x005d6660; 0x0060902c
                                                                           (_strnicmp(sourcePrefixPtr, "VSK", 3) == 0)) {  // 0x005d6660; 0x00609028
                                                                            destCodePtr[0] = 'K';
                                                                            destCodePtr[1] = 'E';
                                                                        }
                                                                        else {
                                                                            if ((_strnicmp(sourcePrefixPtr, "NYD", 3)) == 0) {  // 0x005d6660; 0x00609024
                                                                                destCodePtr[0] = 'N';
                                                                                destCodePtr[1] = 'Y';
                                                                                goto LAB_004d8c41;
                                                                            }
                                                                            {
                                                                                if ((_strnicmp(sourcePrefixPtr, "SPL", 3)) == 0) {  // 0x005d6660; 0x00609020
                                                                                    destCodePtr[0] = 'S';
                                                                                    destCodePtr[1] = 'P';
                                                                                    destCodePtr[2] = 'D';
                                                                                    goto done;
                                                                                }
                                                                                goto done;
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                                goto LAB_004d8c41;
                                                            }
                                                        }
                                                    }
                                                    { destCodePtr[2] = 'A'; goto done; }
                                                }
                                                destCodePtr[0] = 'G';
                                                destCodePtr[1] = 'A';
                                            }
                                            destCodePtr[2] = 'R';
                                            goto done;
                                        }
                                        destCodePtr[0] = 'G';
                                        destCodePtr[1] = 'I';
                                    }
LAB_004d86e7:
                                    destCodePtr[2] = 'A';
                                    goto done;
                                }
                            }
LAB_004d8c41:
                            destCodePtr[2] = 'M';
                            goto done;
                        }
                    }
    }
LAB_set1b:
    result = 1;
LAB_set1:
    result = 1;
LAB_doneb:
    result = result;
done:
    return result;
}
