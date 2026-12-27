#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3810267263752778943);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_632538192409682754);
void pose_H_mod_fun(double *state, double *out_3848548232734166939);
void pose_f_fun(double *state, double dt, double *out_5499093869627151809);
void pose_F_fun(double *state, double dt, double *out_5678742894935130826);
void pose_h_4(double *state, double *unused, double *out_6145260995776840779);
void pose_H_4(double *state, double *unused, double *out_5732467826434230991);
void pose_h_10(double *state, double *unused, double *out_6824752835594720518);
void pose_H_10(double *state, double *unused, double *out_7940938670677774578);
void pose_h_13(double *state, double *unused, double *out_6290516231272097651);
void pose_H_13(double *state, double *unused, double *out_5103645038958619696);
void pose_h_14(double *state, double *unused, double *out_3423869556100071950);
void pose_H_14(double *state, double *unused, double *out_8751035390935836096);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}