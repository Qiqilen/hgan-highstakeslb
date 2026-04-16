#include "drivecode/pistons.h"
#include "drivecode/objects.h"

pros::adi::DigitalOut clamp_piston1('A');
pros::adi::DigitalOut clamp_piston2('B');
pros::adi::DigitalOut doinker_piston('C');

bool clamp_extend = false;
bool clamp_state = 0;
bool doinker_extend = false;
bool doinker_state = 0;

void update_pistons() {
    clamp_piston1.set_value(clamp_state);
    clamp_piston2.set_value(clamp_state);
    doinker_piston.set_value(doinker_state);

    pros::delay(10);
}

void move_clamp(){
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)){
        if (!clamp_extend){
            clamp_extend = true;
            if (clamp_state == 0){
                clamp_state = 1;
            } else {
                clamp_state = 0;
            }
        }

    } else {
        clamp_extend = false;
    }
}

void move_doinker(){
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
        if (!doinker_extend){
            doinker_extend = true;
            if (doinker_state == 0){
                doinker_state = 1;
            } else {
                doinker_state = 0;
            }
        }

    } else {
        doinker_extend = false;
    }
}