#include "main.h"
#include "drivecode/objects.h"
#include "drivecode/ladybrown.h"

pros::Rotation ladybrown_rot_sensor(0);
pros::Motor ladybrown_motor(0);

int ladybrown_state = 0;
bool ladybrown_pressed = false;
int target = 0;

const int numStates = 3;
int state_angles[numStates] = {0, 50, 200}; 
//numbers in array are in centidegrees
// degree/0.9 = centidegree
// centidegree * 0.9 = degree

const float lb_kP = 0;
const float lb_kD = 0;
const float lb_kI = 0;

lemlib::PID voltage(
        lb_kP, 
        lb_kI, 
        lb_kD, 
        0, //integral anti-windup range
        false //reset integral on error sign change yes or no?
);

void update_target() {
    switch (ladybrown_state){
        case 0:
            //default position, no ring held
            voltage.reset();
            target = state_angles[0];
            break;
        case 1:
            //preparing to score position, just holding the ring
            voltage.reset();
            target = state_angles[1];
            break;
        case 2:
            //scoring on wall stake position
            voltage.reset();
            target = state_angles[2];
            break;
    }
    pros::delay(10);
};

void move_ladybrown() {
    //calculates the error from the target and current angle of the lb
    float error = target - ladybrown_rot_sensor.get_position();

    //uses PID to calculate voltage value which is then sent to the motor
    ladybrown_motor.move_voltage(voltage.update(error));
    
    pros::delay(10);
};

void update_lb_state() {
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)){
        if (!ladybrown_pressed){
            ladybrown_pressed = true;
            if (ladybrown_state == 2){
                ladybrown_state = 0;
                update_target();
            } else if (ladybrown_state != 2){
                ladybrown_state += 1;
                update_target();
            }
        }
    } else {
        ladybrown_pressed = false;
    }
}
