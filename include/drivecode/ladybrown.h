#ifndef LADYBROWN_H
#define LADYBROWN_H

#include "main.h"

extern pros::Rotation ladybrown_rot_sensor;
extern pros::Motor ladybrown_motor;
extern lemlib::PID voltage;

void update_target();
void move_ladybrown();
void update_lb_state();

#endif