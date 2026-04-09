#include "lemlib/chassis/chassis.hpp"
#include "lemlib/chassis/trackingWheel.hpp"
#include "main.h"

//controller
pros::Controller controller(pros::E_CONTROLLER_MASTER);

//drivetrain motors
pros::MotorGroup left_motors({0,0,0});
pros::MotorGroup right_motors({-0,-0,-0});

//rotation sensors for the odompods
pros::Rotation horizontal_rotation_sensor(0);
pros::Rotation vertical_rotation_sensor(0);

//tracking wheels for the odompods
lemlib::TrackingWheel horizontal_tracking_wheel(&horizontal_rotation_sensor, lemlib::Omniwheel::NEW_2, 0);
lemlib::TrackingWheel vertical_tracking_wheel(&vertical_rotation_sensor, lemlib::Omniwheel::NEW_2, 0);

lemlib::Drivetrain drivetrain(
    &left_motors,
    &right_motors,
    0,
    0,
    0,
    0
);

lemlib::ControllerSettings lateral_controller(
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
);

lemlib::ControllerSettings angular_controller(
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
);

lemlib::OdomSensors odom_sensors(
    &vertical_tracking_wheel,
    nullptr,
    &horizontal_tracking_wheel,
    nullptr,
    nullptr
);

lemlib::Chassis chassis(
    drivetrain,
    lateral_controller,
    angular_controller,
    odom_sensors
);
