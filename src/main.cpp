

#include <memory>
#include <HardwareSerial.h>

#include "sensesp.h"

#include "sensesp/sensors/sensor.h"
#include "sensesp/signalk/signalk_output.h"
#include "sensesp/system/lambda_consumer.h"
#include "sensesp_app_builder.h"

#include "DS1603L.h"

using namespace sensesp;

// The setup function performs one-time application initialization.
// Use the global Serial2 object provided by the ESP32 Arduino core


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
  ESP_LOGD ("DS1603L", "data buff: 0x%X raw byte: %d, count: %d %d", sensor.serialData, sensor.raw, sensor.count, sensor.count2);
  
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


                    
  //sensorSerial.begin(9600);                         // Sensor transmits its data at 9600 bps.
  sensorSerial.begin(15200, 9600, 16, 17); 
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
  ConfigItem(ds1603l_sk_output)
      ->set_title("Water Level SK Output Path")
      ->set_description("The SK path to publish the water level")
      ->set_sort_order(100);
  ds1603l_sensor->connect_to(ds1603l_sk_output);
  

      
  while (true) {
    loop();
  }
}

void loop() { event_loop()->tick(); }
