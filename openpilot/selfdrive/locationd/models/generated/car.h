#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_2842769258256039399);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7752380027281945625);
void car_H_mod_fun(double *state, double *out_6049657915723226390);
void car_f_fun(double *state, double dt, double *out_3033206944580926601);
void car_F_fun(double *state, double dt, double *out_6631638403219645474);
void car_h_25(double *state, double *unused, double *out_8128388616947821094);
void car_H_25(double *state, double *unused, double *out_2714499944336042207);
void car_h_24(double *state, double *unused, double *out_8673901764562088061);
void car_H_24(double *state, double *unused, double *out_6272425543138365343);
void car_h_30(double *state, double *unused, double *out_2555090199941058081);
void car_H_30(double *state, double *unused, double *out_8815553787881892654);
void car_h_26(double *state, double *unused, double *out_3323195287617657007);
void car_H_26(double *state, double *unused, double *out_6019025914096842808);
void car_h_27(double *state, double *unused, double *out_2883212022333029709);
void car_H_27(double *state, double *unused, double *out_7456426974027234051);
void car_h_29(double *state, double *unused, double *out_3158406084617535598);
void car_H_29(double *state, double *unused, double *out_5743064247157683018);
void car_h_28(double *state, double *unused, double *out_5591121570581716877);
void car_H_28(double *state, double *unused, double *out_660665230088152444);
void car_h_31(double *state, double *unused, double *out_6378199435935924056);
void car_H_31(double *state, double *unused, double *out_8655568878861692156);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}