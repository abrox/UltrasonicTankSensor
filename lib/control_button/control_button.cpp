#include "control_button.h"

ControlButton::ControlButton(int pin, String config_path) : MinimalButtonHandler (pin, config_path) {}

ControlButton::~ControlButton() {}

void ControlButton::setShortPressCallback(ButtonCallback callback) {
    short_press_callback_ = callback;
}

void ControlButton::setLongPressCallback(ButtonCallback callback) {
    long_press_callback_ = callback;
}

void ControlButton::setVeryLongPressCallback(ButtonCallback callback) {
    very_long_press_callback_ = callback;
}

void ControlButton::handle_button_press() {
  // Handle a short button press
  ESP_LOGI("ControlButton", "Short press detected on pin ");
  if (short_press_callback_) {
      short_press_callback_();
  }
}


void ControlButton::handle_long_press() {
  // Handle a long button press
  ESP_LOGI("ControlButton", "Long press detected on pin ");
  if (long_press_callback_) {
      long_press_callback_();
  }
}

void ControlButton::handle_very_long_press() {
  // Handle a very long button press
  ESP_LOGI("ControlButton", "Very long press detected on pin ");
  if (very_long_press_callback_) {
      very_long_press_callback_();
  }
}
