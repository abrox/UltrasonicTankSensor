#ifndef DISPLAY_H
#define DISPLAY_H


#include <U8g2lib.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif

class Display
{
private:
    U8G2* u8g2;
    float level_percent = 0.0f; // Current water level in percent
    float tank_level = 0.0f; // Current water level in mm
    float previous_level = 0.0f; // Previous water level in mm
    int visible = 0;

public:
    Display(/* args */);
    ~Display();

    bool updateDisplay();
    void updateLevel(float level_mm);
    void updatePercent(float percent);
    void switchOffDisplay();
    void switchOnDisplay();
};


#endif