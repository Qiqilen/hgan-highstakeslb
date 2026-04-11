#ifndef OBJECTS_H
#define OBJECTS_H

#include "main.h"

//controller
extern pros::Controller controller;

//motors
extern pros::MotorGroup left_motors;
extern pros::MotorGroup right_motors;

//odompod sensors
extern pros::Rotation horizontal_rotation_sensor;
extern pros::Rotation vertical_rotation_sensor;

//tracking wheels
extern lemlib::TrackingWheel horizontal_tracking_wheel;
extern lemlib::TrackingWheel vertical_tracking_wheel;

//drivetrain stuff
extern lemlib::Drivetrain drivetrain;
extern lemlib::ControllerSettings lateral_controller;
extern lemlib::ControllerSettings angular_controller;
extern lemlib::OdomSensors odom_sensors;
extern lemlib::Chassis chassis;

#endif