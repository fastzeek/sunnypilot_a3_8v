#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5860619903036739440);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5746397642357451347);
void pose_H_mod_fun(double *state, double *out_8823990511703315812);
void pose_f_fun(double *state, double dt, double *out_8749934740502772612);
void pose_F_fun(double *state, double dt, double *out_8097553980140737865);
void pose_h_4(double *state, double *unused, double *out_8792081436697778339);
void pose_H_4(double *state, double *unused, double *out_8069829509648603205);
void pose_h_10(double *state, double *unused, double *out_2724138611660753529);
void pose_H_10(double *state, double *unused, double *out_5729602725894498977);
void pose_h_13(double *state, double *unused, double *out_7416152058213975330);
void pose_H_13(double *state, double *unused, double *out_4857555684316270404);
void pose_h_14(double *state, double *unused, double *out_5219736227754760967);
void pose_H_14(double *state, double *unused, double *out_7294126131765576115);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}