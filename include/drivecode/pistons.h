#ifndef PISTONS_H
#define PISTONS_H

#include "main.h"

extern pros::adi::DigitalOut clamp_piston1;
extern pros::adi::DigitalOut clamp_piston2;
extern pros::adi::DigitalOut doinker_piston;

void update_pistons();
void move_clamp();
void move_doinker();

#endif