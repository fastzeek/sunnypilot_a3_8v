#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3810267263752778943) {
   out_3810267263752778943[0] = delta_x[0] + nom_x[0];
   out_3810267263752778943[1] = delta_x[1] + nom_x[1];
   out_3810267263752778943[2] = delta_x[2] + nom_x[2];
   out_3810267263752778943[3] = delta_x[3] + nom_x[3];
   out_3810267263752778943[4] = delta_x[4] + nom_x[4];
   out_3810267263752778943[5] = delta_x[5] + nom_x[5];
   out_3810267263752778943[6] = delta_x[6] + nom_x[6];
   out_3810267263752778943[7] = delta_x[7] + nom_x[7];
   out_3810267263752778943[8] = delta_x[8] + nom_x[8];
   out_3810267263752778943[9] = delta_x[9] + nom_x[9];
   out_3810267263752778943[10] = delta_x[10] + nom_x[10];
   out_3810267263752778943[11] = delta_x[11] + nom_x[11];
   out_3810267263752778943[12] = delta_x[12] + nom_x[12];
   out_3810267263752778943[13] = delta_x[13] + nom_x[13];
   out_3810267263752778943[14] = delta_x[14] + nom_x[14];
   out_3810267263752778943[15] = delta_x[15] + nom_x[15];
   out_3810267263752778943[16] = delta_x[16] + nom_x[16];
   out_3810267263752778943[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_632538192409682754) {
   out_632538192409682754[0] = -nom_x[0] + true_x[0];
   out_632538192409682754[1] = -nom_x[1] + true_x[1];
   out_632538192409682754[2] = -nom_x[2] + true_x[2];
   out_632538192409682754[3] = -nom_x[3] + true_x[3];
   out_632538192409682754[4] = -nom_x[4] + true_x[4];
   out_632538192409682754[5] = -nom_x[5] + true_x[5];
   out_632538192409682754[6] = -nom_x[6] + true_x[6];
   out_632538192409682754[7] = -nom_x[7] + true_x[7];
   out_632538192409682754[8] = -nom_x[8] + true_x[8];
   out_632538192409682754[9] = -nom_x[9] + true_x[9];
   out_632538192409682754[10] = -nom_x[10] + true_x[10];
   out_632538192409682754[11] = -nom_x[11] + true_x[11];
   out_632538192409682754[12] = -nom_x[12] + true_x[12];
   out_632538192409682754[13] = -nom_x[13] + true_x[13];
   out_632538192409682754[14] = -nom_x[14] + true_x[14];
   out_632538192409682754[15] = -nom_x[15] + true_x[15];
   out_632538192409682754[16] = -nom_x[16] + true_x[16];
   out_632538192409682754[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3848548232734166939) {
   out_3848548232734166939[0] = 1.0;
   out_3848548232734166939[1] = 0.0;
   out_3848548232734166939[2] = 0.0;
   out_3848548232734166939[3] = 0.0;
   out_3848548232734166939[4] = 0.0;
   out_3848548232734166939[5] = 0.0;
   out_3848548232734166939[6] = 0.0;
   out_3848548232734166939[7] = 0.0;
   out_3848548232734166939[8] = 0.0;
   out_3848548232734166939[9] = 0.0;
   out_3848548232734166939[10] = 0.0;
   out_3848548232734166939[11] = 0.0;
   out_3848548232734166939[12] = 0.0;
   out_3848548232734166939[13] = 0.0;
   out_3848548232734166939[14] = 0.0;
   out_3848548232734166939[15] = 0.0;
   out_3848548232734166939[16] = 0.0;
   out_3848548232734166939[17] = 0.0;
   out_3848548232734166939[18] = 0.0;
   out_3848548232734166939[19] = 1.0;
   out_3848548232734166939[20] = 0.0;
   out_3848548232734166939[21] = 0.0;
   out_3848548232734166939[22] = 0.0;
   out_3848548232734166939[23] = 0.0;
   out_3848548232734166939[24] = 0.0;
   out_3848548232734166939[25] = 0.0;
   out_3848548232734166939[26] = 0.0;
   out_3848548232734166939[27] = 0.0;
   out_3848548232734166939[28] = 0.0;
   out_3848548232734166939[29] = 0.0;
   out_3848548232734166939[30] = 0.0;
   out_3848548232734166939[31] = 0.0;
   out_3848548232734166939[32] = 0.0;
   out_3848548232734166939[33] = 0.0;
   out_3848548232734166939[34] = 0.0;
   out_3848548232734166939[35] = 0.0;
   out_3848548232734166939[36] = 0.0;
   out_3848548232734166939[37] = 0.0;
   out_3848548232734166939[38] = 1.0;
   out_3848548232734166939[39] = 0.0;
   out_3848548232734166939[40] = 0.0;
   out_3848548232734166939[41] = 0.0;
   out_3848548232734166939[42] = 0.0;
   out_3848548232734166939[43] = 0.0;
   out_3848548232734166939[44] = 0.0;
   out_3848548232734166939[45] = 0.0;
   out_3848548232734166939[46] = 0.0;
   out_3848548232734166939[47] = 0.0;
   out_3848548232734166939[48] = 0.0;
   out_3848548232734166939[49] = 0.0;
   out_3848548232734166939[50] = 0.0;
   out_3848548232734166939[51] = 0.0;
   out_3848548232734166939[52] = 0.0;
   out_3848548232734166939[53] = 0.0;
   out_3848548232734166939[54] = 0.0;
   out_3848548232734166939[55] = 0.0;
   out_3848548232734166939[56] = 0.0;
   out_3848548232734166939[57] = 1.0;
   out_3848548232734166939[58] = 0.0;
   out_3848548232734166939[59] = 0.0;
   out_3848548232734166939[60] = 0.0;
   out_3848548232734166939[61] = 0.0;
   out_3848548232734166939[62] = 0.0;
   out_3848548232734166939[63] = 0.0;
   out_3848548232734166939[64] = 0.0;
   out_3848548232734166939[65] = 0.0;
   out_3848548232734166939[66] = 0.0;
   out_3848548232734166939[67] = 0.0;
   out_3848548232734166939[68] = 0.0;
   out_3848548232734166939[69] = 0.0;
   out_3848548232734166939[70] = 0.0;
   out_3848548232734166939[71] = 0.0;
   out_3848548232734166939[72] = 0.0;
   out_3848548232734166939[73] = 0.0;
   out_3848548232734166939[74] = 0.0;
   out_3848548232734166939[75] = 0.0;
   out_3848548232734166939[76] = 1.0;
   out_3848548232734166939[77] = 0.0;
   out_3848548232734166939[78] = 0.0;
   out_3848548232734166939[79] = 0.0;
   out_3848548232734166939[80] = 0.0;
   out_3848548232734166939[81] = 0.0;
   out_3848548232734166939[82] = 0.0;
   out_3848548232734166939[83] = 0.0;
   out_3848548232734166939[84] = 0.0;
   out_3848548232734166939[85] = 0.0;
   out_3848548232734166939[86] = 0.0;
   out_3848548232734166939[87] = 0.0;
   out_3848548232734166939[88] = 0.0;
   out_3848548232734166939[89] = 0.0;
   out_3848548232734166939[90] = 0.0;
   out_3848548232734166939[91] = 0.0;
   out_3848548232734166939[92] = 0.0;
   out_3848548232734166939[93] = 0.0;
   out_3848548232734166939[94] = 0.0;
   out_3848548232734166939[95] = 1.0;
   out_3848548232734166939[96] = 0.0;
   out_3848548232734166939[97] = 0.0;
   out_3848548232734166939[98] = 0.0;
   out_3848548232734166939[99] = 0.0;
   out_3848548232734166939[100] = 0.0;
   out_3848548232734166939[101] = 0.0;
   out_3848548232734166939[102] = 0.0;
   out_3848548232734166939[103] = 0.0;
   out_3848548232734166939[104] = 0.0;
   out_3848548232734166939[105] = 0.0;
   out_3848548232734166939[106] = 0.0;
   out_3848548232734166939[107] = 0.0;
   out_3848548232734166939[108] = 0.0;
   out_3848548232734166939[109] = 0.0;
   out_3848548232734166939[110] = 0.0;
   out_3848548232734166939[111] = 0.0;
   out_3848548232734166939[112] = 0.0;
   out_3848548232734166939[113] = 0.0;
   out_3848548232734166939[114] = 1.0;
   out_3848548232734166939[115] = 0.0;
   out_3848548232734166939[116] = 0.0;
   out_3848548232734166939[117] = 0.0;
   out_3848548232734166939[118] = 0.0;
   out_3848548232734166939[119] = 0.0;
   out_3848548232734166939[120] = 0.0;
   out_3848548232734166939[121] = 0.0;
   out_3848548232734166939[122] = 0.0;
   out_3848548232734166939[123] = 0.0;
   out_3848548232734166939[124] = 0.0;
   out_3848548232734166939[125] = 0.0;
   out_3848548232734166939[126] = 0.0;
   out_3848548232734166939[127] = 0.0;
   out_3848548232734166939[128] = 0.0;
   out_3848548232734166939[129] = 0.0;
   out_3848548232734166939[130] = 0.0;
   out_3848548232734166939[131] = 0.0;
   out_3848548232734166939[132] = 0.0;
   out_3848548232734166939[133] = 1.0;
   out_3848548232734166939[134] = 0.0;
   out_3848548232734166939[135] = 0.0;
   out_3848548232734166939[136] = 0.0;
   out_3848548232734166939[137] = 0.0;
   out_3848548232734166939[138] = 0.0;
   out_3848548232734166939[139] = 0.0;
   out_3848548232734166939[140] = 0.0;
   out_3848548232734166939[141] = 0.0;
   out_3848548232734166939[142] = 0.0;
   out_3848548232734166939[143] = 0.0;
   out_3848548232734166939[144] = 0.0;
   out_3848548232734166939[145] = 0.0;
   out_3848548232734166939[146] = 0.0;
   out_3848548232734166939[147] = 0.0;
   out_3848548232734166939[148] = 0.0;
   out_3848548232734166939[149] = 0.0;
   out_3848548232734166939[150] = 0.0;
   out_3848548232734166939[151] = 0.0;
   out_3848548232734166939[152] = 1.0;
   out_3848548232734166939[153] = 0.0;
   out_3848548232734166939[154] = 0.0;
   out_3848548232734166939[155] = 0.0;
   out_3848548232734166939[156] = 0.0;
   out_3848548232734166939[157] = 0.0;
   out_3848548232734166939[158] = 0.0;
   out_3848548232734166939[159] = 0.0;
   out_3848548232734166939[160] = 0.0;
   out_3848548232734166939[161] = 0.0;
   out_3848548232734166939[162] = 0.0;
   out_3848548232734166939[163] = 0.0;
   out_3848548232734166939[164] = 0.0;
   out_3848548232734166939[165] = 0.0;
   out_3848548232734166939[166] = 0.0;
   out_3848548232734166939[167] = 0.0;
   out_3848548232734166939[168] = 0.0;
   out_3848548232734166939[169] = 0.0;
   out_3848548232734166939[170] = 0.0;
   out_3848548232734166939[171] = 1.0;
   out_3848548232734166939[172] = 0.0;
   out_3848548232734166939[173] = 0.0;
   out_3848548232734166939[174] = 0.0;
   out_3848548232734166939[175] = 0.0;
   out_3848548232734166939[176] = 0.0;
   out_3848548232734166939[177] = 0.0;
   out_3848548232734166939[178] = 0.0;
   out_3848548232734166939[179] = 0.0;
   out_3848548232734166939[180] = 0.0;
   out_3848548232734166939[181] = 0.0;
   out_3848548232734166939[182] = 0.0;
   out_3848548232734166939[183] = 0.0;
   out_3848548232734166939[184] = 0.0;
   out_3848548232734166939[185] = 0.0;
   out_3848548232734166939[186] = 0.0;
   out_3848548232734166939[187] = 0.0;
   out_3848548232734166939[188] = 0.0;
   out_3848548232734166939[189] = 0.0;
   out_3848548232734166939[190] = 1.0;
   out_3848548232734166939[191] = 0.0;
   out_3848548232734166939[192] = 0.0;
   out_3848548232734166939[193] = 0.0;
   out_3848548232734166939[194] = 0.0;
   out_3848548232734166939[195] = 0.0;
   out_3848548232734166939[196] = 0.0;
   out_3848548232734166939[197] = 0.0;
   out_3848548232734166939[198] = 0.0;
   out_3848548232734166939[199] = 0.0;
   out_3848548232734166939[200] = 0.0;
   out_3848548232734166939[201] = 0.0;
   out_3848548232734166939[202] = 0.0;
   out_3848548232734166939[203] = 0.0;
   out_3848548232734166939[204] = 0.0;
   out_3848548232734166939[205] = 0.0;
   out_3848548232734166939[206] = 0.0;
   out_3848548232734166939[207] = 0.0;
   out_3848548232734166939[208] = 0.0;
   out_3848548232734166939[209] = 1.0;
   out_3848548232734166939[210] = 0.0;
   out_3848548232734166939[211] = 0.0;
   out_3848548232734166939[212] = 0.0;
   out_3848548232734166939[213] = 0.0;
   out_3848548232734166939[214] = 0.0;
   out_3848548232734166939[215] = 0.0;
   out_3848548232734166939[216] = 0.0;
   out_3848548232734166939[217] = 0.0;
   out_3848548232734166939[218] = 0.0;
   out_3848548232734166939[219] = 0.0;
   out_3848548232734166939[220] = 0.0;
   out_3848548232734166939[221] = 0.0;
   out_3848548232734166939[222] = 0.0;
   out_3848548232734166939[223] = 0.0;
   out_3848548232734166939[224] = 0.0;
   out_3848548232734166939[225] = 0.0;
   out_3848548232734166939[226] = 0.0;
   out_3848548232734166939[227] = 0.0;
   out_3848548232734166939[228] = 1.0;
   out_3848548232734166939[229] = 0.0;
   out_3848548232734166939[230] = 0.0;
   out_3848548232734166939[231] = 0.0;
   out_3848548232734166939[232] = 0.0;
   out_3848548232734166939[233] = 0.0;
   out_3848548232734166939[234] = 0.0;
   out_3848548232734166939[235] = 0.0;
   out_3848548232734166939[236] = 0.0;
   out_3848548232734166939[237] = 0.0;
   out_3848548232734166939[238] = 0.0;
   out_3848548232734166939[239] = 0.0;
   out_3848548232734166939[240] = 0.0;
   out_3848548232734166939[241] = 0.0;
   out_3848548232734166939[242] = 0.0;
   out_3848548232734166939[243] = 0.0;
   out_3848548232734166939[244] = 0.0;
   out_3848548232734166939[245] = 0.0;
   out_3848548232734166939[246] = 0.0;
   out_3848548232734166939[247] = 1.0;
   out_3848548232734166939[248] = 0.0;
   out_3848548232734166939[249] = 0.0;
   out_3848548232734166939[250] = 0.0;
   out_3848548232734166939[251] = 0.0;
   out_3848548232734166939[252] = 0.0;
   out_3848548232734166939[253] = 0.0;
   out_3848548232734166939[254] = 0.0;
   out_3848548232734166939[255] = 0.0;
   out_3848548232734166939[256] = 0.0;
   out_3848548232734166939[257] = 0.0;
   out_3848548232734166939[258] = 0.0;
   out_3848548232734166939[259] = 0.0;
   out_3848548232734166939[260] = 0.0;
   out_3848548232734166939[261] = 0.0;
   out_3848548232734166939[262] = 0.0;
   out_3848548232734166939[263] = 0.0;
   out_3848548232734166939[264] = 0.0;
   out_3848548232734166939[265] = 0.0;
   out_3848548232734166939[266] = 1.0;
   out_3848548232734166939[267] = 0.0;
   out_3848548232734166939[268] = 0.0;
   out_3848548232734166939[269] = 0.0;
   out_3848548232734166939[270] = 0.0;
   out_3848548232734166939[271] = 0.0;
   out_3848548232734166939[272] = 0.0;
   out_3848548232734166939[273] = 0.0;
   out_3848548232734166939[274] = 0.0;
   out_3848548232734166939[275] = 0.0;
   out_3848548232734166939[276] = 0.0;
   out_3848548232734166939[277] = 0.0;
   out_3848548232734166939[278] = 0.0;
   out_3848548232734166939[279] = 0.0;
   out_3848548232734166939[280] = 0.0;
   out_3848548232734166939[281] = 0.0;
   out_3848548232734166939[282] = 0.0;
   out_3848548232734166939[283] = 0.0;
   out_3848548232734166939[284] = 0.0;
   out_3848548232734166939[285] = 1.0;
   out_3848548232734166939[286] = 0.0;
   out_3848548232734166939[287] = 0.0;
   out_3848548232734166939[288] = 0.0;
   out_3848548232734166939[289] = 0.0;
   out_3848548232734166939[290] = 0.0;
   out_3848548232734166939[291] = 0.0;
   out_3848548232734166939[292] = 0.0;
   out_3848548232734166939[293] = 0.0;
   out_3848548232734166939[294] = 0.0;
   out_3848548232734166939[295] = 0.0;
   out_3848548232734166939[296] = 0.0;
   out_3848548232734166939[297] = 0.0;
   out_3848548232734166939[298] = 0.0;
   out_3848548232734166939[299] = 0.0;
   out_3848548232734166939[300] = 0.0;
   out_3848548232734166939[301] = 0.0;
   out_3848548232734166939[302] = 0.0;
   out_3848548232734166939[303] = 0.0;
   out_3848548232734166939[304] = 1.0;
   out_3848548232734166939[305] = 0.0;
   out_3848548232734166939[306] = 0.0;
   out_3848548232734166939[307] = 0.0;
   out_3848548232734166939[308] = 0.0;
   out_3848548232734166939[309] = 0.0;
   out_3848548232734166939[310] = 0.0;
   out_3848548232734166939[311] = 0.0;
   out_3848548232734166939[312] = 0.0;
   out_3848548232734166939[313] = 0.0;
   out_3848548232734166939[314] = 0.0;
   out_3848548232734166939[315] = 0.0;
   out_3848548232734166939[316] = 0.0;
   out_3848548232734166939[317] = 0.0;
   out_3848548232734166939[318] = 0.0;
   out_3848548232734166939[319] = 0.0;
   out_3848548232734166939[320] = 0.0;
   out_3848548232734166939[321] = 0.0;
   out_3848548232734166939[322] = 0.0;
   out_3848548232734166939[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5499093869627151809) {
   out_5499093869627151809[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5499093869627151809[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5499093869627151809[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5499093869627151809[3] = dt*state[12] + state[3];
   out_5499093869627151809[4] = dt*state[13] + state[4];
   out_5499093869627151809[5] = dt*state[14] + state[5];
   out_5499093869627151809[6] = state[6];
   out_5499093869627151809[7] = state[7];
   out_5499093869627151809[8] = state[8];
   out_5499093869627151809[9] = state[9];
   out_5499093869627151809[10] = state[10];
   out_5499093869627151809[11] = state[11];
   out_5499093869627151809[12] = state[12];
   out_5499093869627151809[13] = state[13];
   out_5499093869627151809[14] = state[14];
   out_5499093869627151809[15] = state[15];
   out_5499093869627151809[16] = state[16];
   out_5499093869627151809[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5678742894935130826) {
   out_5678742894935130826[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5678742894935130826[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5678742894935130826[2] = 0;
   out_5678742894935130826[3] = 0;
   out_5678742894935130826[4] = 0;
   out_5678742894935130826[5] = 0;
   out_5678742894935130826[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5678742894935130826[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5678742894935130826[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5678742894935130826[9] = 0;
   out_5678742894935130826[10] = 0;
   out_5678742894935130826[11] = 0;
   out_5678742894935130826[12] = 0;
   out_5678742894935130826[13] = 0;
   out_5678742894935130826[14] = 0;
   out_5678742894935130826[15] = 0;
   out_5678742894935130826[16] = 0;
   out_5678742894935130826[17] = 0;
   out_5678742894935130826[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5678742894935130826[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5678742894935130826[20] = 0;
   out_5678742894935130826[21] = 0;
   out_5678742894935130826[22] = 0;
   out_5678742894935130826[23] = 0;
   out_5678742894935130826[24] = 0;
   out_5678742894935130826[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5678742894935130826[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5678742894935130826[27] = 0;
   out_5678742894935130826[28] = 0;
   out_5678742894935130826[29] = 0;
   out_5678742894935130826[30] = 0;
   out_5678742894935130826[31] = 0;
   out_5678742894935130826[32] = 0;
   out_5678742894935130826[33] = 0;
   out_5678742894935130826[34] = 0;
   out_5678742894935130826[35] = 0;
   out_5678742894935130826[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5678742894935130826[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5678742894935130826[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5678742894935130826[39] = 0;
   out_5678742894935130826[40] = 0;
   out_5678742894935130826[41] = 0;
   out_5678742894935130826[42] = 0;
   out_5678742894935130826[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5678742894935130826[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5678742894935130826[45] = 0;
   out_5678742894935130826[46] = 0;
   out_5678742894935130826[47] = 0;
   out_5678742894935130826[48] = 0;
   out_5678742894935130826[49] = 0;
   out_5678742894935130826[50] = 0;
   out_5678742894935130826[51] = 0;
   out_5678742894935130826[52] = 0;
   out_5678742894935130826[53] = 0;
   out_5678742894935130826[54] = 0;
   out_5678742894935130826[55] = 0;
   out_5678742894935130826[56] = 0;
   out_5678742894935130826[57] = 1;
   out_5678742894935130826[58] = 0;
   out_5678742894935130826[59] = 0;
   out_5678742894935130826[60] = 0;
   out_5678742894935130826[61] = 0;
   out_5678742894935130826[62] = 0;
   out_5678742894935130826[63] = 0;
   out_5678742894935130826[64] = 0;
   out_5678742894935130826[65] = 0;
   out_5678742894935130826[66] = dt;
   out_5678742894935130826[67] = 0;
   out_5678742894935130826[68] = 0;
   out_5678742894935130826[69] = 0;
   out_5678742894935130826[70] = 0;
   out_5678742894935130826[71] = 0;
   out_5678742894935130826[72] = 0;
   out_5678742894935130826[73] = 0;
   out_5678742894935130826[74] = 0;
   out_5678742894935130826[75] = 0;
   out_5678742894935130826[76] = 1;
   out_5678742894935130826[77] = 0;
   out_5678742894935130826[78] = 0;
   out_5678742894935130826[79] = 0;
   out_5678742894935130826[80] = 0;
   out_5678742894935130826[81] = 0;
   out_5678742894935130826[82] = 0;
   out_5678742894935130826[83] = 0;
   out_5678742894935130826[84] = 0;
   out_5678742894935130826[85] = dt;
   out_5678742894935130826[86] = 0;
   out_5678742894935130826[87] = 0;
   out_5678742894935130826[88] = 0;
   out_5678742894935130826[89] = 0;
   out_5678742894935130826[90] = 0;
   out_5678742894935130826[91] = 0;
   out_5678742894935130826[92] = 0;
   out_5678742894935130826[93] = 0;
   out_5678742894935130826[94] = 0;
   out_5678742894935130826[95] = 1;
   out_5678742894935130826[96] = 0;
   out_5678742894935130826[97] = 0;
   out_5678742894935130826[98] = 0;
   out_5678742894935130826[99] = 0;
   out_5678742894935130826[100] = 0;
   out_5678742894935130826[101] = 0;
   out_5678742894935130826[102] = 0;
   out_5678742894935130826[103] = 0;
   out_5678742894935130826[104] = dt;
   out_5678742894935130826[105] = 0;
   out_5678742894935130826[106] = 0;
   out_5678742894935130826[107] = 0;
   out_5678742894935130826[108] = 0;
   out_5678742894935130826[109] = 0;
   out_5678742894935130826[110] = 0;
   out_5678742894935130826[111] = 0;
   out_5678742894935130826[112] = 0;
   out_5678742894935130826[113] = 0;
   out_5678742894935130826[114] = 1;
   out_5678742894935130826[115] = 0;
   out_5678742894935130826[116] = 0;
   out_5678742894935130826[117] = 0;
   out_5678742894935130826[118] = 0;
   out_5678742894935130826[119] = 0;
   out_5678742894935130826[120] = 0;
   out_5678742894935130826[121] = 0;
   out_5678742894935130826[122] = 0;
   out_5678742894935130826[123] = 0;
   out_5678742894935130826[124] = 0;
   out_5678742894935130826[125] = 0;
   out_5678742894935130826[126] = 0;
   out_5678742894935130826[127] = 0;
   out_5678742894935130826[128] = 0;
   out_5678742894935130826[129] = 0;
   out_5678742894935130826[130] = 0;
   out_5678742894935130826[131] = 0;
   out_5678742894935130826[132] = 0;
   out_5678742894935130826[133] = 1;
   out_5678742894935130826[134] = 0;
   out_5678742894935130826[135] = 0;
   out_5678742894935130826[136] = 0;
   out_5678742894935130826[137] = 0;
   out_5678742894935130826[138] = 0;
   out_5678742894935130826[139] = 0;
   out_5678742894935130826[140] = 0;
   out_5678742894935130826[141] = 0;
   out_5678742894935130826[142] = 0;
   out_5678742894935130826[143] = 0;
   out_5678742894935130826[144] = 0;
   out_5678742894935130826[145] = 0;
   out_5678742894935130826[146] = 0;
   out_5678742894935130826[147] = 0;
   out_5678742894935130826[148] = 0;
   out_5678742894935130826[149] = 0;
   out_5678742894935130826[150] = 0;
   out_5678742894935130826[151] = 0;
   out_5678742894935130826[152] = 1;
   out_5678742894935130826[153] = 0;
   out_5678742894935130826[154] = 0;
   out_5678742894935130826[155] = 0;
   out_5678742894935130826[156] = 0;
   out_5678742894935130826[157] = 0;
   out_5678742894935130826[158] = 0;
   out_5678742894935130826[159] = 0;
   out_5678742894935130826[160] = 0;
   out_5678742894935130826[161] = 0;
   out_5678742894935130826[162] = 0;
   out_5678742894935130826[163] = 0;
   out_5678742894935130826[164] = 0;
   out_5678742894935130826[165] = 0;
   out_5678742894935130826[166] = 0;
   out_5678742894935130826[167] = 0;
   out_5678742894935130826[168] = 0;
   out_5678742894935130826[169] = 0;
   out_5678742894935130826[170] = 0;
   out_5678742894935130826[171] = 1;
   out_5678742894935130826[172] = 0;
   out_5678742894935130826[173] = 0;
   out_5678742894935130826[174] = 0;
   out_5678742894935130826[175] = 0;
   out_5678742894935130826[176] = 0;
   out_5678742894935130826[177] = 0;
   out_5678742894935130826[178] = 0;
   out_5678742894935130826[179] = 0;
   out_5678742894935130826[180] = 0;
   out_5678742894935130826[181] = 0;
   out_5678742894935130826[182] = 0;
   out_5678742894935130826[183] = 0;
   out_5678742894935130826[184] = 0;
   out_5678742894935130826[185] = 0;
   out_5678742894935130826[186] = 0;
   out_5678742894935130826[187] = 0;
   out_5678742894935130826[188] = 0;
   out_5678742894935130826[189] = 0;
   out_5678742894935130826[190] = 1;
   out_5678742894935130826[191] = 0;
   out_5678742894935130826[192] = 0;
   out_5678742894935130826[193] = 0;
   out_5678742894935130826[194] = 0;
   out_5678742894935130826[195] = 0;
   out_5678742894935130826[196] = 0;
   out_5678742894935130826[197] = 0;
   out_5678742894935130826[198] = 0;
   out_5678742894935130826[199] = 0;
   out_5678742894935130826[200] = 0;
   out_5678742894935130826[201] = 0;
   out_5678742894935130826[202] = 0;
   out_5678742894935130826[203] = 0;
   out_5678742894935130826[204] = 0;
   out_5678742894935130826[205] = 0;
   out_5678742894935130826[206] = 0;
   out_5678742894935130826[207] = 0;
   out_5678742894935130826[208] = 0;
   out_5678742894935130826[209] = 1;
   out_5678742894935130826[210] = 0;
   out_5678742894935130826[211] = 0;
   out_5678742894935130826[212] = 0;
   out_5678742894935130826[213] = 0;
   out_5678742894935130826[214] = 0;
   out_5678742894935130826[215] = 0;
   out_5678742894935130826[216] = 0;
   out_5678742894935130826[217] = 0;
   out_5678742894935130826[218] = 0;
   out_5678742894935130826[219] = 0;
   out_5678742894935130826[220] = 0;
   out_5678742894935130826[221] = 0;
   out_5678742894935130826[222] = 0;
   out_5678742894935130826[223] = 0;
   out_5678742894935130826[224] = 0;
   out_5678742894935130826[225] = 0;
   out_5678742894935130826[226] = 0;
   out_5678742894935130826[227] = 0;
   out_5678742894935130826[228] = 1;
   out_5678742894935130826[229] = 0;
   out_5678742894935130826[230] = 0;
   out_5678742894935130826[231] = 0;
   out_5678742894935130826[232] = 0;
   out_5678742894935130826[233] = 0;
   out_5678742894935130826[234] = 0;
   out_5678742894935130826[235] = 0;
   out_5678742894935130826[236] = 0;
   out_5678742894935130826[237] = 0;
   out_5678742894935130826[238] = 0;
   out_5678742894935130826[239] = 0;
   out_5678742894935130826[240] = 0;
   out_5678742894935130826[241] = 0;
   out_5678742894935130826[242] = 0;
   out_5678742894935130826[243] = 0;
   out_5678742894935130826[244] = 0;
   out_5678742894935130826[245] = 0;
   out_5678742894935130826[246] = 0;
   out_5678742894935130826[247] = 1;
   out_5678742894935130826[248] = 0;
   out_5678742894935130826[249] = 0;
   out_5678742894935130826[250] = 0;
   out_5678742894935130826[251] = 0;
   out_5678742894935130826[252] = 0;
   out_5678742894935130826[253] = 0;
   out_5678742894935130826[254] = 0;
   out_5678742894935130826[255] = 0;
   out_5678742894935130826[256] = 0;
   out_5678742894935130826[257] = 0;
   out_5678742894935130826[258] = 0;
   out_5678742894935130826[259] = 0;
   out_5678742894935130826[260] = 0;
   out_5678742894935130826[261] = 0;
   out_5678742894935130826[262] = 0;
   out_5678742894935130826[263] = 0;
   out_5678742894935130826[264] = 0;
   out_5678742894935130826[265] = 0;
   out_5678742894935130826[266] = 1;
   out_5678742894935130826[267] = 0;
   out_5678742894935130826[268] = 0;
   out_5678742894935130826[269] = 0;
   out_5678742894935130826[270] = 0;
   out_5678742894935130826[271] = 0;
   out_5678742894935130826[272] = 0;
   out_5678742894935130826[273] = 0;
   out_5678742894935130826[274] = 0;
   out_5678742894935130826[275] = 0;
   out_5678742894935130826[276] = 0;
   out_5678742894935130826[277] = 0;
   out_5678742894935130826[278] = 0;
   out_5678742894935130826[279] = 0;
   out_5678742894935130826[280] = 0;
   out_5678742894935130826[281] = 0;
   out_5678742894935130826[282] = 0;
   out_5678742894935130826[283] = 0;
   out_5678742894935130826[284] = 0;
   out_5678742894935130826[285] = 1;
   out_5678742894935130826[286] = 0;
   out_5678742894935130826[287] = 0;
   out_5678742894935130826[288] = 0;
   out_5678742894935130826[289] = 0;
   out_5678742894935130826[290] = 0;
   out_5678742894935130826[291] = 0;
   out_5678742894935130826[292] = 0;
   out_5678742894935130826[293] = 0;
   out_5678742894935130826[294] = 0;
   out_5678742894935130826[295] = 0;
   out_5678742894935130826[296] = 0;
   out_5678742894935130826[297] = 0;
   out_5678742894935130826[298] = 0;
   out_5678742894935130826[299] = 0;
   out_5678742894935130826[300] = 0;
   out_5678742894935130826[301] = 0;
   out_5678742894935130826[302] = 0;
   out_5678742894935130826[303] = 0;
   out_5678742894935130826[304] = 1;
   out_5678742894935130826[305] = 0;
   out_5678742894935130826[306] = 0;
   out_5678742894935130826[307] = 0;
   out_5678742894935130826[308] = 0;
   out_5678742894935130826[309] = 0;
   out_5678742894935130826[310] = 0;
   out_5678742894935130826[311] = 0;
   out_5678742894935130826[312] = 0;
   out_5678742894935130826[313] = 0;
   out_5678742894935130826[314] = 0;
   out_5678742894935130826[315] = 0;
   out_5678742894935130826[316] = 0;
   out_5678742894935130826[317] = 0;
   out_5678742894935130826[318] = 0;
   out_5678742894935130826[319] = 0;
   out_5678742894935130826[320] = 0;
   out_5678742894935130826[321] = 0;
   out_5678742894935130826[322] = 0;
   out_5678742894935130826[323] = 1;
}
void h_4(double *state, double *unused, double *out_6145260995776840779) {
   out_6145260995776840779[0] = state[6] + state[9];
   out_6145260995776840779[1] = state[7] + state[10];
   out_6145260995776840779[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5732467826434230991) {
   out_5732467826434230991[0] = 0;
   out_5732467826434230991[1] = 0;
   out_5732467826434230991[2] = 0;
   out_5732467826434230991[3] = 0;
   out_5732467826434230991[4] = 0;
   out_5732467826434230991[5] = 0;
   out_5732467826434230991[6] = 1;
   out_5732467826434230991[7] = 0;
   out_5732467826434230991[8] = 0;
   out_5732467826434230991[9] = 1;
   out_5732467826434230991[10] = 0;
   out_5732467826434230991[11] = 0;
   out_5732467826434230991[12] = 0;
   out_5732467826434230991[13] = 0;
   out_5732467826434230991[14] = 0;
   out_5732467826434230991[15] = 0;
   out_5732467826434230991[16] = 0;
   out_5732467826434230991[17] = 0;
   out_5732467826434230991[18] = 0;
   out_5732467826434230991[19] = 0;
   out_5732467826434230991[20] = 0;
   out_5732467826434230991[21] = 0;
   out_5732467826434230991[22] = 0;
   out_5732467826434230991[23] = 0;
   out_5732467826434230991[24] = 0;
   out_5732467826434230991[25] = 1;
   out_5732467826434230991[26] = 0;
   out_5732467826434230991[27] = 0;
   out_5732467826434230991[28] = 1;
   out_5732467826434230991[29] = 0;
   out_5732467826434230991[30] = 0;
   out_5732467826434230991[31] = 0;
   out_5732467826434230991[32] = 0;
   out_5732467826434230991[33] = 0;
   out_5732467826434230991[34] = 0;
   out_5732467826434230991[35] = 0;
   out_5732467826434230991[36] = 0;
   out_5732467826434230991[37] = 0;
   out_5732467826434230991[38] = 0;
   out_5732467826434230991[39] = 0;
   out_5732467826434230991[40] = 0;
   out_5732467826434230991[41] = 0;
   out_5732467826434230991[42] = 0;
   out_5732467826434230991[43] = 0;
   out_5732467826434230991[44] = 1;
   out_5732467826434230991[45] = 0;
   out_5732467826434230991[46] = 0;
   out_5732467826434230991[47] = 1;
   out_5732467826434230991[48] = 0;
   out_5732467826434230991[49] = 0;
   out_5732467826434230991[50] = 0;
   out_5732467826434230991[51] = 0;
   out_5732467826434230991[52] = 0;
   out_5732467826434230991[53] = 0;
}
void h_10(double *state, double *unused, double *out_6824752835594720518) {
   out_6824752835594720518[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6824752835594720518[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6824752835594720518[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7940938670677774578) {
   out_7940938670677774578[0] = 0;
   out_7940938670677774578[1] = 9.8100000000000005*cos(state[1]);
   out_7940938670677774578[2] = 0;
   out_7940938670677774578[3] = 0;
   out_7940938670677774578[4] = -state[8];
   out_7940938670677774578[5] = state[7];
   out_7940938670677774578[6] = 0;
   out_7940938670677774578[7] = state[5];
   out_7940938670677774578[8] = -state[4];
   out_7940938670677774578[9] = 0;
   out_7940938670677774578[10] = 0;
   out_7940938670677774578[11] = 0;
   out_7940938670677774578[12] = 1;
   out_7940938670677774578[13] = 0;
   out_7940938670677774578[14] = 0;
   out_7940938670677774578[15] = 1;
   out_7940938670677774578[16] = 0;
   out_7940938670677774578[17] = 0;
   out_7940938670677774578[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7940938670677774578[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7940938670677774578[20] = 0;
   out_7940938670677774578[21] = state[8];
   out_7940938670677774578[22] = 0;
   out_7940938670677774578[23] = -state[6];
   out_7940938670677774578[24] = -state[5];
   out_7940938670677774578[25] = 0;
   out_7940938670677774578[26] = state[3];
   out_7940938670677774578[27] = 0;
   out_7940938670677774578[28] = 0;
   out_7940938670677774578[29] = 0;
   out_7940938670677774578[30] = 0;
   out_7940938670677774578[31] = 1;
   out_7940938670677774578[32] = 0;
   out_7940938670677774578[33] = 0;
   out_7940938670677774578[34] = 1;
   out_7940938670677774578[35] = 0;
   out_7940938670677774578[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7940938670677774578[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7940938670677774578[38] = 0;
   out_7940938670677774578[39] = -state[7];
   out_7940938670677774578[40] = state[6];
   out_7940938670677774578[41] = 0;
   out_7940938670677774578[42] = state[4];
   out_7940938670677774578[43] = -state[3];
   out_7940938670677774578[44] = 0;
   out_7940938670677774578[45] = 0;
   out_7940938670677774578[46] = 0;
   out_7940938670677774578[47] = 0;
   out_7940938670677774578[48] = 0;
   out_7940938670677774578[49] = 0;
   out_7940938670677774578[50] = 1;
   out_7940938670677774578[51] = 0;
   out_7940938670677774578[52] = 0;
   out_7940938670677774578[53] = 1;
}
void h_13(double *state, double *unused, double *out_6290516231272097651) {
   out_6290516231272097651[0] = state[3];
   out_6290516231272097651[1] = state[4];
   out_6290516231272097651[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5103645038958619696) {
   out_5103645038958619696[0] = 0;
   out_5103645038958619696[1] = 0;
   out_5103645038958619696[2] = 0;
   out_5103645038958619696[3] = 1;
   out_5103645038958619696[4] = 0;
   out_5103645038958619696[5] = 0;
   out_5103645038958619696[6] = 0;
   out_5103645038958619696[7] = 0;
   out_5103645038958619696[8] = 0;
   out_5103645038958619696[9] = 0;
   out_5103645038958619696[10] = 0;
   out_5103645038958619696[11] = 0;
   out_5103645038958619696[12] = 0;
   out_5103645038958619696[13] = 0;
   out_5103645038958619696[14] = 0;
   out_5103645038958619696[15] = 0;
   out_5103645038958619696[16] = 0;
   out_5103645038958619696[17] = 0;
   out_5103645038958619696[18] = 0;
   out_5103645038958619696[19] = 0;
   out_5103645038958619696[20] = 0;
   out_5103645038958619696[21] = 0;
   out_5103645038958619696[22] = 1;
   out_5103645038958619696[23] = 0;
   out_5103645038958619696[24] = 0;
   out_5103645038958619696[25] = 0;
   out_5103645038958619696[26] = 0;
   out_5103645038958619696[27] = 0;
   out_5103645038958619696[28] = 0;
   out_5103645038958619696[29] = 0;
   out_5103645038958619696[30] = 0;
   out_5103645038958619696[31] = 0;
   out_5103645038958619696[32] = 0;
   out_5103645038958619696[33] = 0;
   out_5103645038958619696[34] = 0;
   out_5103645038958619696[35] = 0;
   out_5103645038958619696[36] = 0;
   out_5103645038958619696[37] = 0;
   out_5103645038958619696[38] = 0;
   out_5103645038958619696[39] = 0;
   out_5103645038958619696[40] = 0;
   out_5103645038958619696[41] = 1;
   out_5103645038958619696[42] = 0;
   out_5103645038958619696[43] = 0;
   out_5103645038958619696[44] = 0;
   out_5103645038958619696[45] = 0;
   out_5103645038958619696[46] = 0;
   out_5103645038958619696[47] = 0;
   out_5103645038958619696[48] = 0;
   out_5103645038958619696[49] = 0;
   out_5103645038958619696[50] = 0;
   out_5103645038958619696[51] = 0;
   out_5103645038958619696[52] = 0;
   out_5103645038958619696[53] = 0;
}
void h_14(double *state, double *unused, double *out_3423869556100071950) {
   out_3423869556100071950[0] = state[6];
   out_3423869556100071950[1] = state[7];
   out_3423869556100071950[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8751035390935836096) {
   out_8751035390935836096[0] = 0;
   out_8751035390935836096[1] = 0;
   out_8751035390935836096[2] = 0;
   out_8751035390935836096[3] = 0;
   out_8751035390935836096[4] = 0;
   out_8751035390935836096[5] = 0;
   out_8751035390935836096[6] = 1;
   out_8751035390935836096[7] = 0;
   out_8751035390935836096[8] = 0;
   out_8751035390935836096[9] = 0;
   out_8751035390935836096[10] = 0;
   out_8751035390935836096[11] = 0;
   out_8751035390935836096[12] = 0;
   out_8751035390935836096[13] = 0;
   out_8751035390935836096[14] = 0;
   out_8751035390935836096[15] = 0;
   out_8751035390935836096[16] = 0;
   out_8751035390935836096[17] = 0;
   out_8751035390935836096[18] = 0;
   out_8751035390935836096[19] = 0;
   out_8751035390935836096[20] = 0;
   out_8751035390935836096[21] = 0;
   out_8751035390935836096[22] = 0;
   out_8751035390935836096[23] = 0;
   out_8751035390935836096[24] = 0;
   out_8751035390935836096[25] = 1;
   out_8751035390935836096[26] = 0;
   out_8751035390935836096[27] = 0;
   out_8751035390935836096[28] = 0;
   out_8751035390935836096[29] = 0;
   out_8751035390935836096[30] = 0;
   out_8751035390935836096[31] = 0;
   out_8751035390935836096[32] = 0;
   out_8751035390935836096[33] = 0;
   out_8751035390935836096[34] = 0;
   out_8751035390935836096[35] = 0;
   out_8751035390935836096[36] = 0;
   out_8751035390935836096[37] = 0;
   out_8751035390935836096[38] = 0;
   out_8751035390935836096[39] = 0;
   out_8751035390935836096[40] = 0;
   out_8751035390935836096[41] = 0;
   out_8751035390935836096[42] = 0;
   out_8751035390935836096[43] = 0;
   out_8751035390935836096[44] = 1;
   out_8751035390935836096[45] = 0;
   out_8751035390935836096[46] = 0;
   out_8751035390935836096[47] = 0;
   out_8751035390935836096[48] = 0;
   out_8751035390935836096[49] = 0;
   out_8751035390935836096[50] = 0;
   out_8751035390935836096[51] = 0;
   out_8751035390935836096[52] = 0;
   out_8751035390935836096[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_3810267263752778943) {
  err_fun(nom_x, delta_x, out_3810267263752778943);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_632538192409682754) {
  inv_err_fun(nom_x, true_x, out_632538192409682754);
}
void pose_H_mod_fun(double *state, double *out_3848548232734166939) {
  H_mod_fun(state, out_3848548232734166939);
}
void pose_f_fun(double *state, double dt, double *out_5499093869627151809) {
  f_fun(state,  dt, out_5499093869627151809);
}
void pose_F_fun(double *state, double dt, double *out_5678742894935130826) {
  F_fun(state,  dt, out_5678742894935130826);
}
void pose_h_4(double *state, double *unused, double *out_6145260995776840779) {
  h_4(state, unused, out_6145260995776840779);
}
void pose_H_4(double *state, double *unused, double *out_5732467826434230991) {
  H_4(state, unused, out_5732467826434230991);
}
void pose_h_10(double *state, double *unused, double *out_6824752835594720518) {
  h_10(state, unused, out_6824752835594720518);
}
void pose_H_10(double *state, double *unused, double *out_7940938670677774578) {
  H_10(state, unused, out_7940938670677774578);
}
void pose_h_13(double *state, double *unused, double *out_6290516231272097651) {
  h_13(state, unused, out_6290516231272097651);
}
void pose_H_13(double *state, double *unused, double *out_5103645038958619696) {
  H_13(state, unused, out_5103645038958619696);
}
void pose_h_14(double *state, double *unused, double *out_3423869556100071950) {
  h_14(state, unused, out_3423869556100071950);
}
void pose_H_14(double *state, double *unused, double *out_8751035390935836096) {
  H_14(state, unused, out_8751035390935836096);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
