#ifndef CONTROL_BUTTON_H
#define CONTROL_BUTTON_H

#include <Arduino.h>
#include <sensesp/system/minimal_button.h>
#include <functional>
using namespace sensesp;

class ControlButton : public MinimalButtonHandler  {
  public:
    // Callback function type
    using ButtonCallback = std::function<void()>;
    
    ControlButton(int pin, String config_path = "");
    ~ControlButton();
    
    // Set callback functions
    void setShortPressCallback(ButtonCallback callback);
    void setLongPressCallback(ButtonCallback callback);
    void setVeryLongPressCallback(ButtonCallback callback);

  protected:
    void handle_button_press() override;
    void handle_long_press() override;
    void handle_very_long_press() override;

  private:
    ButtonCallback short_press_callback_;
    ButtonCallback long_press_callback_;
    ButtonCallback very_long_press_callback_;
};

#endif