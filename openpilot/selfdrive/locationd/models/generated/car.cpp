#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7786577930429548535) {
   out_7786577930429548535[0] = delta_x[0] + nom_x[0];
   out_7786577930429548535[1] = delta_x[1] + nom_x[1];
   out_7786577930429548535[2] = delta_x[2] + nom_x[2];
   out_7786577930429548535[3] = delta_x[3] + nom_x[3];
   out_7786577930429548535[4] = delta_x[4] + nom_x[4];
   out_7786577930429548535[5] = delta_x[5] + nom_x[5];
   out_7786577930429548535[6] = delta_x[6] + nom_x[6];
   out_7786577930429548535[7] = delta_x[7] + nom_x[7];
   out_7786577930429548535[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6901853074321668726) {
   out_6901853074321668726[0] = -nom_x[0] + true_x[0];
   out_6901853074321668726[1] = -nom_x[1] + true_x[1];
   out_6901853074321668726[2] = -nom_x[2] + true_x[2];
   out_6901853074321668726[3] = -nom_x[3] + true_x[3];
   out_6901853074321668726[4] = -nom_x[4] + true_x[4];
   out_6901853074321668726[5] = -nom_x[5] + true_x[5];
   out_6901853074321668726[6] = -nom_x[6] + true_x[6];
   out_6901853074321668726[7] = -nom_x[7] + true_x[7];
   out_6901853074321668726[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_874574130903514811) {
   out_874574130903514811[0] = 1.0;
   out_874574130903514811[1] = 0.0;
   out_874574130903514811[2] = 0.0;
   out_874574130903514811[3] = 0.0;
   out_874574130903514811[4] = 0.0;
   out_874574130903514811[5] = 0.0;
   out_874574130903514811[6] = 0.0;
   out_874574130903514811[7] = 0.0;
   out_874574130903514811[8] = 0.0;
   out_874574130903514811[9] = 0.0;
   out_874574130903514811[10] = 1.0;
   out_874574130903514811[11] = 0.0;
   out_874574130903514811[12] = 0.0;
   out_874574130903514811[13] = 0.0;
   out_874574130903514811[14] = 0.0;
   out_874574130903514811[15] = 0.0;
   out_874574130903514811[16] = 0.0;
   out_874574130903514811[17] = 0.0;
   out_874574130903514811[18] = 0.0;
   out_874574130903514811[19] = 0.0;
   out_874574130903514811[20] = 1.0;
   out_874574130903514811[21] = 0.0;
   out_874574130903514811[22] = 0.0;
   out_874574130903514811[23] = 0.0;
   out_874574130903514811[24] = 0.0;
   out_874574130903514811[25] = 0.0;
   out_874574130903514811[26] = 0.0;
   out_874574130903514811[27] = 0.0;
   out_874574130903514811[28] = 0.0;
   out_874574130903514811[29] = 0.0;
   out_874574130903514811[30] = 1.0;
   out_874574130903514811[31] = 0.0;
   out_874574130903514811[32] = 0.0;
   out_874574130903514811[33] = 0.0;
   out_874574130903514811[34] = 0.0;
   out_874574130903514811[35] = 0.0;
   out_874574130903514811[36] = 0.0;
   out_874574130903514811[37] = 0.0;
   out_874574130903514811[38] = 0.0;
   out_874574130903514811[39] = 0.0;
   out_874574130903514811[40] = 1.0;
   out_874574130903514811[41] = 0.0;
   out_874574130903514811[42] = 0.0;
   out_874574130903514811[43] = 0.0;
   out_874574130903514811[44] = 0.0;
   out_874574130903514811[45] = 0.0;
   out_874574130903514811[46] = 0.0;
   out_874574130903514811[47] = 0.0;
   out_874574130903514811[48] = 0.0;
   out_874574130903514811[49] = 0.0;
   out_874574130903514811[50] = 1.0;
   out_874574130903514811[51] = 0.0;
   out_874574130903514811[52] = 0.0;
   out_874574130903514811[53] = 0.0;
   out_874574130903514811[54] = 0.0;
   out_874574130903514811[55] = 0.0;
   out_874574130903514811[56] = 0.0;
   out_874574130903514811[57] = 0.0;
   out_874574130903514811[58] = 0.0;
   out_874574130903514811[59] = 0.0;
   out_874574130903514811[60] = 1.0;
   out_874574130903514811[61] = 0.0;
   out_874574130903514811[62] = 0.0;
   out_874574130903514811[63] = 0.0;
   out_874574130903514811[64] = 0.0;
   out_874574130903514811[65] = 0.0;
   out_874574130903514811[66] = 0.0;
   out_874574130903514811[67] = 0.0;
   out_874574130903514811[68] = 0.0;
   out_874574130903514811[69] = 0.0;
   out_874574130903514811[70] = 1.0;
   out_874574130903514811[71] = 0.0;
   out_874574130903514811[72] = 0.0;
   out_874574130903514811[73] = 0.0;
   out_874574130903514811[74] = 0.0;
   out_874574130903514811[75] = 0.0;
   out_874574130903514811[76] = 0.0;
   out_874574130903514811[77] = 0.0;
   out_874574130903514811[78] = 0.0;
   out_874574130903514811[79] = 0.0;
   out_874574130903514811[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1051448841073666334) {
   out_1051448841073666334[0] = state[0];
   out_1051448841073666334[1] = state[1];
   out_1051448841073666334[2] = state[2];
   out_1051448841073666334[3] = state[3];
   out_1051448841073666334[4] = state[4];
   out_1051448841073666334[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1051448841073666334[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1051448841073666334[7] = state[7];
   out_1051448841073666334[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6981569176364158400) {
   out_6981569176364158400[0] = 1;
   out_6981569176364158400[1] = 0;
   out_6981569176364158400[2] = 0;
   out_6981569176364158400[3] = 0;
   out_6981569176364158400[4] = 0;
   out_6981569176364158400[5] = 0;
   out_6981569176364158400[6] = 0;
   out_6981569176364158400[7] = 0;
   out_6981569176364158400[8] = 0;
   out_6981569176364158400[9] = 0;
   out_6981569176364158400[10] = 1;
   out_6981569176364158400[11] = 0;
   out_6981569176364158400[12] = 0;
   out_6981569176364158400[13] = 0;
   out_6981569176364158400[14] = 0;
   out_6981569176364158400[15] = 0;
   out_6981569176364158400[16] = 0;
   out_6981569176364158400[17] = 0;
   out_6981569176364158400[18] = 0;
   out_6981569176364158400[19] = 0;
   out_6981569176364158400[20] = 1;
   out_6981569176364158400[21] = 0;
   out_6981569176364158400[22] = 0;
   out_6981569176364158400[23] = 0;
   out_6981569176364158400[24] = 0;
   out_6981569176364158400[25] = 0;
   out_6981569176364158400[26] = 0;
   out_6981569176364158400[27] = 0;
   out_6981569176364158400[28] = 0;
   out_6981569176364158400[29] = 0;
   out_6981569176364158400[30] = 1;
   out_6981569176364158400[31] = 0;
   out_6981569176364158400[32] = 0;
   out_6981569176364158400[33] = 0;
   out_6981569176364158400[34] = 0;
   out_6981569176364158400[35] = 0;
   out_6981569176364158400[36] = 0;
   out_6981569176364158400[37] = 0;
   out_6981569176364158400[38] = 0;
   out_6981569176364158400[39] = 0;
   out_6981569176364158400[40] = 1;
   out_6981569176364158400[41] = 0;
   out_6981569176364158400[42] = 0;
   out_6981569176364158400[43] = 0;
   out_6981569176364158400[44] = 0;
   out_6981569176364158400[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6981569176364158400[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6981569176364158400[47] = -dt*stiffness_front*state[0]/state[1];
   out_6981569176364158400[48] = -dt*stiffness_front*state[0]/state[1];
   out_6981569176364158400[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6981569176364158400[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6981569176364158400[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6981569176364158400[52] = dt*stiffness_front*state[0]/state[1];
   out_6981569176364158400[53] = -9.8100000000000005*dt;
   out_6981569176364158400[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6981569176364158400[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6981569176364158400[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6981569176364158400[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6981569176364158400[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6981569176364158400[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6981569176364158400[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6981569176364158400[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6981569176364158400[62] = 0;
   out_6981569176364158400[63] = 0;
   out_6981569176364158400[64] = 0;
   out_6981569176364158400[65] = 0;
   out_6981569176364158400[66] = 0;
   out_6981569176364158400[67] = 0;
   out_6981569176364158400[68] = 0;
   out_6981569176364158400[69] = 0;
   out_6981569176364158400[70] = 1;
   out_6981569176364158400[71] = 0;
   out_6981569176364158400[72] = 0;
   out_6981569176364158400[73] = 0;
   out_6981569176364158400[74] = 0;
   out_6981569176364158400[75] = 0;
   out_6981569176364158400[76] = 0;
   out_6981569176364158400[77] = 0;
   out_6981569176364158400[78] = 0;
   out_6981569176364158400[79] = 0;
   out_6981569176364158400[80] = 1;
}
void h_25(double *state, double *unused, double *out_7761334598113718655) {
   out_7761334598113718655[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8378981716893799568) {
   out_8378981716893799568[0] = 0;
   out_8378981716893799568[1] = 0;
   out_8378981716893799568[2] = 0;
   out_8378981716893799568[3] = 0;
   out_8378981716893799568[4] = 0;
   out_8378981716893799568[5] = 0;
   out_8378981716893799568[6] = 1;
   out_8378981716893799568[7] = 0;
   out_8378981716893799568[8] = 0;
}
void h_24(double *state, double *unused, double *out_9092593870845706996) {
   out_9092593870845706996[0] = state[4];
   out_9092593870845706996[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6206332117888300002) {
   out_6206332117888300002[0] = 0;
   out_6206332117888300002[1] = 0;
   out_6206332117888300002[2] = 0;
   out_6206332117888300002[3] = 0;
   out_6206332117888300002[4] = 1;
   out_6206332117888300002[5] = 0;
   out_6206332117888300002[6] = 0;
   out_6206332117888300002[7] = 0;
   out_6206332117888300002[8] = 0;
   out_6206332117888300002[9] = 0;
   out_6206332117888300002[10] = 0;
   out_6206332117888300002[11] = 0;
   out_6206332117888300002[12] = 0;
   out_6206332117888300002[13] = 0;
   out_6206332117888300002[14] = 1;
   out_6206332117888300002[15] = 0;
   out_6206332117888300002[16] = 0;
   out_6206332117888300002[17] = 0;
}
void h_30(double *state, double *unused, double *out_7117974965927754386) {
   out_7117974965927754386[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7549429398308503421) {
   out_7549429398308503421[0] = 0;
   out_7549429398308503421[1] = 0;
   out_7549429398308503421[2] = 0;
   out_7549429398308503421[3] = 0;
   out_7549429398308503421[4] = 1;
   out_7549429398308503421[5] = 0;
   out_7549429398308503421[6] = 0;
   out_7549429398308503421[7] = 0;
   out_7549429398308503421[8] = 0;
}
void h_26(double *state, double *unused, double *out_5082318050321623762) {
   out_5082318050321623762[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6763236387054951447) {
   out_6763236387054951447[0] = 0;
   out_6763236387054951447[1] = 0;
   out_6763236387054951447[2] = 0;
   out_6763236387054951447[3] = 0;
   out_6763236387054951447[4] = 0;
   out_6763236387054951447[5] = 0;
   out_6763236387054951447[6] = 0;
   out_6763236387054951447[7] = 1;
   out_6763236387054951447[8] = 0;
}
void h_27(double *state, double *unused, double *out_8865287402796301083) {
   out_8865287402796301083[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5325835327124560204) {
   out_5325835327124560204[0] = 0;
   out_5325835327124560204[1] = 0;
   out_5325835327124560204[2] = 0;
   out_5325835327124560204[3] = 1;
   out_5325835327124560204[4] = 0;
   out_5325835327124560204[5] = 0;
   out_5325835327124560204[6] = 0;
   out_5325835327124560204[7] = 0;
   out_5325835327124560204[8] = 0;
}
void h_29(double *state, double *unused, double *out_3828166596023422153) {
   out_3828166596023422153[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7039198053994111237) {
   out_7039198053994111237[0] = 0;
   out_7039198053994111237[1] = 1;
   out_7039198053994111237[2] = 0;
   out_7039198053994111237[3] = 0;
   out_7039198053994111237[4] = 0;
   out_7039198053994111237[5] = 0;
   out_7039198053994111237[6] = 0;
   out_7039198053994111237[7] = 0;
   out_7039198053994111237[8] = 0;
}
void h_28(double *state, double *unused, double *out_2466245885382451937) {
   out_2466245885382451937[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6325147002645909805) {
   out_6325147002645909805[0] = 1;
   out_6325147002645909805[1] = 0;
   out_6325147002645909805[2] = 0;
   out_6325147002645909805[3] = 0;
   out_6325147002645909805[4] = 0;
   out_6325147002645909805[5] = 0;
   out_6325147002645909805[6] = 0;
   out_6325147002645909805[7] = 0;
   out_6325147002645909805[8] = 0;
}
void h_31(double *state, double *unused, double *out_1930658706953786) {
   out_1930658706953786[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8409627678770759996) {
   out_8409627678770759996[0] = 0;
   out_8409627678770759996[1] = 0;
   out_8409627678770759996[2] = 0;
   out_8409627678770759996[3] = 0;
   out_8409627678770759996[4] = 0;
   out_8409627678770759996[5] = 0;
   out_8409627678770759996[6] = 0;
   out_8409627678770759996[7] = 0;
   out_8409627678770759996[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_7786577930429548535) {
  err_fun(nom_x, delta_x, out_7786577930429548535);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6901853074321668726) {
  inv_err_fun(nom_x, true_x, out_6901853074321668726);
}
void car_H_mod_fun(double *state, double *out_874574130903514811) {
  H_mod_fun(state, out_874574130903514811);
}
void car_f_fun(double *state, double dt, double *out_1051448841073666334) {
  f_fun(state,  dt, out_1051448841073666334);
}
void car_F_fun(double *state, double dt, double *out_6981569176364158400) {
  F_fun(state,  dt, out_6981569176364158400);
}
void car_h_25(double *state, double *unused, double *out_7761334598113718655) {
  h_25(state, unused, out_7761334598113718655);
}
void car_H_25(double *state, double *unused, double *out_8378981716893799568) {
  H_25(state, unused, out_8378981716893799568);
}
void car_h_24(double *state, double *unused, double *out_9092593870845706996) {
  h_24(state, unused, out_9092593870845706996);
}
void car_H_24(double *state, double *unused, double *out_6206332117888300002) {
  H_24(state, unused, out_6206332117888300002);
}
void car_h_30(double *state, double *unused, double *out_7117974965927754386) {
  h_30(state, unused, out_7117974965927754386);
}
void car_H_30(double *state, double *unused, double *out_7549429398308503421) {
  H_30(state, unused, out_7549429398308503421);
}
void car_h_26(double *state, double *unused, double *out_5082318050321623762) {
  h_26(state, unused, out_5082318050321623762);
}
void car_H_26(double *state, double *unused, double *out_6763236387054951447) {
  H_26(state, unused, out_6763236387054951447);
}
void car_h_27(double *state, double *unused, double *out_8865287402796301083) {
  h_27(state, unused, out_8865287402796301083);
}
void car_H_27(double *state, double *unused, double *out_5325835327124560204) {
  H_27(state, unused, out_5325835327124560204);
}
void car_h_29(double *state, double *unused, double *out_3828166596023422153) {
  h_29(state, unused, out_3828166596023422153);
}
void car_H_29(double *state, double *unused, double *out_7039198053994111237) {
  H_29(state, unused, out_7039198053994111237);
}
void car_h_28(double *state, double *unused, double *out_2466245885382451937) {
  h_28(state, unused, out_2466245885382451937);
}
void car_H_28(double *state, double *unused, double *out_6325147002645909805) {
  H_28(state, unused, out_6325147002645909805);
}
void car_h_31(double *state, double *unused, double *out_1930658706953786) {
  h_31(state, unused, out_1930658706953786);
}
void car_H_31(double *state, double *unused, double *out_8409627678770759996) {
  H_31(state, unused, out_8409627678770759996);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
