#include "display.h"
#include <Arduino.h>


Display::Display(/* args */): u8g2 (NULL) {
  u8g2 = new U8G2_SSD1306_128X64_NONAME_F_SW_I2C(U8G2_R0, /* clock=*/ 22, /* data=*/ 21, /* reset=*/ U8X8_PIN_NONE);
  u8g2->begin();
}

Display::~Display() {
  // Destructor implementation
  delete u8g2;
}

bool Display::updateDisplay() {
  // Update level and percent on the display

  u8g2->clearBuffer();  // Clear the internal memory u8g2_font_ncenB08_tr
  u8g2->setFont(u8g2_font_ncenB12_tr);  // Choose a suitable font

  //get font height
  auto row_height = 12;
  row_height += 4;  // Add some padding
  auto cursor_y = row_height;
  u8g2->setCursor(0, cursor_y);  // Set cursor position
  u8g2->print("Water Level");
  cursor_y += row_height;  // Move cursor down
  u8g2->setCursor(0, cursor_y);  // Move cursor down
  u8g2->printf("%.1f%%", level_percent);  // Print the tank level in mm
  cursor_y += row_height;  // Move cursor down
  u8g2->setCursor(0, cursor_y);  // Move cursor down
  u8g2->printf("%.1f mm", tank_level);  // Print the tank level in mm
  u8g2->sendBuffer();  // Transfer internal memory to the display

  return true;  // Return true to indicate the display was updated
}

void Display::updateLevel(float level_mm) {
        tank_level = level_mm;
    }

void Display::updatePercent(float percent) {
    if (isnan(percent)) {
      level_percent = 0.0f; // Handle NaN case
    }else{
      level_percent = percent;
    }
}
void Display::switchOffDisplay() {
  u8g2->setPowerSave(1);  // Enable power save mode to switch off the display
  u8g2->clearBuffer();  // Clear the internal buffer
  u8g2->sendBuffer();  // Send the cleared buffer to the display
}
void Display::switchOnDisplay() {
  u8g2->setPowerSave(0);  // Disable power save mode to switch on the display
  updateDisplay();  // Update the display to show current values
}
