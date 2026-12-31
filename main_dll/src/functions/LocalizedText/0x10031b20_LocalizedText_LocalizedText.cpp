#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LocalizedText.h"
#include "Language.h"
#include "ConfigFile.h"

// 0x10031b20 -- reads eqtext.txt in the chosen language: each text goes from one quotation mark to the next, with \n and the like as in C. Puts the
// language into the reader of eqfecfg.cfg, 1 when none is set. Without the file all texts stay empty. Mistake of the DLL: with more than 0x200 texts in
// the file each further one is written past the end of texts, onto pcDelay
LocalizedText::LocalizedText()
{
    count = 0;
    memset(texts, 0, sizeof(texts));
    bool done = false;
    getConfigFileReader(true, "eqfecfg.cfg")->language = getConfigFileReader(true, "eqfecfg.cfg")->getConfigValue("[LANGUAGE]");
    if (getConfigFileReader(true, "eqfecfg.cfg")->language == -1 || getConfigFileReader(true, "eqfecfg.cfg")->language == 0) {
        getConfigFileReader(true, "eqfecfg.cfg")->language = LANGUAGE_ENGLISH;
        getConfigFileReader(true, "eqfecfg.cfg")->updateConfigValue("[LANGUAGE]", getConfigFileReader(true, "eqfecfg.cfg")->language);
    }
    FILE *file = fopen(getLocalizedFileName("eqtext.txt"), "r");
    if (file != 0) {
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
                    else
                        done = true;
                } else {
                    done = true;
                }
            } else {
                done = true;
            }
        }
        fclose(file);
    }
    convertTextBufferToWideStrings();

    // not a loop in the DLL either
    strings[0] = texts[0];
    strings[1] = texts[1];
    strings[2] = texts[2];
    strings[3] = texts[3];
    strings[4] = texts[4];
    strings[5] = texts[5];
    strings[6] = texts[6];
    strings[7] = texts[7];
    strings[8] = texts[8];
    strings[9] = texts[9];
    strings[10] = texts[10];
    strings[11] = texts[11];
    strings[12] = texts[12];
    strings[13] = texts[13];
    strings[14] = texts[14];
    strings[15] = texts[15];
    strings[16] = texts[16];
    strings[17] = texts[17];
    strings[18] = texts[18];
    strings[19] = texts[19];
    strings[20] = texts[20];
    strings[21] = texts[21];
    strings[22] = texts[22];
    strings[23] = texts[23];
    strings[24] = texts[24];
    strings[25] = texts[25];
    strings[26] = texts[26];
    strings[27] = texts[27];
    strings[28] = texts[28];
    strings[29] = texts[29];
    strings[30] = texts[30];
    strings[31] = texts[31];
    strings[32] = texts[32];
    strings[33] = texts[33];
    strings[34] = texts[34];
    strings[35] = texts[35];
    strings[36] = texts[36];
    strings[37] = texts[37];
    strings[38] = texts[38];
    strings[39] = texts[39];
    strings[40] = texts[40];
    strings[41] = texts[41];
    strings[42] = texts[42];
    strings[43] = texts[43];
    strings[44] = texts[44];
    strings[45] = texts[45];
    strings[46] = texts[46];
    strings[47] = texts[47];
    strings[48] = texts[48];
    strings[49] = texts[49];
    strings[50] = texts[50];
    strings[51] = texts[51];
    strings[52] = texts[52];
    strings[53] = texts[53];
    strings[54] = texts[54];
    strings[55] = texts[55];
    strings[56] = texts[56];
    strings[57] = texts[57];
    strings[58] = texts[58];
    strings[59] = texts[59];
    strings[60] = texts[60];
    strings[61] = texts[61];
    strings[62] = texts[62];
    strings[63] = texts[63];
    strings[64] = texts[64];
    strings[65] = texts[65];
    strings[66] = texts[66];
    strings[67] = texts[67];
    strings[68] = texts[68];
    strings[69] = texts[69];
    strings[70] = texts[70];
    strings[71] = texts[71];
    strings[72] = texts[72];
    strings[73] = texts[73];
    strings[74] = texts[74];
    strings[75] = texts[75];
    strings[76] = texts[76];
    strings[77] = texts[77];
    strings[78] = texts[78];
    strings[79] = texts[79];
    strings[80] = texts[80];
    strings[81] = texts[81];
    strings[82] = texts[82];
    strings[83] = texts[83];
    strings[84] = texts[84];
    strings[85] = texts[85];
    strings[86] = texts[86];
    strings[87] = texts[87];
    strings[88] = texts[88];
    strings[89] = texts[89];
    strings[90] = texts[90];
    strings[91] = texts[91];
    strings[92] = texts[92];
    strings[93] = texts[93];
    strings[94] = texts[94];
    strings[95] = texts[95];
    strings[96] = texts[96];
    strings[97] = texts[97];
    strings[98] = texts[98];
    strings[99] = texts[99];
    strings[100] = texts[100];
    strings[101] = texts[101];
    strings[102] = texts[102];
    strings[103] = texts[103];
    strings[104] = texts[104];
    strings[105] = texts[105];
    strings[106] = texts[106];
    strings[107] = texts[107];
    strings[108] = texts[108];
    strings[109] = texts[109];
    strings[110] = texts[110];
    strings[111] = texts[111];
    strings[112] = texts[112];
    strings[113] = texts[113];
    strings[114] = texts[114];
    strings[115] = texts[115];
    strings[116] = texts[116];
    strings[117] = texts[117];
    strings[118] = texts[118];
    strings[119] = texts[119];
    strings[120] = texts[120];
    strings[121] = texts[121];
    strings[122] = texts[122];
    strings[123] = texts[123];
    strings[124] = texts[124];
    strings[125] = texts[125];
    strings[126] = texts[126];
    strings[127] = texts[127];
    strings[128] = texts[128];
    strings[129] = texts[129];
    strings[130] = texts[130];
    strings[131] = texts[131];
    strings[132] = texts[132];
    strings[133] = texts[133];
    strings[134] = texts[134];
    strings[135] = texts[135];
    strings[136] = texts[136];
    strings[137] = texts[137];
    strings[138] = texts[138];
    strings[139] = texts[139];
    strings[140] = texts[140];
    strings[141] = texts[141];
    strings[142] = texts[142];
    strings[143] = texts[143];
    strings[144] = texts[144];
    strings[145] = texts[145];
    strings[146] = texts[146];
    strings[147] = texts[147];
    strings[148] = texts[148];
    strings[149] = texts[149];
    strings[150] = texts[150];
    strings[151] = texts[151];
    strings[152] = texts[152];
    strings[153] = texts[153];
    strings[154] = texts[154];
    strings[155] = texts[155];
    strings[156] = texts[156];
    strings[157] = texts[157];
    strings[158] = texts[158];
    strings[159] = texts[159];
    strings[160] = texts[160];
    strings[161] = texts[161];
    strings[162] = texts[162];
    strings[163] = texts[163];
    strings[164] = texts[164];
    strings[165] = texts[165];
    strings[166] = texts[166];
    strings[167] = texts[167];
    strings[168] = texts[168];
    strings[169] = texts[169];
    strings[170] = texts[170];
    strings[171] = texts[171];
    strings[172] = texts[172];
    strings[173] = texts[173];
    strings[174] = texts[174];
    strings[175] = texts[175];
    strings[176] = texts[176];
    strings[177] = texts[177];
    strings[178] = texts[178];
    strings[179] = texts[179];
    strings[180] = texts[180];
    strings[181] = texts[181];
    strings[182] = texts[182];
    strings[183] = texts[183];
    strings[184] = texts[184];
    strings[185] = texts[185];
    strings[186] = texts[186];
    strings[187] = texts[187];
    strings[188] = texts[188];
    strings[189] = texts[189];
    strings[190] = texts[190];
    strings[191] = texts[191];
    strings[192] = texts[192];
    strings[193] = texts[193];
    strings[194] = texts[194];
    strings[195] = texts[195];
    strings[196] = texts[196];
    strings[197] = texts[197];
    strings[198] = texts[198];
    strings[199] = texts[199];
    strings[200] = texts[200];
    strings[201] = texts[201];
    strings[202] = texts[202];
    strings[203] = texts[203];
    strings[204] = texts[204];
    strings[205] = texts[205];
    strings[206] = texts[206];
    strings[207] = texts[207];
    strings[208] = texts[208];
    strings[209] = texts[209];
    strings[210] = texts[210];
    strings[211] = texts[211];
    strings[212] = texts[212];
    strings[213] = texts[213];
    strings[214] = texts[214];
    strings[215] = texts[215];
    strings[216] = texts[216];
    strings[217] = texts[217];
    strings[218] = texts[218];
    strings[219] = texts[219];
    strings[220] = texts[220];
    strings[221] = texts[221];
    strings[222] = texts[222];
    strings[223] = texts[223];
    strings[224] = texts[224];
    strings[225] = texts[225];
    strings[226] = texts[226];
    strings[227] = texts[227];
    strings[228] = texts[228];
    strings[229] = texts[229];
    strings[230] = texts[230];
    strings[231] = texts[231];
    strings[232] = texts[232];
    strings[233] = texts[233];
    strings[234] = texts[234];
    strings[235] = texts[235];
    strings[236] = texts[236];
    strings[237] = texts[237];
    strings[238] = texts[238];
    strings[239] = texts[239];
    strings[240] = texts[240];
    strings[241] = texts[241];
    strings[242] = texts[242];
    strings[243] = texts[243];
    strings[244] = texts[244];
    strings[245] = texts[245];
    strings[246] = texts[246];
    strings[247] = texts[247];
    strings[248] = texts[248];
    strings[249] = texts[249];
    strings[250] = texts[250];
    strings[251] = texts[251];
    strings[252] = texts[252];
    strings[253] = texts[253];
    strings[254] = texts[254];
    strings[255] = texts[255];
    strings[256] = texts[256];
    strings[257] = texts[257];
    strings[258] = texts[258];
    strings[259] = texts[259];
    strings[260] = texts[260];
    strings[261] = texts[261];
    strings[262] = texts[262];
    strings[263] = texts[263];
    strings[264] = texts[264];
    strings[265] = texts[265];
    strings[266] = texts[266];
    strings[267] = texts[267];
    strings[268] = texts[268];
    strings[269] = texts[269];
    strings[270] = texts[270];
    strings[271] = texts[271];
    strings[272] = texts[272];
    strings[273] = texts[273];
    strings[274] = texts[274];
    strings[275] = texts[275];
    strings[276] = texts[276];
    strings[277] = texts[277];
    strings[278] = texts[278];
    strings[279] = texts[279];
    strings[280] = texts[280];
    strings[281] = texts[281];
    strings[282] = texts[282];
    strings[283] = texts[283];
    strings[284] = texts[284];
    strings[285] = texts[285];
    strings[286] = texts[286];
    strings[287] = texts[287];
    strings[288] = texts[288];
    strings[289] = texts[289];
    strings[290] = texts[290];
    strings[291] = texts[291];
    strings[292] = texts[292];
    strings[293] = texts[293];
    strings[294] = texts[294];
    strings[295] = texts[295];
    strings[296] = texts[296];
    strings[297] = texts[297];
    strings[298] = texts[298];
    strings[299] = texts[299];
    strings[300] = texts[300];
    strings[301] = texts[301];
    strings[302] = texts[302];
    strings[303] = texts[303];
    strings[304] = texts[304];
    strings[305] = texts[305];
    strings[306] = texts[306];
    strings[307] = texts[307];
    strings[308] = texts[308];
    strings[309] = texts[309];
    strings[310] = texts[310];
    strings[311] = texts[311];
    strings[312] = texts[312];
    strings[313] = texts[313];
    strings[314] = texts[314];
    strings[315] = texts[315];
    strings[316] = texts[316];
    strings[317] = texts[317];
    strings[318] = texts[318];
    strings[319] = texts[319];
    strings[320] = texts[320];
    strings[321] = texts[321];
    strings[322] = texts[322];
    strings[323] = texts[323];
    strings[324] = texts[324];
    strings[325] = texts[325];
    strings[326] = texts[326];
    strings[327] = texts[327];
    strings[328] = texts[328];
    strings[329] = texts[329];
    strings[330] = texts[330];
    strings[331] = texts[331];
    strings[332] = texts[332];
    strings[333] = texts[333];
    strings[334] = texts[334];
    strings[335] = texts[335];
    strings[336] = texts[336];
    strings[337] = texts[337];
    strings[338] = texts[338];
    strings[339] = texts[339];
    strings[340] = texts[340];
    strings[341] = texts[341];
    strings[342] = texts[342];
    strings[343] = texts[343];
    strings[344] = texts[344];
    strings[345] = texts[345];
    strings[346] = texts[346];
    strings[347] = texts[347];
    strings[348] = texts[348];
    strings[349] = texts[349];
    strings[350] = texts[350];
    strings[351] = texts[351];
    strings[352] = texts[352];
    strings[353] = texts[353];
    strings[354] = texts[354];
    strings[355] = texts[355];
    strings[356] = texts[356];
    strings[357] = texts[357];
    strings[358] = texts[358];
    strings[359] = texts[359];
    strings[360] = texts[360];
    strings[361] = texts[361];
    strings[362] = texts[362];
    strings[363] = texts[363];
    strings[364] = texts[364];
    strings[365] = texts[365];
    strings[366] = texts[366];
    strings[367] = texts[367];
    strings[368] = texts[368];
    strings[369] = texts[369];
    strings[370] = texts[370];
    strings[371] = texts[371];
    strings[372] = texts[372];
    strings[373] = texts[373];
    strings[374] = texts[374];
    strings[375] = texts[375];
    strings[376] = texts[376];
    strings[377] = texts[377];
    strings[378] = texts[378];
    strings[379] = texts[379];
    strings[380] = texts[380];
    strings[381] = texts[381];
    strings[382] = texts[382];
    strings[383] = texts[383];
    strings[384] = texts[384];
    strings[385] = texts[385];
    strings[386] = texts[386];
    strings[387] = texts[387];
    strings[388] = texts[388];
    strings[389] = texts[389];
    strings[390] = texts[390];
    strings[391] = texts[391];
    strings[392] = texts[392];
    strings[393] = texts[393];
    strings[394] = texts[394];
    strings[395] = texts[395];
    strings[396] = texts[396];
    strings[397] = texts[397];
}
