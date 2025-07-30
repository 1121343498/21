#ifndef _XLCD_SCREEN
#define _XLCD_SCREEN

#include <TFT_eSPI.h>
#include <lvgl.h>
#include "SPIFFS.h"
#include "../logger.h"
#include "../globals.hpp"

#define XPT2046_IRQ 36
#define XPT2046_MOSI 32
#define XPT2046_MISO 39
#define XPT2046_CLK 25
#define XPT2046_CS 33
#define LCD_BACK_LIGHT_PIN 21

// use first channel of 16 channels (started from zero)
#define LEDC_CHANNEL_0 0

// use 12 bit precission for LEDC timer
#define LEDC_TIMER_12_BIT 12

// use 5000 Hz as a LEDC base frequency
#define LEDC_BASE_FREQ 5000

static const uint16_t screenWidth  = 240;
static const uint16_t screenHeight = 320;

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[4096];

TFT_eSPI tft = TFT_eSPI(screenWidth, screenHeight); /* TFT instance */




void xtouch_screen_setBackLedOn()
{
    pinMode(4, OUTPUT);
    pinMode(16, OUTPUT);
    pinMode(17, OUTPUT);
    digitalWrite(4, LOW);
    digitalWrite(16, LOW);
    digitalWrite(17, LOW); // The LEDs are "active low", meaning HIGH == off, LOW == on
}

void xtouch_screen_dispFlush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

void xtouch_screen_ledcAnalogWrite(uint8_t channel, uint32_t value, uint32_t valueMax = 255)
{
    // calculate duty, 4095 from 2 ^ 12 - 1
    uint32_t duty = (4095 / valueMax) * min(value, valueMax);

    // write duty to LEDC
    ledcWrite(channel, duty);
}

void screen_setBrightness(byte br)
{
    xtouch_screen_ledcAnalogWrite(LEDC_CHANNEL_0, br);
}

void xtouch_screen_setBackLedOff()
{
    pinMode(4, OUTPUT);
    pinMode(16, OUTPUT);
    pinMode(17, OUTPUT);
    digitalWrite(4, HIGH);
    digitalWrite(16, HIGH);
    digitalWrite(17, HIGH); // The LEDs are "active low", meaning HIGH == off, LOW == on
}


void smooth_off(){
    ledcAttachPin(LCD_BACK_LIGHT_PIN, LEDC_CHANNEL_0);
   for(int i=brightness; i>=0; i--){
      screen_setBrightness(i);
      delay(2);
   }
   ledcDetachPin(LCD_BACK_LIGHT_PIN);
   digitalWrite(LCD_BACK_LIGHT_PIN, LOW);
}

void smooth_on(){
    ledcAttachPin(LCD_BACK_LIGHT_PIN, LEDC_CHANNEL_0);
   for(int i=0; i<brightness; i++){
      screen_setBrightness(i);
      delay(2);
   }
   ledcDetachPin(LCD_BACK_LIGHT_PIN);
   digitalWrite(LCD_BACK_LIGHT_PIN, HIGH);
}

void screen_setup()
{

    delay(200);
    logln("[SCREEN] Setup");
    pinMode(XPT2046_CS, OUTPUT);
    pinMode(TFT_CS, OUTPUT);
    digitalWrite(XPT2046_CS, HIGH); // Touch controller chip select (if used)
    digitalWrite(TFT_CS, HIGH);     // TFT screen chip select
    
    ledcSetup(LEDC_CHANNEL_0, LEDC_BASE_FREQ, LEDC_TIMER_12_BIT);
    // ledcAttachPin(LCD_BACK_LIGHT_PIN, LEDC_CHANNEL_0);
    // screen_setBrightness(0);
    xtouch_screen_setBackLedOff();
    screen_setBrightness(0);
    lv_init();
    tft.init();

    tft.setRotation( 3 ); /* Landscape orientation, flipped */
    lv_disp_draw_buf_init(&draw_buf, buf, NULL, 4096);
    /*Initialize the display*/
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = screenHeight;
    disp_drv.ver_res = screenWidth;
    disp_drv.flush_cb = xtouch_screen_dispFlush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
}

#endif