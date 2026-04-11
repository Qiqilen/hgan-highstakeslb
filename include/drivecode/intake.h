#ifndef INTAKE_H
#define INTAKE_H

#include "main.h"

extern pros::Motor intake_motor;

void change_intake_state();
void update_intake_motor();

#endif