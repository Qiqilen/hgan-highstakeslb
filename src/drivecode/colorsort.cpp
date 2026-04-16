#include "main.h"
#include "drivecode/objects.h"
#include "pros/adi.hpp"
#include "pros/misc.h"
#include <sys/_intsup.h>
#include "drivecode/colorsort.h"

pros::Optical optical_sensor(0);
pros::adi::DigitalOut distance_sensor('a');

bool change_state_pressed = false;
int color_sorter_state_color = 1;
//1 = chuck out blue, 2 = chuck out red

bool color_detected = false;

void color_sorter() {
    
    double ring_hue = optical_sensor.get_hue();

    if (color_sorter_state_color == 1) {
        if (ring_hue >= 200 && ring_hue <= 240) {
                if (!color_detected) {
                        // Blue ring detected, piston extends
                        color_detected = true;
                        distance_sensor.set_value(true);
                }
        } else {
            // No blue ring detected, piston retracts
            color_detected = false;
            distance_sensor.set_value(false);
        }
        
    } else if (color_sorter_state_color == 2) {
        if (ring_hue >= 340 || ring_hue <= 20) {
                if (!color_detected) {
                        // Red ring detected, piston extends
                        color_detected = true;
                        distance_sensor.set_value(true);
                }
            } else {
                // No red ring detected, piston retracts
                color_detected = false;
                distance_sensor.set_value(false);
            }
    }

    pros::delay(10);
}

//toggle for color sorter state
//1 = chuck out blue, 2 = chuck out red
void update_color_sorter() {
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_X)) {
        if (!change_state_pressed) {
            change_state_pressed = true;
            if (color_sorter_state_color == 1) {
                color_sorter_state_color = 2;
            } else if (color_sorter_state_color == 2) {
                color_sorter_state_color = 1;
            }
        }
    } else {
        change_state_pressed = false;
    }   
}