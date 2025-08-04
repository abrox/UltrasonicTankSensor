#ifndef CONTROL_BUTTON_H
#define CONTROL_BUTTON_H

#include <Arduino.h>
#include <sensesp/system/minimal_button.h>
using namespace sensesp;

class ControlButton : public MinimalButtonHandler  {
  public:
    ControlButton(int pin, String config_path = "");
    ~ControlButton();

  protected:
    void handle_button_press() override;
    void handle_long_press() override;
    void handle_very_long_press() override;
};

#endif