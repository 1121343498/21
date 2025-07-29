/*Using LVGL with Arduino requires some extra steps:
 *Be sure to read the docs here: https://docs.lvgl.io/master/get-started/platforms/arduino.html  */

#include <lvgl.h>
#include <Arduino.h>
#include "./dev/screen.h"
#include "./dev/touch.h"
#include "serial_cli.h"
#include "ui_funcs.hpp"
#include "./ui/ui.h"
#include "./dev/stepper.hpp"
// #include <demos/lv_demos.h>


 void setup()
 {
    init_print();
    screen_setup();
    touch_init();
    touch_cal_setup();
    ui_init();
    lv_timer_handler();
    motor_init_params();
    smooth_on();

 }
 
 void loop()
 {
  lv_timer_handler(); /* let the GUI do its work */
  serial_cli_loop();
  delay( 5 );
 }
 