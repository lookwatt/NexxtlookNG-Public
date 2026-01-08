/*
 *  Bluetooth services and characteristics definition
 *
 *
 *
 */

#ifndef UUID_H
#define UUID_H

// Default services
#define Generic_access_serviceUUID      "1800"              // primary service (not used in app)
#define Generic_attribute_serviceUUID   "1801"              // primary service (not used in app)

// Device information service and characteristics
#define device_information_serviceUUID  "180a"              // primary service (device information)
#define model_number_charUUID           "2a24"                                    // read and write
#define serial_number_charUUID          "2a25"                                    // read and write
#define firmware_revision_charUUID      "2a26"                                    // read and write
#define hardware_revision_charUUID      "2a27"                                    // read and write
#define date_UTC                        "2aed"  // not used at this stage (02/05/24)  -- not seen by nRF connect

//  Receive service (used by all except device information)
#define receive_serviceUUID             "fd47416a-95fb-4206-88b5-b4a8045f75c1"    // primary service

// The characteristics of the remote service we are interested in.
// common prefix: fd47416a-95fb-4206-88b5-b4a8045f75

// Generic data
#define generic_command_charUUID        "fd47416a-95fb-4206-88b5-b4a8045f75dd"    // write
#define generic_status_charUUID         "fd47416a-95fb-4206-88b5-b4a8045f75de"    // read and notify
#define generic_data_charUUID           "fd47416a-95fb-4206-88b5-b4a8045f75df"    // read and notify

// Charging data
#define charging_charUUID               "fd47416a-95fb-4206-88b5-b4a8045f75ce"    // not seen by nRF connect
#define charging_basic_charUUID         "fd47416a-95fb-4206-88b5-b4a8045f75cf"    // read and notify 
#define charging_grid_charUUID          "fd47416a-95fb-4206-88b5-b4a8045f75d0"    // read and notify
#define charging_car_charUUID           "fd47416a-95fb-4206-88b5-b4a8045f75da"    // read and notify
#define charging_advanced_charUUID      "fd47416a-95fb-4206-88b5-b4a8045f75db"    // read and notify

// Transactions (CDR = Charge Data Record ???)
#define CDR_charUUID                    "fd47416a-95fb-4206-88b5-b4a8045f75c1"    // not seen by nRF connect
#define CDR_command_charUUID            "fd47416a-95fb-4206-88b5-b4a8045f75c2"    // write
#define CDR_status_charUUID             "fd47416a-95fb-4206-88b5-b4a8045f75c3"    // read and notify
#define CDR_record_charUUID             "fd47416a-95fb-4206-88b5-b4a8045f75c4"    // read

// Other defined in decompiled application
//  CCDT seems to be related to charging accounts (see AtHomeNetworkManager in decompiled Nexxtender_Installer)
#define CCDT_charUUID                   "fd47416a-95fb-4206-88b5-b4a8045f75c5"    // not seen by nRF connect
#define CCDT_command_charUUID           "fd47416a-95fb-4206-88b5-b4a8045f75c6"    // write
#define CCDT_status_charUUID            "fd47416a-95fb-4206-88b5-b4a8045f75c7"    // read and notify
#define CCDT_record_charUUID            "fd47416a-95fb-4206-88b5-b4a8045f75c8"    // read

#define firmware_charUUID               "fd47416a-95fb-4206-88b5-b4a8045f75c9"    // not seen by nRF connect
#define firmware_command_charUUID       "fd47416a-95fb-4206-88b5-b4a8045f75ca"    // write
#define firmware_status_charUUID        "fd47416a-95fb-4206-88b5-b4a8045f75cb"    // read and notify
#define firmware_wanted_chunk_charUUID  "fd47416a-95fb-4206-88b5-b4a8045f75cc"    // read and notify
#define firmware_data_chunk_charUUID    "fd47416a-95fb-4206-88b5-b4a8045f75cd"    // write


// Other from ESPGatt.java
#define CCCD_UUID                       "00002902-0000-1000-8000-00805f9b34fb"    // not seen by nRF connect

// ESPGatt.java - UART (?) service - published service 
// Name : WFR-98cdac576510 -- MAC : 98:CD:AC:57:65:12  -- alternate published MAC address
#define RX_SERVICE_UUID                 "F4000001-F0A2-9B06-0C59-1BC4763B5C00"    // primary service
#define RX_CHAR_UUID                    "F4000002-F0A2-9B06-0C59-1BC4763B5C00"    // write (without response)
#define TX_CHAR_UUID                    "F4000003-F0A2-9B06-0C59-1BC4763B5C00"    // read and notify


#endif

//-------------------------- end of file ----------------------------------------------------------
