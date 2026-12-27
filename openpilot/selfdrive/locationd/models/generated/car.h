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
void car_err_fun(double *nom_x, double *delta_x, double *out_7786577930429548535);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6901853074321668726);
void car_H_mod_fun(double *state, double *out_874574130903514811);
void car_f_fun(double *state, double dt, double *out_1051448841073666334);
void car_F_fun(double *state, double dt, double *out_6981569176364158400);
void car_h_25(double *state, double *unused, double *out_7761334598113718655);
void car_H_25(double *state, double *unused, double *out_8378981716893799568);
void car_h_24(double *state, double *unused, double *out_9092593870845706996);
void car_H_24(double *state, double *unused, double *out_6206332117888300002);
void car_h_30(double *state, double *unused, double *out_7117974965927754386);
void car_H_30(double *state, double *unused, double *out_7549429398308503421);
void car_h_26(double *state, double *unused, double *out_5082318050321623762);
void car_H_26(double *state, double *unused, double *out_6763236387054951447);
void car_h_27(double *state, double *unused, double *out_8865287402796301083);
void car_H_27(double *state, double *unused, double *out_5325835327124560204);
void car_h_29(double *state, double *unused, double *out_3828166596023422153);
void car_H_29(double *state, double *unused, double *out_7039198053994111237);
void car_h_28(double *state, double *unused, double *out_2466245885382451937);
void car_H_28(double *state, double *unused, double *out_6325147002645909805);
void car_h_31(double *state, double *unused, double *out_1930658706953786);
void car_H_31(double *state, double *unused, double *out_8409627678770759996);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}