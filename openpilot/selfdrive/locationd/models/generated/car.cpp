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
void err_fun(double *nom_x, double *delta_x, double *out_2842769258256039399) {
   out_2842769258256039399[0] = delta_x[0] + nom_x[0];
   out_2842769258256039399[1] = delta_x[1] + nom_x[1];
   out_2842769258256039399[2] = delta_x[2] + nom_x[2];
   out_2842769258256039399[3] = delta_x[3] + nom_x[3];
   out_2842769258256039399[4] = delta_x[4] + nom_x[4];
   out_2842769258256039399[5] = delta_x[5] + nom_x[5];
   out_2842769258256039399[6] = delta_x[6] + nom_x[6];
   out_2842769258256039399[7] = delta_x[7] + nom_x[7];
   out_2842769258256039399[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7752380027281945625) {
   out_7752380027281945625[0] = -nom_x[0] + true_x[0];
   out_7752380027281945625[1] = -nom_x[1] + true_x[1];
   out_7752380027281945625[2] = -nom_x[2] + true_x[2];
   out_7752380027281945625[3] = -nom_x[3] + true_x[3];
   out_7752380027281945625[4] = -nom_x[4] + true_x[4];
   out_7752380027281945625[5] = -nom_x[5] + true_x[5];
   out_7752380027281945625[6] = -nom_x[6] + true_x[6];
   out_7752380027281945625[7] = -nom_x[7] + true_x[7];
   out_7752380027281945625[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6049657915723226390) {
   out_6049657915723226390[0] = 1.0;
   out_6049657915723226390[1] = 0.0;
   out_6049657915723226390[2] = 0.0;
   out_6049657915723226390[3] = 0.0;
   out_6049657915723226390[4] = 0.0;
   out_6049657915723226390[5] = 0.0;
   out_6049657915723226390[6] = 0.0;
   out_6049657915723226390[7] = 0.0;
   out_6049657915723226390[8] = 0.0;
   out_6049657915723226390[9] = 0.0;
   out_6049657915723226390[10] = 1.0;
   out_6049657915723226390[11] = 0.0;
   out_6049657915723226390[12] = 0.0;
   out_6049657915723226390[13] = 0.0;
   out_6049657915723226390[14] = 0.0;
   out_6049657915723226390[15] = 0.0;
   out_6049657915723226390[16] = 0.0;
   out_6049657915723226390[17] = 0.0;
   out_6049657915723226390[18] = 0.0;
   out_6049657915723226390[19] = 0.0;
   out_6049657915723226390[20] = 1.0;
   out_6049657915723226390[21] = 0.0;
   out_6049657915723226390[22] = 0.0;
   out_6049657915723226390[23] = 0.0;
   out_6049657915723226390[24] = 0.0;
   out_6049657915723226390[25] = 0.0;
   out_6049657915723226390[26] = 0.0;
   out_6049657915723226390[27] = 0.0;
   out_6049657915723226390[28] = 0.0;
   out_6049657915723226390[29] = 0.0;
   out_6049657915723226390[30] = 1.0;
   out_6049657915723226390[31] = 0.0;
   out_6049657915723226390[32] = 0.0;
   out_6049657915723226390[33] = 0.0;
   out_6049657915723226390[34] = 0.0;
   out_6049657915723226390[35] = 0.0;
   out_6049657915723226390[36] = 0.0;
   out_6049657915723226390[37] = 0.0;
   out_6049657915723226390[38] = 0.0;
   out_6049657915723226390[39] = 0.0;
   out_6049657915723226390[40] = 1.0;
   out_6049657915723226390[41] = 0.0;
   out_6049657915723226390[42] = 0.0;
   out_6049657915723226390[43] = 0.0;
   out_6049657915723226390[44] = 0.0;
   out_6049657915723226390[45] = 0.0;
   out_6049657915723226390[46] = 0.0;
   out_6049657915723226390[47] = 0.0;
   out_6049657915723226390[48] = 0.0;
   out_6049657915723226390[49] = 0.0;
   out_6049657915723226390[50] = 1.0;
   out_6049657915723226390[51] = 0.0;
   out_6049657915723226390[52] = 0.0;
   out_6049657915723226390[53] = 0.0;
   out_6049657915723226390[54] = 0.0;
   out_6049657915723226390[55] = 0.0;
   out_6049657915723226390[56] = 0.0;
   out_6049657915723226390[57] = 0.0;
   out_6049657915723226390[58] = 0.0;
   out_6049657915723226390[59] = 0.0;
   out_6049657915723226390[60] = 1.0;
   out_6049657915723226390[61] = 0.0;
   out_6049657915723226390[62] = 0.0;
   out_6049657915723226390[63] = 0.0;
   out_6049657915723226390[64] = 0.0;
   out_6049657915723226390[65] = 0.0;
   out_6049657915723226390[66] = 0.0;
   out_6049657915723226390[67] = 0.0;
   out_6049657915723226390[68] = 0.0;
   out_6049657915723226390[69] = 0.0;
   out_6049657915723226390[70] = 1.0;
   out_6049657915723226390[71] = 0.0;
   out_6049657915723226390[72] = 0.0;
   out_6049657915723226390[73] = 0.0;
   out_6049657915723226390[74] = 0.0;
   out_6049657915723226390[75] = 0.0;
   out_6049657915723226390[76] = 0.0;
   out_6049657915723226390[77] = 0.0;
   out_6049657915723226390[78] = 0.0;
   out_6049657915723226390[79] = 0.0;
   out_6049657915723226390[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3033206944580926601) {
   out_3033206944580926601[0] = state[0];
   out_3033206944580926601[1] = state[1];
   out_3033206944580926601[2] = state[2];
   out_3033206944580926601[3] = state[3];
   out_3033206944580926601[4] = state[4];
   out_3033206944580926601[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3033206944580926601[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3033206944580926601[7] = state[7];
   out_3033206944580926601[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6631638403219645474) {
   out_6631638403219645474[0] = 1;
   out_6631638403219645474[1] = 0;
   out_6631638403219645474[2] = 0;
   out_6631638403219645474[3] = 0;
   out_6631638403219645474[4] = 0;
   out_6631638403219645474[5] = 0;
   out_6631638403219645474[6] = 0;
   out_6631638403219645474[7] = 0;
   out_6631638403219645474[8] = 0;
   out_6631638403219645474[9] = 0;
   out_6631638403219645474[10] = 1;
   out_6631638403219645474[11] = 0;
   out_6631638403219645474[12] = 0;
   out_6631638403219645474[13] = 0;
   out_6631638403219645474[14] = 0;
   out_6631638403219645474[15] = 0;
   out_6631638403219645474[16] = 0;
   out_6631638403219645474[17] = 0;
   out_6631638403219645474[18] = 0;
   out_6631638403219645474[19] = 0;
   out_6631638403219645474[20] = 1;
   out_6631638403219645474[21] = 0;
   out_6631638403219645474[22] = 0;
   out_6631638403219645474[23] = 0;
   out_6631638403219645474[24] = 0;
   out_6631638403219645474[25] = 0;
   out_6631638403219645474[26] = 0;
   out_6631638403219645474[27] = 0;
   out_6631638403219645474[28] = 0;
   out_6631638403219645474[29] = 0;
   out_6631638403219645474[30] = 1;
   out_6631638403219645474[31] = 0;
   out_6631638403219645474[32] = 0;
   out_6631638403219645474[33] = 0;
   out_6631638403219645474[34] = 0;
   out_6631638403219645474[35] = 0;
   out_6631638403219645474[36] = 0;
   out_6631638403219645474[37] = 0;
   out_6631638403219645474[38] = 0;
   out_6631638403219645474[39] = 0;
   out_6631638403219645474[40] = 1;
   out_6631638403219645474[41] = 0;
   out_6631638403219645474[42] = 0;
   out_6631638403219645474[43] = 0;
   out_6631638403219645474[44] = 0;
   out_6631638403219645474[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6631638403219645474[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6631638403219645474[47] = -dt*stiffness_front*state[0]/state[1];
   out_6631638403219645474[48] = -dt*stiffness_front*state[0]/state[1];
   out_6631638403219645474[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6631638403219645474[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6631638403219645474[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6631638403219645474[52] = dt*stiffness_front*state[0]/state[1];
   out_6631638403219645474[53] = -9.8100000000000005*dt;
   out_6631638403219645474[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6631638403219645474[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6631638403219645474[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6631638403219645474[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6631638403219645474[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6631638403219645474[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6631638403219645474[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6631638403219645474[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6631638403219645474[62] = 0;
   out_6631638403219645474[63] = 0;
   out_6631638403219645474[64] = 0;
   out_6631638403219645474[65] = 0;
   out_6631638403219645474[66] = 0;
   out_6631638403219645474[67] = 0;
   out_6631638403219645474[68] = 0;
   out_6631638403219645474[69] = 0;
   out_6631638403219645474[70] = 1;
   out_6631638403219645474[71] = 0;
   out_6631638403219645474[72] = 0;
   out_6631638403219645474[73] = 0;
   out_6631638403219645474[74] = 0;
   out_6631638403219645474[75] = 0;
   out_6631638403219645474[76] = 0;
   out_6631638403219645474[77] = 0;
   out_6631638403219645474[78] = 0;
   out_6631638403219645474[79] = 0;
   out_6631638403219645474[80] = 1;
}
void h_25(double *state, double *unused, double *out_8128388616947821094) {
   out_8128388616947821094[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2714499944336042207) {
   out_2714499944336042207[0] = 0;
   out_2714499944336042207[1] = 0;
   out_2714499944336042207[2] = 0;
   out_2714499944336042207[3] = 0;
   out_2714499944336042207[4] = 0;
   out_2714499944336042207[5] = 0;
   out_2714499944336042207[6] = 1;
   out_2714499944336042207[7] = 0;
   out_2714499944336042207[8] = 0;
}
void h_24(double *state, double *unused, double *out_8673901764562088061) {
   out_8673901764562088061[0] = state[4];
   out_8673901764562088061[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6272425543138365343) {
   out_6272425543138365343[0] = 0;
   out_6272425543138365343[1] = 0;
   out_6272425543138365343[2] = 0;
   out_6272425543138365343[3] = 0;
   out_6272425543138365343[4] = 1;
   out_6272425543138365343[5] = 0;
   out_6272425543138365343[6] = 0;
   out_6272425543138365343[7] = 0;
   out_6272425543138365343[8] = 0;
   out_6272425543138365343[9] = 0;
   out_6272425543138365343[10] = 0;
   out_6272425543138365343[11] = 0;
   out_6272425543138365343[12] = 0;
   out_6272425543138365343[13] = 0;
   out_6272425543138365343[14] = 1;
   out_6272425543138365343[15] = 0;
   out_6272425543138365343[16] = 0;
   out_6272425543138365343[17] = 0;
}
void h_30(double *state, double *unused, double *out_2555090199941058081) {
   out_2555090199941058081[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8815553787881892654) {
   out_8815553787881892654[0] = 0;
   out_8815553787881892654[1] = 0;
   out_8815553787881892654[2] = 0;
   out_8815553787881892654[3] = 0;
   out_8815553787881892654[4] = 1;
   out_8815553787881892654[5] = 0;
   out_8815553787881892654[6] = 0;
   out_8815553787881892654[7] = 0;
   out_8815553787881892654[8] = 0;
}
void h_26(double *state, double *unused, double *out_3323195287617657007) {
   out_3323195287617657007[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6019025914096842808) {
   out_6019025914096842808[0] = 0;
   out_6019025914096842808[1] = 0;
   out_6019025914096842808[2] = 0;
   out_6019025914096842808[3] = 0;
   out_6019025914096842808[4] = 0;
   out_6019025914096842808[5] = 0;
   out_6019025914096842808[6] = 0;
   out_6019025914096842808[7] = 1;
   out_6019025914096842808[8] = 0;
}
void h_27(double *state, double *unused, double *out_2883212022333029709) {
   out_2883212022333029709[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7456426974027234051) {
   out_7456426974027234051[0] = 0;
   out_7456426974027234051[1] = 0;
   out_7456426974027234051[2] = 0;
   out_7456426974027234051[3] = 1;
   out_7456426974027234051[4] = 0;
   out_7456426974027234051[5] = 0;
   out_7456426974027234051[6] = 0;
   out_7456426974027234051[7] = 0;
   out_7456426974027234051[8] = 0;
}
void h_29(double *state, double *unused, double *out_3158406084617535598) {
   out_3158406084617535598[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5743064247157683018) {
   out_5743064247157683018[0] = 0;
   out_5743064247157683018[1] = 1;
   out_5743064247157683018[2] = 0;
   out_5743064247157683018[3] = 0;
   out_5743064247157683018[4] = 0;
   out_5743064247157683018[5] = 0;
   out_5743064247157683018[6] = 0;
   out_5743064247157683018[7] = 0;
   out_5743064247157683018[8] = 0;
}
void h_28(double *state, double *unused, double *out_5591121570581716877) {
   out_5591121570581716877[0] = state[0];
}
void H_28(double *state, double *unused, double *out_660665230088152444) {
   out_660665230088152444[0] = 1;
   out_660665230088152444[1] = 0;
   out_660665230088152444[2] = 0;
   out_660665230088152444[3] = 0;
   out_660665230088152444[4] = 0;
   out_660665230088152444[5] = 0;
   out_660665230088152444[6] = 0;
   out_660665230088152444[7] = 0;
   out_660665230088152444[8] = 0;
}
void h_31(double *state, double *unused, double *out_6378199435935924056) {
   out_6378199435935924056[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8655568878861692156) {
   out_8655568878861692156[0] = 0;
   out_8655568878861692156[1] = 0;
   out_8655568878861692156[2] = 0;
   out_8655568878861692156[3] = 0;
   out_8655568878861692156[4] = 0;
   out_8655568878861692156[5] = 0;
   out_8655568878861692156[6] = 0;
   out_8655568878861692156[7] = 0;
   out_8655568878861692156[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2842769258256039399) {
  err_fun(nom_x, delta_x, out_2842769258256039399);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7752380027281945625) {
  inv_err_fun(nom_x, true_x, out_7752380027281945625);
}
void car_H_mod_fun(double *state, double *out_6049657915723226390) {
  H_mod_fun(state, out_6049657915723226390);
}
void car_f_fun(double *state, double dt, double *out_3033206944580926601) {
  f_fun(state,  dt, out_3033206944580926601);
}
void car_F_fun(double *state, double dt, double *out_6631638403219645474) {
  F_fun(state,  dt, out_6631638403219645474);
}
void car_h_25(double *state, double *unused, double *out_8128388616947821094) {
  h_25(state, unused, out_8128388616947821094);
}
void car_H_25(double *state, double *unused, double *out_2714499944336042207) {
  H_25(state, unused, out_2714499944336042207);
}
void car_h_24(double *state, double *unused, double *out_8673901764562088061) {
  h_24(state, unused, out_8673901764562088061);
}
void car_H_24(double *state, double *unused, double *out_6272425543138365343) {
  H_24(state, unused, out_6272425543138365343);
}
void car_h_30(double *state, double *unused, double *out_2555090199941058081) {
  h_30(state, unused, out_2555090199941058081);
}
void car_H_30(double *state, double *unused, double *out_8815553787881892654) {
  H_30(state, unused, out_8815553787881892654);
}
void car_h_26(double *state, double *unused, double *out_3323195287617657007) {
  h_26(state, unused, out_3323195287617657007);
}
void car_H_26(double *state, double *unused, double *out_6019025914096842808) {
  H_26(state, unused, out_6019025914096842808);
}
void car_h_27(double *state, double *unused, double *out_2883212022333029709) {
  h_27(state, unused, out_2883212022333029709);
}
void car_H_27(double *state, double *unused, double *out_7456426974027234051) {
  H_27(state, unused, out_7456426974027234051);
}
void car_h_29(double *state, double *unused, double *out_3158406084617535598) {
  h_29(state, unused, out_3158406084617535598);
}
void car_H_29(double *state, double *unused, double *out_5743064247157683018) {
  H_29(state, unused, out_5743064247157683018);
}
void car_h_28(double *state, double *unused, double *out_5591121570581716877) {
  h_28(state, unused, out_5591121570581716877);
}
void car_H_28(double *state, double *unused, double *out_660665230088152444) {
  H_28(state, unused, out_660665230088152444);
}
void car_h_31(double *state, double *unused, double *out_6378199435935924056) {
  h_31(state, unused, out_6378199435935924056);
}
void car_H_31(double *state, double *unused, double *out_8655568878861692156) {
  H_31(state, unused, out_8655568878861692156);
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
