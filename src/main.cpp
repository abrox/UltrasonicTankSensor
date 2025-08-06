

#include <memory>
#include <HardwareSerial.h>

#include "sensesp.h"

#include "sensesp/sensors/sensor.h"
#include "sensesp/signalk/signalk_output.h"
#include "sensesp/system/lambda_consumer.h"
#include "sensesp/transforms/lambda_transform.h"
#include "sensesp_app_builder.h"
#include "sensesp/ui/ui_controls.h"

#include "DS1603L.h"
#include <display.h>
#include <control_button.h>
#include <arduino-timer.h>

using namespace sensesp;

// The setup function performs one-time application initialization.
// Use the global Serial2 object provided by the ESP32 Arduino core


// Tank dimension configuration parameters
// Create config paths as String objects (required by constructor)
// Declare variables to hold the values
float tank_length_value = 1.0;
float chamferHeight_value = 3000.0; 
float tank_height_value = 70.0;

String tank_length_path = "/Tank/Length";
String chamferHeight_path = "/Tank/ChamferHeight";
String tank_height_path = "/Tank/Height";


HardwareSerial sensorSerial(2);  // Use Serial2 for the sensor connection.
DS1603L sensor(&sensorSerial);

uint read_level_callback() { 
  auto level =  0;
  if ( 1) {
    level =sensor.readSensor();;  // Return the water level in mm.
  } else {
    level= 0;  // Return 0 if no valid reading was received.
  }
  // Log the reading for debugging purposes.
  ESP_LOGD("DS1603L", "got: %d mm statU: %d", level,sensor.getStatus());

  
  return level;
}
void setup() {
  SetupLogging(ESP_LOG_DEBUG);

  // Construct the global SensESPApp() object
  SensESPAppBuilder builder;
  sensesp_app = (&builder)
                    // Set a custom hostname for the app.
                    ->set_hostname("my-tank-sensor")
                    // Optionally, hard-code the WiFi and Signal K server
                    // settings. This is normally not needed.
                    //->set_wifi_client("My WiFi SSID", "my_wifi_password")
                    //->set_wifi_access_point("My AP SSID", "my_ap_password")
                    //->set_sk_server("192.168.10.3", 80)
                    ->get_app();


                    
  sensorSerial.begin(9600, SERIAL_8N1, 16, 17); 
  sensor.begin(); 
  // Read the sensor every 5 seconds
  unsigned int read_interval = 2000;
  auto ds1603l_sensor = std::make_shared<RepeatSensor<uint16_t>>(
      read_interval, read_level_callback);
  // Connect the sensor to Signal K output. This will publish the
  // sensor value to the Signal K server every time it changes.
  auto ds1603l_metadata = std::make_shared<SKMetadata>("mm", "Water level in mm");
  auto ds1603l_sk_output = std::make_shared<SKOutput<uint16_t>>(
      "sensors.water_level",               // Signal K path
      "/Sensors/Water Level",              // configuration path, used in the
                                           // web UI and for storing the
                                           // configuration
      ds1603l_metadata
  );

  auto tank_length = std::make_shared<NumberConfig> (tank_length_value, tank_length_path);
  auto tank_height = std::make_shared<NumberConfig> (tank_height_value, tank_height_path);
  auto chamferHeight = std::make_shared<NumberConfig> (chamferHeight_value, chamferHeight_path);

  // Create  display object
  auto display = std::make_shared<Display>();

  // Create timer with shared_ptr as template parameter
  Timer<16, millis, std::shared_ptr<Display>> timer;

  // Update display every 1000ms using shared_ptr
    timer.every(1000, [](std::shared_ptr<Display> disp) -> bool {
        disp->updateDisplay();
        return true; // Keep repeating
    }, display);

  // Create a control button on pin 15
  auto control_button = std::make_shared<ControlButton>(15);
  //control_button->begin();

  // Set up button callbacks
control_button->setShortPressCallback([display]() {
    ESP_LOGI("Main", "Switching display ON");
    display->switchOnDisplay();
});

control_button->setLongPressCallback([display]() {
    ESP_LOGI("Main", "Switching display OFF");
    display->switchOffDisplay();
});

  ConfigItem(ds1603l_sk_output)
      ->set_title("Water Level SK Output Path")
      ->set_description("The SK path to publish the water level")
      ->set_sort_order(100);

  ConfigItem(tank_length)
      ->set_title("Tank Length")
      ->set_description("Length of the tank in millimeters")
      ->set_sort_order(10);
  
  ConfigItem(tank_height)
      ->set_title("Tank Height")
      ->set_description("Height of the tank in millimeters")
      ->set_sort_order(20);
  ConfigItem(chamferHeight)
      ->set_title("Chamfer Height")
      ->set_description("Height of the chamfer in millimeters")
      ->set_sort_order(30);

  ds1603l_sensor->connect_to(ds1603l_sk_output);
  

    // Transform the raw mm level into % full
  auto level_to_percent = std::make_shared<LambdaTransform<uint16_t, float>>(
      [tank_length, tank_height, chamferHeight, display](uint16_t level_mm) -> float {
        // Get current config values
        float length = tank_length->get_value();
        float height = tank_height->get_value();
        float chamfer = chamferHeight->get_value();
        float level = (float) level_mm;

        // Sanity check and clamp
        if (level < 0) level = 0;
        if (level > height) level = height;

        // Total cross-sectional area (width cancels out)
        float full_area = length * height - 0.5f * length * chamfer;
        float current_area;

        if (level <= chamfer) {
          current_area = (length / (2.0f * chamfer)) * level * level;
        } else {
          float chamfer_area = 0.5f * length * chamfer;
          float rectangle_area = length * (level - chamfer);
          current_area = chamfer_area + rectangle_area;
        }

        float percent = (current_area / full_area) * 100.0f;
        if (percent > 100.0f) percent = 100.0f;
        if (percent <= 0.0f) percent = 0.0f;

        // Update the display with the new level and percent
        display->updateLevel(level_mm);
        display->updatePercent(percent);

        return percent;
      }
  );

  auto fill_percent_metadata = std::make_shared<SKMetadata>("%", "Tank fill percentage");
  auto fill_percent_output = std::make_shared<SKOutput<float>>(
      "sensors.water_fill_percent",
      "/Sensors/Water Fill Percent",
      fill_percent_metadata
  );

  ConfigItem(fill_percent_output)
      ->set_title("Water Tank Fill % Output Path")
      ->set_description("The SK path to publish water tank fill %")
      ->set_sort_order(110);

  // Connect sensor -> transform -> SK output
  ds1603l_sensor->connect_to(level_to_percent)->connect_to(fill_percent_output);
  


  while (true) {
    loop();
    timer.tick();  // Call the timer tick function to process any scheduled tasks
  }
}

void loop() { event_loop()->tick(); }
