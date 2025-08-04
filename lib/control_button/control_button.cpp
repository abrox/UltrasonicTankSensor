#include "control_button.h"

ControlButton::ControlButton(int pin, String config_path) : MinimalButtonHandler (pin, config_path) {}

ControlButton::~ControlButton() {}

void ControlButton::handle_button_press() {
  // Handle a short button press
  ESP_LOGI("ControlButton", "Short press detected on pin ");
  // Add your logic for a short press here
}


void ControlButton::handle_long_press() {
  // Handle a long button press
  ESP_LOGI("ControlButton", "Long press detected on pin ");
  // Add your logic for a long press here
}

void ControlButton::handle_very_long_press() {
  // Handle a very long button press
  ESP_LOGI("ControlButton", "Very long press detected on pin ");
  // Add your logic for a very long press here
}
