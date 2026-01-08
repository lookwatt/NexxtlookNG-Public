/**
 * Nexxlook
 *
 * Web application over WiFi 
 * to manage PowerDale charging station
 *
 *
 *
 */

#include <stddef.h>
#include <Arduino.h>
#include <Preferences.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <AsyncTCP.h>
#include <NTPClient.h>
#include <ESPAsyncWebServer.h>
#include <TimeLib.h>
#include <Timezone.h>
#include <PubSubClient.h>  // To uncomment for MQTT
#include "NimBLEDevice.h"  // version 1.4.3 required for compatibility
#include "FS.h"
#include "SPIFFS.h"
#include "UUID.h"
#include "Configuration.h"

// state and action flags
bool shouldReboot = false;
bool APmode = false;
bool doConnect = false;
bool connected = false;
bool doScan = false;
bool do_once = false;
bool do_time_read = false;
bool do_time_sync = false;
bool do_time_write = false;
bool do_config_read = false;
bool do_config_old_read = false;
bool do_config_old_send = false;  // activated by changes in parameters
bool do_config_write = false;
bool do_publish_basic = false;
bool do_publish_advanced = false;
bool do_publish_grid = false;
bool do_publish_charging = false;
bool do_save_to_file = false;
bool WebConfig = false;  // configuration through web interface

// loop counter for periodic actions
uint64_t loop_count = 0;
int reboot_counter = MAX_COUNTDOWN;

// pre-allocate memory to buffers for file reading and writing
String strBuf;


/*
 *  Initialization
 *
 */
void setup() {
  strBuf.reserve(16 * MAX_PRIV_USERS * HISTORY);  // reserve memory
  delay(2000);
  FS_setup();
  Serial.begin(115200);
  Serial.println("Starting Nexxtlook application...");


  InitNVS();
  GetESPchipid();
  CheckFw();

  // read or get config and initialize parameters
  Param_setup();

  if (!APmode) {
    if (!RestoreData()) {
      Serial.println("failed to restore global data");
    }
    if (!RestoreUserData()) {
      Serial.println("failed to restore user data");
    }
    if (!RestoreHistoricalUserData()) {
      Serial.println("failed to restore historical data");
    }

    // test
    listDir(SPIFFS, "/", 0);
    // FS_test();
    // readFile(SPIFFS, USER_LIST_FILE, strBuf);
    // Serial.println(strBuf);
    // readFile(SPIFFS, ENERGY_LOG_FILE, strBuf);
    // Serial.println(strBuf);
    // readFile(SPIFFS, HISTORY_FILE, strBuf);
    // Serial.println(strBuf);

    // DumpConfigData();
    WiFi_NTP_setup();
    WebServer_setup();
  }

  BLE_setup();

  if (APmode) {                          // reboot after attempt to connect with charging station
    reboot_counter = MAX_COUNTDOWN - 1;  // about 200s as scan timeout is 20s
  }
}  // End of setup.


// This is the Arduino main loop function.
void loop() {

  // If the flag "doConnect" is true then we have scanned for and found the desired
  // BLE Server with which we wish to connect.  Now we connect to it.  Once we are
  // connected we set the connected flag to be true.
  if (doConnect == true) {
    connectToServer();
    doConnect = false;
  }

  // If we are connected to a peer BLE Server, handle information exchange
  if (connected && !do_once) {
    DeviceInformation();
    delay(1000);  // wait x ms
  }

  // the connection status may change if not connected to the right device
  if (connected) {
    if (!APmode) {
      if (!do_once) {
        do_once = true;
        // setup callbacks
        ReadCharacteristic(receive_serviceUUID, charging_basic_charUUID, true, false);
        ReadCharacteristic(receive_serviceUUID, charging_grid_charUUID, true, false);
        ReadCharacteristic(receive_serviceUUID, charging_car_charUUID, true, false);
        ReadCharacteristic(receive_serviceUUID, charging_advanced_charUUID, true, false);

        ReadCharacteristic(receive_serviceUUID, generic_status_charUUID, true, false);
        ReadCharacteristic(receive_serviceUUID, generic_data_charUUID, true, false);

        delay(1000);  // wait x ms
        // initialization of configuration and time
        cmd_read_config_old();
      }

      // handle pending actions
      if (do_time_read) {
        do_time_read = false;
        // Serial.println("send command time read");
        cmd_read_time();
        delay(5000);
      }

      if (do_time_sync) {
        do_time_sync = false;
        // Serial.println("send command time write");
        cmd_sync_time();
        delay(5000);  // allow processing delay by the charging station
      }

      if (do_time_write) {
        do_time_write = false;
        // Serial.println("send time data");
        cmd_write_time();
        delay(5000);  // allow processing delay by the charging station
      }

      if (do_config_read) {
        do_config_read = false;
        // Serial.println("send command read config");
        cmd_read_config();
        delay(5000);  // allow processing delay by the charging station
      }

      if (do_config_old_read) {
        do_config_old_read = false;
        // Serial.println("send command read config old");
        cmd_read_config_old();
        delay(5000);  // allow processing delay by the charging station
      }

      if (do_config_old_send) {
        do_config_old_send = false;
        // Serial.println("send command config_old");
        cmd_send_config_old();
        delay(5000);  // allow processing delay by the charging station
      }

      if (do_config_write) {
        do_config_write = false;
        // Serial.println("send config data");
        cmd_write_config();
        delay(5000);  // allow processing delay by the charging station
      }

      if (do_save_to_file) {
        do_save_to_file = false;
        // save data history to SPIFFS
        SaveEnergyHistory();
        SaveUserHistory();
      }

      if (do_publish_basic) {
        do_publish_basic = false;
#ifdef MQTT
        PublishBasic();
#endif
#ifdef LOG
        LogBasic();
#endif
      }

      if (do_publish_advanced) {
        do_publish_advanced = false;
#ifdef MQTT
        PublishAdvanced();
#endif
#ifdef LOG
        LogAdvanced();
#endif
      }

      if (do_publish_grid) {
        do_publish_grid = false;
#ifdef MQTT
        PublishGrid();
#endif
#ifdef LOG
        LogGrid();
#endif
      }

      if (do_publish_charging) {
        do_publish_charging = false;
#ifdef MQTT
        PublishCharging();
#endif
#ifdef LOG
        LogCharging();
#endif
      }

      // trigger periodic actions
      if (loop_count % 30000 == 0) {  // every xx s
        do_config_read = true;
        do_config_old_read = true;
        do_time_read = true;
      }

      if (--loop_count == 0) {
        loop_count = 10000000;
      }
    }

  } else {
    doScan = true;
    do_once = false;
    NimBLEDevice::getScan()->start(20);  // to start scan after disconnect or timeout
  }

  if (APmode && (reboot_counter > 0)) {  // reboot after attempt to connect with charging station
    reboot_counter--;
    if (connected) {
      reboot_counter = 0;
      delay(7000);  // to allow time for display
    }
    if (reboot_counter == 0) shouldReboot = true;
  }

  if (shouldReboot) {
    delay(3000);  // wait x ms
    Serial.println("Rebooting...");
    delay(2000);
    ESP.restart();
  }

#ifdef MQTT
  mqtt_update();
#endif
  delay(1);  // Delay between loops.
}  // End of loop


//-------------------------- end of file ----------------------------------------------------------
