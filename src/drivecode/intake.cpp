#include "drivecode/intake.h"
#include "drivecode/objects.h"
#include "pros/misc.h"
#include "pros/rtos.hpp"

pros::Motor intake_motor(0);

int transport_state = 0;
bool intake_pressed = false;

void update_intake_motor() {
    switch (transport_state){
        case 0:
            //stop intake
            intake_motor.move_voltage(0);
            break;
        case 1:
            //intake stuff into bot
            intake_motor.move_voltage(12000);
            break;
    }

    pros::delay(10);
};

void change_intake_state() {
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)){
        if (!intake_pressed){
            intake_pressed = true;
            if (transport_state == 0){
                transport_state = 1;
            } else {
                transport_state = 0;
            }
        }
    } else {
        intake_pressed = false;
    }
};