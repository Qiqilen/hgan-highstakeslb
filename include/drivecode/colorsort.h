#ifndef COLORSORT_H
#define COLORSORT_H

#include "main.h"
#include "pros/distance.hpp"

extern pros::Optical optical_sensor;
extern pros::adi::DigitalOut distance_sensor;

void update_color_sorter();
void color_sorter();

#endif