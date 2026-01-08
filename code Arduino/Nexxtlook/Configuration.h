/*
 *  User parameters
 *
 *
 *
 */

#ifndef CONFIGURATION_H
#define CONFIGURATION_H

// to filter some code section during development
// #define DEV_MODE
// #define LOG
// #define MQTT     

// SPIFFS file names
#define USER_LIST_FILE  "/UserList.csv"
#define ENERGY_LOG_FILE "/Energy.csv"
#define HISTORY_FILE    "/UserHistory.csv"

// critical : to be conserved
#define DEVICE_NAME "HOME"
#define HOSTNAME "nexxtlook"
#define SECRET "76-82-239-62-169-150-149-223"
#define MAX_SN_COUNT 3
#define MAX_PRIV_USERS 8
#define HISTORY 13  

// model number and serial number (e.g.)
#define _PN0 "60211"
#define _PN1 "A?"
#define _SN0 ""
#define _SN1 "" 
#define _SN2 "" 

// WiFi parameters
#define SSID ""
#define WIFIPASSWD ""
#define APSSID "Nexxtlook-AP"
#define AP_PASSWD ""
#define IP_ADDRESS  "192.168.0.XXX"
#define GW_ADDRESS  "192.168.0.XXX"
#define SUBNET_MASK "255.255.255.0"
#define MQTT_BROKER_ADDRESS ""
#define MQTT_BROKER_PORT   1883

// Charging station parameters and limits
// Single phase (6A + 2 margin)
#define charging_mode_eco_mono_threshold 8
// Bi-phase (12A + 2 margin)
#define charging_mode_eco_bi_threshold 14
// Tri-phase (18A + 2 margin)
#define charging_mode_eco_tri_threshold 20

#define MIN_CHARGING 6
#define MAX_CAR_CHARGING 32
#define MAX_GRID_CAPACITY 63

// hardware configuration
#define BUTTON_PIN 0

// reboot after configuration
#define MAX_COUNTDOWN 10

#endif

//-------------------------- end of file ----------------------------------------------------------
