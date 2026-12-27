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
void err_fun(double *nom_x, double *delta_x, double *out_5860619903036739440) {
   out_5860619903036739440[0] = delta_x[0] + nom_x[0];
   out_5860619903036739440[1] = delta_x[1] + nom_x[1];
   out_5860619903036739440[2] = delta_x[2] + nom_x[2];
   out_5860619903036739440[3] = delta_x[3] + nom_x[3];
   out_5860619903036739440[4] = delta_x[4] + nom_x[4];
   out_5860619903036739440[5] = delta_x[5] + nom_x[5];
   out_5860619903036739440[6] = delta_x[6] + nom_x[6];
   out_5860619903036739440[7] = delta_x[7] + nom_x[7];
   out_5860619903036739440[8] = delta_x[8] + nom_x[8];
   out_5860619903036739440[9] = delta_x[9] + nom_x[9];
   out_5860619903036739440[10] = delta_x[10] + nom_x[10];
   out_5860619903036739440[11] = delta_x[11] + nom_x[11];
   out_5860619903036739440[12] = delta_x[12] + nom_x[12];
   out_5860619903036739440[13] = delta_x[13] + nom_x[13];
   out_5860619903036739440[14] = delta_x[14] + nom_x[14];
   out_5860619903036739440[15] = delta_x[15] + nom_x[15];
   out_5860619903036739440[16] = delta_x[16] + nom_x[16];
   out_5860619903036739440[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5746397642357451347) {
   out_5746397642357451347[0] = -nom_x[0] + true_x[0];
   out_5746397642357451347[1] = -nom_x[1] + true_x[1];
   out_5746397642357451347[2] = -nom_x[2] + true_x[2];
   out_5746397642357451347[3] = -nom_x[3] + true_x[3];
   out_5746397642357451347[4] = -nom_x[4] + true_x[4];
   out_5746397642357451347[5] = -nom_x[5] + true_x[5];
   out_5746397642357451347[6] = -nom_x[6] + true_x[6];
   out_5746397642357451347[7] = -nom_x[7] + true_x[7];
   out_5746397642357451347[8] = -nom_x[8] + true_x[8];
   out_5746397642357451347[9] = -nom_x[9] + true_x[9];
   out_5746397642357451347[10] = -nom_x[10] + true_x[10];
   out_5746397642357451347[11] = -nom_x[11] + true_x[11];
   out_5746397642357451347[12] = -nom_x[12] + true_x[12];
   out_5746397642357451347[13] = -nom_x[13] + true_x[13];
   out_5746397642357451347[14] = -nom_x[14] + true_x[14];
   out_5746397642357451347[15] = -nom_x[15] + true_x[15];
   out_5746397642357451347[16] = -nom_x[16] + true_x[16];
   out_5746397642357451347[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8823990511703315812) {
   out_8823990511703315812[0] = 1.0;
   out_8823990511703315812[1] = 0.0;
   out_8823990511703315812[2] = 0.0;
   out_8823990511703315812[3] = 0.0;
   out_8823990511703315812[4] = 0.0;
   out_8823990511703315812[5] = 0.0;
   out_8823990511703315812[6] = 0.0;
   out_8823990511703315812[7] = 0.0;
   out_8823990511703315812[8] = 0.0;
   out_8823990511703315812[9] = 0.0;
   out_8823990511703315812[10] = 0.0;
   out_8823990511703315812[11] = 0.0;
   out_8823990511703315812[12] = 0.0;
   out_8823990511703315812[13] = 0.0;
   out_8823990511703315812[14] = 0.0;
   out_8823990511703315812[15] = 0.0;
   out_8823990511703315812[16] = 0.0;
   out_8823990511703315812[17] = 0.0;
   out_8823990511703315812[18] = 0.0;
   out_8823990511703315812[19] = 1.0;
   out_8823990511703315812[20] = 0.0;
   out_8823990511703315812[21] = 0.0;
   out_8823990511703315812[22] = 0.0;
   out_8823990511703315812[23] = 0.0;
   out_8823990511703315812[24] = 0.0;
   out_8823990511703315812[25] = 0.0;
   out_8823990511703315812[26] = 0.0;
   out_8823990511703315812[27] = 0.0;
   out_8823990511703315812[28] = 0.0;
   out_8823990511703315812[29] = 0.0;
   out_8823990511703315812[30] = 0.0;
   out_8823990511703315812[31] = 0.0;
   out_8823990511703315812[32] = 0.0;
   out_8823990511703315812[33] = 0.0;
   out_8823990511703315812[34] = 0.0;
   out_8823990511703315812[35] = 0.0;
   out_8823990511703315812[36] = 0.0;
   out_8823990511703315812[37] = 0.0;
   out_8823990511703315812[38] = 1.0;
   out_8823990511703315812[39] = 0.0;
   out_8823990511703315812[40] = 0.0;
   out_8823990511703315812[41] = 0.0;
   out_8823990511703315812[42] = 0.0;
   out_8823990511703315812[43] = 0.0;
   out_8823990511703315812[44] = 0.0;
   out_8823990511703315812[45] = 0.0;
   out_8823990511703315812[46] = 0.0;
   out_8823990511703315812[47] = 0.0;
   out_8823990511703315812[48] = 0.0;
   out_8823990511703315812[49] = 0.0;
   out_8823990511703315812[50] = 0.0;
   out_8823990511703315812[51] = 0.0;
   out_8823990511703315812[52] = 0.0;
   out_8823990511703315812[53] = 0.0;
   out_8823990511703315812[54] = 0.0;
   out_8823990511703315812[55] = 0.0;
   out_8823990511703315812[56] = 0.0;
   out_8823990511703315812[57] = 1.0;
   out_8823990511703315812[58] = 0.0;
   out_8823990511703315812[59] = 0.0;
   out_8823990511703315812[60] = 0.0;
   out_8823990511703315812[61] = 0.0;
   out_8823990511703315812[62] = 0.0;
   out_8823990511703315812[63] = 0.0;
   out_8823990511703315812[64] = 0.0;
   out_8823990511703315812[65] = 0.0;
   out_8823990511703315812[66] = 0.0;
   out_8823990511703315812[67] = 0.0;
   out_8823990511703315812[68] = 0.0;
   out_8823990511703315812[69] = 0.0;
   out_8823990511703315812[70] = 0.0;
   out_8823990511703315812[71] = 0.0;
   out_8823990511703315812[72] = 0.0;
   out_8823990511703315812[73] = 0.0;
   out_8823990511703315812[74] = 0.0;
   out_8823990511703315812[75] = 0.0;
   out_8823990511703315812[76] = 1.0;
   out_8823990511703315812[77] = 0.0;
   out_8823990511703315812[78] = 0.0;
   out_8823990511703315812[79] = 0.0;
   out_8823990511703315812[80] = 0.0;
   out_8823990511703315812[81] = 0.0;
   out_8823990511703315812[82] = 0.0;
   out_8823990511703315812[83] = 0.0;
   out_8823990511703315812[84] = 0.0;
   out_8823990511703315812[85] = 0.0;
   out_8823990511703315812[86] = 0.0;
   out_8823990511703315812[87] = 0.0;
   out_8823990511703315812[88] = 0.0;
   out_8823990511703315812[89] = 0.0;
   out_8823990511703315812[90] = 0.0;
   out_8823990511703315812[91] = 0.0;
   out_8823990511703315812[92] = 0.0;
   out_8823990511703315812[93] = 0.0;
   out_8823990511703315812[94] = 0.0;
   out_8823990511703315812[95] = 1.0;
   out_8823990511703315812[96] = 0.0;
   out_8823990511703315812[97] = 0.0;
   out_8823990511703315812[98] = 0.0;
   out_8823990511703315812[99] = 0.0;
   out_8823990511703315812[100] = 0.0;
   out_8823990511703315812[101] = 0.0;
   out_8823990511703315812[102] = 0.0;
   out_8823990511703315812[103] = 0.0;
   out_8823990511703315812[104] = 0.0;
   out_8823990511703315812[105] = 0.0;
   out_8823990511703315812[106] = 0.0;
   out_8823990511703315812[107] = 0.0;
   out_8823990511703315812[108] = 0.0;
   out_8823990511703315812[109] = 0.0;
   out_8823990511703315812[110] = 0.0;
   out_8823990511703315812[111] = 0.0;
   out_8823990511703315812[112] = 0.0;
   out_8823990511703315812[113] = 0.0;
   out_8823990511703315812[114] = 1.0;
   out_8823990511703315812[115] = 0.0;
   out_8823990511703315812[116] = 0.0;
   out_8823990511703315812[117] = 0.0;
   out_8823990511703315812[118] = 0.0;
   out_8823990511703315812[119] = 0.0;
   out_8823990511703315812[120] = 0.0;
   out_8823990511703315812[121] = 0.0;
   out_8823990511703315812[122] = 0.0;
   out_8823990511703315812[123] = 0.0;
   out_8823990511703315812[124] = 0.0;
   out_8823990511703315812[125] = 0.0;
   out_8823990511703315812[126] = 0.0;
   out_8823990511703315812[127] = 0.0;
   out_8823990511703315812[128] = 0.0;
   out_8823990511703315812[129] = 0.0;
   out_8823990511703315812[130] = 0.0;
   out_8823990511703315812[131] = 0.0;
   out_8823990511703315812[132] = 0.0;
   out_8823990511703315812[133] = 1.0;
   out_8823990511703315812[134] = 0.0;
   out_8823990511703315812[135] = 0.0;
   out_8823990511703315812[136] = 0.0;
   out_8823990511703315812[137] = 0.0;
   out_8823990511703315812[138] = 0.0;
   out_8823990511703315812[139] = 0.0;
   out_8823990511703315812[140] = 0.0;
   out_8823990511703315812[141] = 0.0;
   out_8823990511703315812[142] = 0.0;
   out_8823990511703315812[143] = 0.0;
   out_8823990511703315812[144] = 0.0;
   out_8823990511703315812[145] = 0.0;
   out_8823990511703315812[146] = 0.0;
   out_8823990511703315812[147] = 0.0;
   out_8823990511703315812[148] = 0.0;
   out_8823990511703315812[149] = 0.0;
   out_8823990511703315812[150] = 0.0;
   out_8823990511703315812[151] = 0.0;
   out_8823990511703315812[152] = 1.0;
   out_8823990511703315812[153] = 0.0;
   out_8823990511703315812[154] = 0.0;
   out_8823990511703315812[155] = 0.0;
   out_8823990511703315812[156] = 0.0;
   out_8823990511703315812[157] = 0.0;
   out_8823990511703315812[158] = 0.0;
   out_8823990511703315812[159] = 0.0;
   out_8823990511703315812[160] = 0.0;
   out_8823990511703315812[161] = 0.0;
   out_8823990511703315812[162] = 0.0;
   out_8823990511703315812[163] = 0.0;
   out_8823990511703315812[164] = 0.0;
   out_8823990511703315812[165] = 0.0;
   out_8823990511703315812[166] = 0.0;
   out_8823990511703315812[167] = 0.0;
   out_8823990511703315812[168] = 0.0;
   out_8823990511703315812[169] = 0.0;
   out_8823990511703315812[170] = 0.0;
   out_8823990511703315812[171] = 1.0;
   out_8823990511703315812[172] = 0.0;
   out_8823990511703315812[173] = 0.0;
   out_8823990511703315812[174] = 0.0;
   out_8823990511703315812[175] = 0.0;
   out_8823990511703315812[176] = 0.0;
   out_8823990511703315812[177] = 0.0;
   out_8823990511703315812[178] = 0.0;
   out_8823990511703315812[179] = 0.0;
   out_8823990511703315812[180] = 0.0;
   out_8823990511703315812[181] = 0.0;
   out_8823990511703315812[182] = 0.0;
   out_8823990511703315812[183] = 0.0;
   out_8823990511703315812[184] = 0.0;
   out_8823990511703315812[185] = 0.0;
   out_8823990511703315812[186] = 0.0;
   out_8823990511703315812[187] = 0.0;
   out_8823990511703315812[188] = 0.0;
   out_8823990511703315812[189] = 0.0;
   out_8823990511703315812[190] = 1.0;
   out_8823990511703315812[191] = 0.0;
   out_8823990511703315812[192] = 0.0;
   out_8823990511703315812[193] = 0.0;
   out_8823990511703315812[194] = 0.0;
   out_8823990511703315812[195] = 0.0;
   out_8823990511703315812[196] = 0.0;
   out_8823990511703315812[197] = 0.0;
   out_8823990511703315812[198] = 0.0;
   out_8823990511703315812[199] = 0.0;
   out_8823990511703315812[200] = 0.0;
   out_8823990511703315812[201] = 0.0;
   out_8823990511703315812[202] = 0.0;
   out_8823990511703315812[203] = 0.0;
   out_8823990511703315812[204] = 0.0;
   out_8823990511703315812[205] = 0.0;
   out_8823990511703315812[206] = 0.0;
   out_8823990511703315812[207] = 0.0;
   out_8823990511703315812[208] = 0.0;
   out_8823990511703315812[209] = 1.0;
   out_8823990511703315812[210] = 0.0;
   out_8823990511703315812[211] = 0.0;
   out_8823990511703315812[212] = 0.0;
   out_8823990511703315812[213] = 0.0;
   out_8823990511703315812[214] = 0.0;
   out_8823990511703315812[215] = 0.0;
   out_8823990511703315812[216] = 0.0;
   out_8823990511703315812[217] = 0.0;
   out_8823990511703315812[218] = 0.0;
   out_8823990511703315812[219] = 0.0;
   out_8823990511703315812[220] = 0.0;
   out_8823990511703315812[221] = 0.0;
   out_8823990511703315812[222] = 0.0;
   out_8823990511703315812[223] = 0.0;
   out_8823990511703315812[224] = 0.0;
   out_8823990511703315812[225] = 0.0;
   out_8823990511703315812[226] = 0.0;
   out_8823990511703315812[227] = 0.0;
   out_8823990511703315812[228] = 1.0;
   out_8823990511703315812[229] = 0.0;
   out_8823990511703315812[230] = 0.0;
   out_8823990511703315812[231] = 0.0;
   out_8823990511703315812[232] = 0.0;
   out_8823990511703315812[233] = 0.0;
   out_8823990511703315812[234] = 0.0;
   out_8823990511703315812[235] = 0.0;
   out_8823990511703315812[236] = 0.0;
   out_8823990511703315812[237] = 0.0;
   out_8823990511703315812[238] = 0.0;
   out_8823990511703315812[239] = 0.0;
   out_8823990511703315812[240] = 0.0;
   out_8823990511703315812[241] = 0.0;
   out_8823990511703315812[242] = 0.0;
   out_8823990511703315812[243] = 0.0;
   out_8823990511703315812[244] = 0.0;
   out_8823990511703315812[245] = 0.0;
   out_8823990511703315812[246] = 0.0;
   out_8823990511703315812[247] = 1.0;
   out_8823990511703315812[248] = 0.0;
   out_8823990511703315812[249] = 0.0;
   out_8823990511703315812[250] = 0.0;
   out_8823990511703315812[251] = 0.0;
   out_8823990511703315812[252] = 0.0;
   out_8823990511703315812[253] = 0.0;
   out_8823990511703315812[254] = 0.0;
   out_8823990511703315812[255] = 0.0;
   out_8823990511703315812[256] = 0.0;
   out_8823990511703315812[257] = 0.0;
   out_8823990511703315812[258] = 0.0;
   out_8823990511703315812[259] = 0.0;
   out_8823990511703315812[260] = 0.0;
   out_8823990511703315812[261] = 0.0;
   out_8823990511703315812[262] = 0.0;
   out_8823990511703315812[263] = 0.0;
   out_8823990511703315812[264] = 0.0;
   out_8823990511703315812[265] = 0.0;
   out_8823990511703315812[266] = 1.0;
   out_8823990511703315812[267] = 0.0;
   out_8823990511703315812[268] = 0.0;
   out_8823990511703315812[269] = 0.0;
   out_8823990511703315812[270] = 0.0;
   out_8823990511703315812[271] = 0.0;
   out_8823990511703315812[272] = 0.0;
   out_8823990511703315812[273] = 0.0;
   out_8823990511703315812[274] = 0.0;
   out_8823990511703315812[275] = 0.0;
   out_8823990511703315812[276] = 0.0;
   out_8823990511703315812[277] = 0.0;
   out_8823990511703315812[278] = 0.0;
   out_8823990511703315812[279] = 0.0;
   out_8823990511703315812[280] = 0.0;
   out_8823990511703315812[281] = 0.0;
   out_8823990511703315812[282] = 0.0;
   out_8823990511703315812[283] = 0.0;
   out_8823990511703315812[284] = 0.0;
   out_8823990511703315812[285] = 1.0;
   out_8823990511703315812[286] = 0.0;
   out_8823990511703315812[287] = 0.0;
   out_8823990511703315812[288] = 0.0;
   out_8823990511703315812[289] = 0.0;
   out_8823990511703315812[290] = 0.0;
   out_8823990511703315812[291] = 0.0;
   out_8823990511703315812[292] = 0.0;
   out_8823990511703315812[293] = 0.0;
   out_8823990511703315812[294] = 0.0;
   out_8823990511703315812[295] = 0.0;
   out_8823990511703315812[296] = 0.0;
   out_8823990511703315812[297] = 0.0;
   out_8823990511703315812[298] = 0.0;
   out_8823990511703315812[299] = 0.0;
   out_8823990511703315812[300] = 0.0;
   out_8823990511703315812[301] = 0.0;
   out_8823990511703315812[302] = 0.0;
   out_8823990511703315812[303] = 0.0;
   out_8823990511703315812[304] = 1.0;
   out_8823990511703315812[305] = 0.0;
   out_8823990511703315812[306] = 0.0;
   out_8823990511703315812[307] = 0.0;
   out_8823990511703315812[308] = 0.0;
   out_8823990511703315812[309] = 0.0;
   out_8823990511703315812[310] = 0.0;
   out_8823990511703315812[311] = 0.0;
   out_8823990511703315812[312] = 0.0;
   out_8823990511703315812[313] = 0.0;
   out_8823990511703315812[314] = 0.0;
   out_8823990511703315812[315] = 0.0;
   out_8823990511703315812[316] = 0.0;
   out_8823990511703315812[317] = 0.0;
   out_8823990511703315812[318] = 0.0;
   out_8823990511703315812[319] = 0.0;
   out_8823990511703315812[320] = 0.0;
   out_8823990511703315812[321] = 0.0;
   out_8823990511703315812[322] = 0.0;
   out_8823990511703315812[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8749934740502772612) {
   out_8749934740502772612[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8749934740502772612[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8749934740502772612[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8749934740502772612[3] = dt*state[12] + state[3];
   out_8749934740502772612[4] = dt*state[13] + state[4];
   out_8749934740502772612[5] = dt*state[14] + state[5];
   out_8749934740502772612[6] = state[6];
   out_8749934740502772612[7] = state[7];
   out_8749934740502772612[8] = state[8];
   out_8749934740502772612[9] = state[9];
   out_8749934740502772612[10] = state[10];
   out_8749934740502772612[11] = state[11];
   out_8749934740502772612[12] = state[12];
   out_8749934740502772612[13] = state[13];
   out_8749934740502772612[14] = state[14];
   out_8749934740502772612[15] = state[15];
   out_8749934740502772612[16] = state[16];
   out_8749934740502772612[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8097553980140737865) {
   out_8097553980140737865[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8097553980140737865[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8097553980140737865[2] = 0;
   out_8097553980140737865[3] = 0;
   out_8097553980140737865[4] = 0;
   out_8097553980140737865[5] = 0;
   out_8097553980140737865[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8097553980140737865[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8097553980140737865[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8097553980140737865[9] = 0;
   out_8097553980140737865[10] = 0;
   out_8097553980140737865[11] = 0;
   out_8097553980140737865[12] = 0;
   out_8097553980140737865[13] = 0;
   out_8097553980140737865[14] = 0;
   out_8097553980140737865[15] = 0;
   out_8097553980140737865[16] = 0;
   out_8097553980140737865[17] = 0;
   out_8097553980140737865[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8097553980140737865[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8097553980140737865[20] = 0;
   out_8097553980140737865[21] = 0;
   out_8097553980140737865[22] = 0;
   out_8097553980140737865[23] = 0;
   out_8097553980140737865[24] = 0;
   out_8097553980140737865[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8097553980140737865[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8097553980140737865[27] = 0;
   out_8097553980140737865[28] = 0;
   out_8097553980140737865[29] = 0;
   out_8097553980140737865[30] = 0;
   out_8097553980140737865[31] = 0;
   out_8097553980140737865[32] = 0;
   out_8097553980140737865[33] = 0;
   out_8097553980140737865[34] = 0;
   out_8097553980140737865[35] = 0;
   out_8097553980140737865[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8097553980140737865[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8097553980140737865[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8097553980140737865[39] = 0;
   out_8097553980140737865[40] = 0;
   out_8097553980140737865[41] = 0;
   out_8097553980140737865[42] = 0;
   out_8097553980140737865[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8097553980140737865[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8097553980140737865[45] = 0;
   out_8097553980140737865[46] = 0;
   out_8097553980140737865[47] = 0;
   out_8097553980140737865[48] = 0;
   out_8097553980140737865[49] = 0;
   out_8097553980140737865[50] = 0;
   out_8097553980140737865[51] = 0;
   out_8097553980140737865[52] = 0;
   out_8097553980140737865[53] = 0;
   out_8097553980140737865[54] = 0;
   out_8097553980140737865[55] = 0;
   out_8097553980140737865[56] = 0;
   out_8097553980140737865[57] = 1;
   out_8097553980140737865[58] = 0;
   out_8097553980140737865[59] = 0;
   out_8097553980140737865[60] = 0;
   out_8097553980140737865[61] = 0;
   out_8097553980140737865[62] = 0;
   out_8097553980140737865[63] = 0;
   out_8097553980140737865[64] = 0;
   out_8097553980140737865[65] = 0;
   out_8097553980140737865[66] = dt;
   out_8097553980140737865[67] = 0;
   out_8097553980140737865[68] = 0;
   out_8097553980140737865[69] = 0;
   out_8097553980140737865[70] = 0;
   out_8097553980140737865[71] = 0;
   out_8097553980140737865[72] = 0;
   out_8097553980140737865[73] = 0;
   out_8097553980140737865[74] = 0;
   out_8097553980140737865[75] = 0;
   out_8097553980140737865[76] = 1;
   out_8097553980140737865[77] = 0;
   out_8097553980140737865[78] = 0;
   out_8097553980140737865[79] = 0;
   out_8097553980140737865[80] = 0;
   out_8097553980140737865[81] = 0;
   out_8097553980140737865[82] = 0;
   out_8097553980140737865[83] = 0;
   out_8097553980140737865[84] = 0;
   out_8097553980140737865[85] = dt;
   out_8097553980140737865[86] = 0;
   out_8097553980140737865[87] = 0;
   out_8097553980140737865[88] = 0;
   out_8097553980140737865[89] = 0;
   out_8097553980140737865[90] = 0;
   out_8097553980140737865[91] = 0;
   out_8097553980140737865[92] = 0;
   out_8097553980140737865[93] = 0;
   out_8097553980140737865[94] = 0;
   out_8097553980140737865[95] = 1;
   out_8097553980140737865[96] = 0;
   out_8097553980140737865[97] = 0;
   out_8097553980140737865[98] = 0;
   out_8097553980140737865[99] = 0;
   out_8097553980140737865[100] = 0;
   out_8097553980140737865[101] = 0;
   out_8097553980140737865[102] = 0;
   out_8097553980140737865[103] = 0;
   out_8097553980140737865[104] = dt;
   out_8097553980140737865[105] = 0;
   out_8097553980140737865[106] = 0;
   out_8097553980140737865[107] = 0;
   out_8097553980140737865[108] = 0;
   out_8097553980140737865[109] = 0;
   out_8097553980140737865[110] = 0;
   out_8097553980140737865[111] = 0;
   out_8097553980140737865[112] = 0;
   out_8097553980140737865[113] = 0;
   out_8097553980140737865[114] = 1;
   out_8097553980140737865[115] = 0;
   out_8097553980140737865[116] = 0;
   out_8097553980140737865[117] = 0;
   out_8097553980140737865[118] = 0;
   out_8097553980140737865[119] = 0;
   out_8097553980140737865[120] = 0;
   out_8097553980140737865[121] = 0;
   out_8097553980140737865[122] = 0;
   out_8097553980140737865[123] = 0;
   out_8097553980140737865[124] = 0;
   out_8097553980140737865[125] = 0;
   out_8097553980140737865[126] = 0;
   out_8097553980140737865[127] = 0;
   out_8097553980140737865[128] = 0;
   out_8097553980140737865[129] = 0;
   out_8097553980140737865[130] = 0;
   out_8097553980140737865[131] = 0;
   out_8097553980140737865[132] = 0;
   out_8097553980140737865[133] = 1;
   out_8097553980140737865[134] = 0;
   out_8097553980140737865[135] = 0;
   out_8097553980140737865[136] = 0;
   out_8097553980140737865[137] = 0;
   out_8097553980140737865[138] = 0;
   out_8097553980140737865[139] = 0;
   out_8097553980140737865[140] = 0;
   out_8097553980140737865[141] = 0;
   out_8097553980140737865[142] = 0;
   out_8097553980140737865[143] = 0;
   out_8097553980140737865[144] = 0;
   out_8097553980140737865[145] = 0;
   out_8097553980140737865[146] = 0;
   out_8097553980140737865[147] = 0;
   out_8097553980140737865[148] = 0;
   out_8097553980140737865[149] = 0;
   out_8097553980140737865[150] = 0;
   out_8097553980140737865[151] = 0;
   out_8097553980140737865[152] = 1;
   out_8097553980140737865[153] = 0;
   out_8097553980140737865[154] = 0;
   out_8097553980140737865[155] = 0;
   out_8097553980140737865[156] = 0;
   out_8097553980140737865[157] = 0;
   out_8097553980140737865[158] = 0;
   out_8097553980140737865[159] = 0;
   out_8097553980140737865[160] = 0;
   out_8097553980140737865[161] = 0;
   out_8097553980140737865[162] = 0;
   out_8097553980140737865[163] = 0;
   out_8097553980140737865[164] = 0;
   out_8097553980140737865[165] = 0;
   out_8097553980140737865[166] = 0;
   out_8097553980140737865[167] = 0;
   out_8097553980140737865[168] = 0;
   out_8097553980140737865[169] = 0;
   out_8097553980140737865[170] = 0;
   out_8097553980140737865[171] = 1;
   out_8097553980140737865[172] = 0;
   out_8097553980140737865[173] = 0;
   out_8097553980140737865[174] = 0;
   out_8097553980140737865[175] = 0;
   out_8097553980140737865[176] = 0;
   out_8097553980140737865[177] = 0;
   out_8097553980140737865[178] = 0;
   out_8097553980140737865[179] = 0;
   out_8097553980140737865[180] = 0;
   out_8097553980140737865[181] = 0;
   out_8097553980140737865[182] = 0;
   out_8097553980140737865[183] = 0;
   out_8097553980140737865[184] = 0;
   out_8097553980140737865[185] = 0;
   out_8097553980140737865[186] = 0;
   out_8097553980140737865[187] = 0;
   out_8097553980140737865[188] = 0;
   out_8097553980140737865[189] = 0;
   out_8097553980140737865[190] = 1;
   out_8097553980140737865[191] = 0;
   out_8097553980140737865[192] = 0;
   out_8097553980140737865[193] = 0;
   out_8097553980140737865[194] = 0;
   out_8097553980140737865[195] = 0;
   out_8097553980140737865[196] = 0;
   out_8097553980140737865[197] = 0;
   out_8097553980140737865[198] = 0;
   out_8097553980140737865[199] = 0;
   out_8097553980140737865[200] = 0;
   out_8097553980140737865[201] = 0;
   out_8097553980140737865[202] = 0;
   out_8097553980140737865[203] = 0;
   out_8097553980140737865[204] = 0;
   out_8097553980140737865[205] = 0;
   out_8097553980140737865[206] = 0;
   out_8097553980140737865[207] = 0;
   out_8097553980140737865[208] = 0;
   out_8097553980140737865[209] = 1;
   out_8097553980140737865[210] = 0;
   out_8097553980140737865[211] = 0;
   out_8097553980140737865[212] = 0;
   out_8097553980140737865[213] = 0;
   out_8097553980140737865[214] = 0;
   out_8097553980140737865[215] = 0;
   out_8097553980140737865[216] = 0;
   out_8097553980140737865[217] = 0;
   out_8097553980140737865[218] = 0;
   out_8097553980140737865[219] = 0;
   out_8097553980140737865[220] = 0;
   out_8097553980140737865[221] = 0;
   out_8097553980140737865[222] = 0;
   out_8097553980140737865[223] = 0;
   out_8097553980140737865[224] = 0;
   out_8097553980140737865[225] = 0;
   out_8097553980140737865[226] = 0;
   out_8097553980140737865[227] = 0;
   out_8097553980140737865[228] = 1;
   out_8097553980140737865[229] = 0;
   out_8097553980140737865[230] = 0;
   out_8097553980140737865[231] = 0;
   out_8097553980140737865[232] = 0;
   out_8097553980140737865[233] = 0;
   out_8097553980140737865[234] = 0;
   out_8097553980140737865[235] = 0;
   out_8097553980140737865[236] = 0;
   out_8097553980140737865[237] = 0;
   out_8097553980140737865[238] = 0;
   out_8097553980140737865[239] = 0;
   out_8097553980140737865[240] = 0;
   out_8097553980140737865[241] = 0;
   out_8097553980140737865[242] = 0;
   out_8097553980140737865[243] = 0;
   out_8097553980140737865[244] = 0;
   out_8097553980140737865[245] = 0;
   out_8097553980140737865[246] = 0;
   out_8097553980140737865[247] = 1;
   out_8097553980140737865[248] = 0;
   out_8097553980140737865[249] = 0;
   out_8097553980140737865[250] = 0;
   out_8097553980140737865[251] = 0;
   out_8097553980140737865[252] = 0;
   out_8097553980140737865[253] = 0;
   out_8097553980140737865[254] = 0;
   out_8097553980140737865[255] = 0;
   out_8097553980140737865[256] = 0;
   out_8097553980140737865[257] = 0;
   out_8097553980140737865[258] = 0;
   out_8097553980140737865[259] = 0;
   out_8097553980140737865[260] = 0;
   out_8097553980140737865[261] = 0;
   out_8097553980140737865[262] = 0;
   out_8097553980140737865[263] = 0;
   out_8097553980140737865[264] = 0;
   out_8097553980140737865[265] = 0;
   out_8097553980140737865[266] = 1;
   out_8097553980140737865[267] = 0;
   out_8097553980140737865[268] = 0;
   out_8097553980140737865[269] = 0;
   out_8097553980140737865[270] = 0;
   out_8097553980140737865[271] = 0;
   out_8097553980140737865[272] = 0;
   out_8097553980140737865[273] = 0;
   out_8097553980140737865[274] = 0;
   out_8097553980140737865[275] = 0;
   out_8097553980140737865[276] = 0;
   out_8097553980140737865[277] = 0;
   out_8097553980140737865[278] = 0;
   out_8097553980140737865[279] = 0;
   out_8097553980140737865[280] = 0;
   out_8097553980140737865[281] = 0;
   out_8097553980140737865[282] = 0;
   out_8097553980140737865[283] = 0;
   out_8097553980140737865[284] = 0;
   out_8097553980140737865[285] = 1;
   out_8097553980140737865[286] = 0;
   out_8097553980140737865[287] = 0;
   out_8097553980140737865[288] = 0;
   out_8097553980140737865[289] = 0;
   out_8097553980140737865[290] = 0;
   out_8097553980140737865[291] = 0;
   out_8097553980140737865[292] = 0;
   out_8097553980140737865[293] = 0;
   out_8097553980140737865[294] = 0;
   out_8097553980140737865[295] = 0;
   out_8097553980140737865[296] = 0;
   out_8097553980140737865[297] = 0;
   out_8097553980140737865[298] = 0;
   out_8097553980140737865[299] = 0;
   out_8097553980140737865[300] = 0;
   out_8097553980140737865[301] = 0;
   out_8097553980140737865[302] = 0;
   out_8097553980140737865[303] = 0;
   out_8097553980140737865[304] = 1;
   out_8097553980140737865[305] = 0;
   out_8097553980140737865[306] = 0;
   out_8097553980140737865[307] = 0;
   out_8097553980140737865[308] = 0;
   out_8097553980140737865[309] = 0;
   out_8097553980140737865[310] = 0;
   out_8097553980140737865[311] = 0;
   out_8097553980140737865[312] = 0;
   out_8097553980140737865[313] = 0;
   out_8097553980140737865[314] = 0;
   out_8097553980140737865[315] = 0;
   out_8097553980140737865[316] = 0;
   out_8097553980140737865[317] = 0;
   out_8097553980140737865[318] = 0;
   out_8097553980140737865[319] = 0;
   out_8097553980140737865[320] = 0;
   out_8097553980140737865[321] = 0;
   out_8097553980140737865[322] = 0;
   out_8097553980140737865[323] = 1;
}
void h_4(double *state, double *unused, double *out_8792081436697778339) {
   out_8792081436697778339[0] = state[6] + state[9];
   out_8792081436697778339[1] = state[7] + state[10];
   out_8792081436697778339[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8069829509648603205) {
   out_8069829509648603205[0] = 0;
   out_8069829509648603205[1] = 0;
   out_8069829509648603205[2] = 0;
   out_8069829509648603205[3] = 0;
   out_8069829509648603205[4] = 0;
   out_8069829509648603205[5] = 0;
   out_8069829509648603205[6] = 1;
   out_8069829509648603205[7] = 0;
   out_8069829509648603205[8] = 0;
   out_8069829509648603205[9] = 1;
   out_8069829509648603205[10] = 0;
   out_8069829509648603205[11] = 0;
   out_8069829509648603205[12] = 0;
   out_8069829509648603205[13] = 0;
   out_8069829509648603205[14] = 0;
   out_8069829509648603205[15] = 0;
   out_8069829509648603205[16] = 0;
   out_8069829509648603205[17] = 0;
   out_8069829509648603205[18] = 0;
   out_8069829509648603205[19] = 0;
   out_8069829509648603205[20] = 0;
   out_8069829509648603205[21] = 0;
   out_8069829509648603205[22] = 0;
   out_8069829509648603205[23] = 0;
   out_8069829509648603205[24] = 0;
   out_8069829509648603205[25] = 1;
   out_8069829509648603205[26] = 0;
   out_8069829509648603205[27] = 0;
   out_8069829509648603205[28] = 1;
   out_8069829509648603205[29] = 0;
   out_8069829509648603205[30] = 0;
   out_8069829509648603205[31] = 0;
   out_8069829509648603205[32] = 0;
   out_8069829509648603205[33] = 0;
   out_8069829509648603205[34] = 0;
   out_8069829509648603205[35] = 0;
   out_8069829509648603205[36] = 0;
   out_8069829509648603205[37] = 0;
   out_8069829509648603205[38] = 0;
   out_8069829509648603205[39] = 0;
   out_8069829509648603205[40] = 0;
   out_8069829509648603205[41] = 0;
   out_8069829509648603205[42] = 0;
   out_8069829509648603205[43] = 0;
   out_8069829509648603205[44] = 1;
   out_8069829509648603205[45] = 0;
   out_8069829509648603205[46] = 0;
   out_8069829509648603205[47] = 1;
   out_8069829509648603205[48] = 0;
   out_8069829509648603205[49] = 0;
   out_8069829509648603205[50] = 0;
   out_8069829509648603205[51] = 0;
   out_8069829509648603205[52] = 0;
   out_8069829509648603205[53] = 0;
}
void h_10(double *state, double *unused, double *out_2724138611660753529) {
   out_2724138611660753529[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2724138611660753529[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2724138611660753529[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5729602725894498977) {
   out_5729602725894498977[0] = 0;
   out_5729602725894498977[1] = 9.8100000000000005*cos(state[1]);
   out_5729602725894498977[2] = 0;
   out_5729602725894498977[3] = 0;
   out_5729602725894498977[4] = -state[8];
   out_5729602725894498977[5] = state[7];
   out_5729602725894498977[6] = 0;
   out_5729602725894498977[7] = state[5];
   out_5729602725894498977[8] = -state[4];
   out_5729602725894498977[9] = 0;
   out_5729602725894498977[10] = 0;
   out_5729602725894498977[11] = 0;
   out_5729602725894498977[12] = 1;
   out_5729602725894498977[13] = 0;
   out_5729602725894498977[14] = 0;
   out_5729602725894498977[15] = 1;
   out_5729602725894498977[16] = 0;
   out_5729602725894498977[17] = 0;
   out_5729602725894498977[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5729602725894498977[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5729602725894498977[20] = 0;
   out_5729602725894498977[21] = state[8];
   out_5729602725894498977[22] = 0;
   out_5729602725894498977[23] = -state[6];
   out_5729602725894498977[24] = -state[5];
   out_5729602725894498977[25] = 0;
   out_5729602725894498977[26] = state[3];
   out_5729602725894498977[27] = 0;
   out_5729602725894498977[28] = 0;
   out_5729602725894498977[29] = 0;
   out_5729602725894498977[30] = 0;
   out_5729602725894498977[31] = 1;
   out_5729602725894498977[32] = 0;
   out_5729602725894498977[33] = 0;
   out_5729602725894498977[34] = 1;
   out_5729602725894498977[35] = 0;
   out_5729602725894498977[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5729602725894498977[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5729602725894498977[38] = 0;
   out_5729602725894498977[39] = -state[7];
   out_5729602725894498977[40] = state[6];
   out_5729602725894498977[41] = 0;
   out_5729602725894498977[42] = state[4];
   out_5729602725894498977[43] = -state[3];
   out_5729602725894498977[44] = 0;
   out_5729602725894498977[45] = 0;
   out_5729602725894498977[46] = 0;
   out_5729602725894498977[47] = 0;
   out_5729602725894498977[48] = 0;
   out_5729602725894498977[49] = 0;
   out_5729602725894498977[50] = 1;
   out_5729602725894498977[51] = 0;
   out_5729602725894498977[52] = 0;
   out_5729602725894498977[53] = 1;
}
void h_13(double *state, double *unused, double *out_7416152058213975330) {
   out_7416152058213975330[0] = state[3];
   out_7416152058213975330[1] = state[4];
   out_7416152058213975330[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4857555684316270404) {
   out_4857555684316270404[0] = 0;
   out_4857555684316270404[1] = 0;
   out_4857555684316270404[2] = 0;
   out_4857555684316270404[3] = 1;
   out_4857555684316270404[4] = 0;
   out_4857555684316270404[5] = 0;
   out_4857555684316270404[6] = 0;
   out_4857555684316270404[7] = 0;
   out_4857555684316270404[8] = 0;
   out_4857555684316270404[9] = 0;
   out_4857555684316270404[10] = 0;
   out_4857555684316270404[11] = 0;
   out_4857555684316270404[12] = 0;
   out_4857555684316270404[13] = 0;
   out_4857555684316270404[14] = 0;
   out_4857555684316270404[15] = 0;
   out_4857555684316270404[16] = 0;
   out_4857555684316270404[17] = 0;
   out_4857555684316270404[18] = 0;
   out_4857555684316270404[19] = 0;
   out_4857555684316270404[20] = 0;
   out_4857555684316270404[21] = 0;
   out_4857555684316270404[22] = 1;
   out_4857555684316270404[23] = 0;
   out_4857555684316270404[24] = 0;
   out_4857555684316270404[25] = 0;
   out_4857555684316270404[26] = 0;
   out_4857555684316270404[27] = 0;
   out_4857555684316270404[28] = 0;
   out_4857555684316270404[29] = 0;
   out_4857555684316270404[30] = 0;
   out_4857555684316270404[31] = 0;
   out_4857555684316270404[32] = 0;
   out_4857555684316270404[33] = 0;
   out_4857555684316270404[34] = 0;
   out_4857555684316270404[35] = 0;
   out_4857555684316270404[36] = 0;
   out_4857555684316270404[37] = 0;
   out_4857555684316270404[38] = 0;
   out_4857555684316270404[39] = 0;
   out_4857555684316270404[40] = 0;
   out_4857555684316270404[41] = 1;
   out_4857555684316270404[42] = 0;
   out_4857555684316270404[43] = 0;
   out_4857555684316270404[44] = 0;
   out_4857555684316270404[45] = 0;
   out_4857555684316270404[46] = 0;
   out_4857555684316270404[47] = 0;
   out_4857555684316270404[48] = 0;
   out_4857555684316270404[49] = 0;
   out_4857555684316270404[50] = 0;
   out_4857555684316270404[51] = 0;
   out_4857555684316270404[52] = 0;
   out_4857555684316270404[53] = 0;
}
void h_14(double *state, double *unused, double *out_5219736227754760967) {
   out_5219736227754760967[0] = state[6];
   out_5219736227754760967[1] = state[7];
   out_5219736227754760967[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7294126131765576115) {
   out_7294126131765576115[0] = 0;
   out_7294126131765576115[1] = 0;
   out_7294126131765576115[2] = 0;
   out_7294126131765576115[3] = 0;
   out_7294126131765576115[4] = 0;
   out_7294126131765576115[5] = 0;
   out_7294126131765576115[6] = 1;
   out_7294126131765576115[7] = 0;
   out_7294126131765576115[8] = 0;
   out_7294126131765576115[9] = 0;
   out_7294126131765576115[10] = 0;
   out_7294126131765576115[11] = 0;
   out_7294126131765576115[12] = 0;
   out_7294126131765576115[13] = 0;
   out_7294126131765576115[14] = 0;
   out_7294126131765576115[15] = 0;
   out_7294126131765576115[16] = 0;
   out_7294126131765576115[17] = 0;
   out_7294126131765576115[18] = 0;
   out_7294126131765576115[19] = 0;
   out_7294126131765576115[20] = 0;
   out_7294126131765576115[21] = 0;
   out_7294126131765576115[22] = 0;
   out_7294126131765576115[23] = 0;
   out_7294126131765576115[24] = 0;
   out_7294126131765576115[25] = 1;
   out_7294126131765576115[26] = 0;
   out_7294126131765576115[27] = 0;
   out_7294126131765576115[28] = 0;
   out_7294126131765576115[29] = 0;
   out_7294126131765576115[30] = 0;
   out_7294126131765576115[31] = 0;
   out_7294126131765576115[32] = 0;
   out_7294126131765576115[33] = 0;
   out_7294126131765576115[34] = 0;
   out_7294126131765576115[35] = 0;
   out_7294126131765576115[36] = 0;
   out_7294126131765576115[37] = 0;
   out_7294126131765576115[38] = 0;
   out_7294126131765576115[39] = 0;
   out_7294126131765576115[40] = 0;
   out_7294126131765576115[41] = 0;
   out_7294126131765576115[42] = 0;
   out_7294126131765576115[43] = 0;
   out_7294126131765576115[44] = 1;
   out_7294126131765576115[45] = 0;
   out_7294126131765576115[46] = 0;
   out_7294126131765576115[47] = 0;
   out_7294126131765576115[48] = 0;
   out_7294126131765576115[49] = 0;
   out_7294126131765576115[50] = 0;
   out_7294126131765576115[51] = 0;
   out_7294126131765576115[52] = 0;
   out_7294126131765576115[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5860619903036739440) {
  err_fun(nom_x, delta_x, out_5860619903036739440);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5746397642357451347) {
  inv_err_fun(nom_x, true_x, out_5746397642357451347);
}
void pose_H_mod_fun(double *state, double *out_8823990511703315812) {
  H_mod_fun(state, out_8823990511703315812);
}
void pose_f_fun(double *state, double dt, double *out_8749934740502772612) {
  f_fun(state,  dt, out_8749934740502772612);
}
void pose_F_fun(double *state, double dt, double *out_8097553980140737865) {
  F_fun(state,  dt, out_8097553980140737865);
}
void pose_h_4(double *state, double *unused, double *out_8792081436697778339) {
  h_4(state, unused, out_8792081436697778339);
}
void pose_H_4(double *state, double *unused, double *out_8069829509648603205) {
  H_4(state, unused, out_8069829509648603205);
}
void pose_h_10(double *state, double *unused, double *out_2724138611660753529) {
  h_10(state, unused, out_2724138611660753529);
}
void pose_H_10(double *state, double *unused, double *out_5729602725894498977) {
  H_10(state, unused, out_5729602725894498977);
}
void pose_h_13(double *state, double *unused, double *out_7416152058213975330) {
  h_13(state, unused, out_7416152058213975330);
}
void pose_H_13(double *state, double *unused, double *out_4857555684316270404) {
  H_13(state, unused, out_4857555684316270404);
}
void pose_h_14(double *state, double *unused, double *out_5219736227754760967) {
  h_14(state, unused, out_5219736227754760967);
}
void pose_H_14(double *state, double *unused, double *out_7294126131765576115) {
  H_14(state, unused, out_7294126131765576115);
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
