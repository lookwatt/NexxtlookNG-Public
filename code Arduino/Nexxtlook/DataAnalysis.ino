/*
 *  Data analysis functions
 *
 *  !!! BLE callbacks are no re-entrant !!!
 *  Hence function DataAnalyser and functions called by it 
 *  may not call a command.
 *  Use <do_something> flags processed by main loop instead.
 *
 *
 */



// State variables
// Device Information
String Model_Number;
String Serial_Number;
String Firmware_Revision;
String Hardware_Revision;

// Charging Data
uint32_t charging_seconds;
String discriminator;
String ChargingStatus;
float charging_energy;
uint8_t phase_count;
uint32_t grid_ts;
float grid_L1;
float grid_L2;
float grid_L3;
int16_t grid_consumed;
uint16_t grid_interval;
uint32_t advanced_ts;
uint16_t Iavailable;
long GridPower;
float CarPower;
String CarPowerMode;
uint32_t car_ts;
float car_L1;
float car_L2;
float car_L3;
float car_P1;
float car_P2;
float car_P3;
float CarCurrent;
// Generic data
uint32_t GenStatus_code;
String GenericStatus;
int Imax;
int Imin;
int I_evse_max;
int I_evse_min;
int Ipeak;  // aka Icapacity
String ChargeModeStr;
String ConnectionType;
String Week_Start;
String Week_End;
String Weekend_Start;
String Weekend_End;
uint8_t ChargingPhases;

// additional state variables
float cumulated_energy;         // integrator buffer
float energy_history[HISTORY];  // fifo of monthly energy
uint16_t monthIdx[HISTORY];     // fifo month value
float prev_charging_energy;     // N-1 memory to detect reset of measured data
String prev_status;             // used to detect unplug action and save data


/*
 *  Helper method to return 
 *  grid timestamp
 *
 */
uint32_t GetGridTs() {
  return grid_ts;
}


/*
 *  Helper method to return 
 *  charging energy
 *
 */
float GetChargingEnergy() {
  return charging_energy;
}


/*
 *  Helper method to return 
 *  previous charging energy
 *
 */
float GetPrevChargingEnergy() {
  return prev_charging_energy;
}


/*
 *  Restore historical data from NVS and SPIFFS
 *  
 *
 */
bool RestoreData() {
  cumulated_energy = prefs.getFloat("CumEnergy", 0.0);

  // initialize data arrays
  for (uint8_t i = 0; i < HISTORY; i++) {
    monthIdx[i] = 0;
    energy_history[i] = 0.0;
  }

  if (!SPIFFS.exists(ENERGY_LOG_FILE)) {
    return true;  // at 1st run we don't yet have a log file
  }

  strBuf = "";
  readFile(SPIFFS, ENERGY_LOG_FILE, strBuf);
  uint16_t count = 0;  // file read integrity check
  uint16_t start = 0;

  for (uint8_t i = 0; i < HISTORY; i++) {
    uint16_t stop = strBuf.indexOf(',', start);
    if (stop > 0) {
      count++;
      String val = strBuf.substring(start, stop);
      monthIdx[i] = val.toInt();
      start = stop + 1;
      stop = strBuf.indexOf(';', start);
      if (stop > 0) {
        count++;
        val = strBuf.substring(start, stop);
        energy_history[i] = val.toFloat();
        start = stop + 1;
      }
    }
  }

  if (count != 2 * HISTORY) {
    Serial.print("count=");
    Serial.println(count);
    return false;  // failed to read all data
  }
  return true;  // success
}


/*
 *  Save energy usage history to SPIFFS
 *  
 *
 */
void SaveEnergyHistory() {
  static char buf[16 * HISTORY];
  uint16_t buflen = 0;
  for (uint8_t i = 0; i < HISTORY; i++) {
    buflen += sprintf(buf + buflen, "%d,%0.1f;", monthIdx[i], energy_history[i]);
  }
  writeFile(SPIFFS, ENERGY_LOG_FILE, buf);
}


/*
 *  Store long term data to NVS and SPIFFS
 *  
 *
 */
void StoreData() {
  if (!TimeSyncValid()) return; 
  uint16_t m = (year() - 2000) * 12 + (month() - 1);  // calculate unique month reference
  uint16_t idx = m % HISTORY;                                       // history fifo index
  uint16_t idxnext = (idx + 1) % HISTORY;

  cumulated_energy += prev_charging_energy;
  monthIdx[idx] = m;
  energy_history[idx] += prev_charging_energy;
  prefs.putFloat("CumEnergy", cumulated_energy);

  // reset data for next month (rolling FIFO)
  if (energy_history[idxnext] != 0.0) {
    energy_history[idxnext] = 0.0;
    monthIdx[idxnext] = 0;
  }
}



/*
 *
 *
 */
void ChargingBasic(uint8_t* pData) {
  charging_seconds = (uint32_t)pData[0] | (uint32_t)pData[1] << 8;

  // discriminator state
  switch (pData[2]) {
    case 1:
      discriminator = "Started";
      break;
    case 2:
      discriminator = "Charging";
      break;
    case 3:
      discriminator = "Stopped";
      break;
    default:
      discriminator = "Unknown";
  }

  // charging status
  switch (pData[3]) {
    case 'B':
      //value = 1;
      ChargingStatus = "Plugged";
      break;
    case 'C':
    case 'D':
      //value = 2;
      ChargingStatus = "Charging";
      break;
    case 'E':
      //value = 3;
      ChargingStatus = "Fault";
      break;
    default:
      //value = 4;
      ChargingStatus = "Unplugged";
      break;
  }

  uint64_t energy = (uint64_t)pData[8] | (uint64_t)pData[9] << 8;
  energy |= (uint64_t)pData[10] << 16 | (uint64_t)pData[11] << 24;
  energy |= (uint64_t)pData[12] << 32;
  charging_energy = energy / 1000.0;

  // integrate energy for long term sum
  if ((ChargingStatus == "Unplugged") && (prev_status != "Unplugged")) {
    // assume end of charging
    StoreData();        // save to NVS
    StoreUserEnergy();  // save data for private user if any
    // Serial.println("Cumulated Energy saved to NVS");
    do_save_to_file = true ;  // trigger saving data to SPIFFS
  } else if (charging_energy > 0.0) {
    prev_charging_energy = charging_energy;
  }
  prev_status = ChargingStatus;
  phase_count = pData[13];

  do_publish_basic = true;
}


/*
 *
 *
 */
void ChargingGrid(uint8_t* pData) {
  grid_ts = (uint32_t)pData[0] | (uint32_t)pData[1] << 8;
  grid_ts |= (uint32_t)pData[2] << 16 | (uint32_t)pData[3] << 24;
  grid_L1 = getShort(pData, 4) / 10.0;
  grid_L2 = getShort(pData, 6) / 10.0;
  grid_L3 = getShort(pData, 8) / 10.0;
  grid_consumed = getShort(pData, 10);
  grid_interval = getShort(pData, 12);
  // Interval is a counter that goes from 0->900 (15 minutes)
  do_publish_grid = true;
}


/*
 *
 *
 */
void ChargingCar(uint8_t* pData) {
  car_ts = (uint32_t)pData[0] | (uint32_t)pData[1] << 8;
  car_ts |= (uint32_t)pData[2] << 16 | (uint32_t)pData[3] << 24;
  car_L1 = getShort(pData, 4) / 10.0;
  car_L2 = getShort(pData, 6) / 10.0;
  car_L3 = getShort(pData, 8) / 10.0;
  car_P1 = getShort(pData, 10) / 1000.0;
  car_P2 = getShort(pData, 12) / 1000.0;
  car_P3 = getShort(pData, 14) / 1000.0;
  CarCurrent = car_L1 + car_L2 + car_L3;
  do_publish_charging = true;
}


/*
 *
 *
 */
void ChargingAdvanced(uint8_t* pData) {
  int mode_eco_threshold;
  advanced_ts = (uint32_t)pData[0] | (uint32_t)pData[1] << 8;
  advanced_ts |= (uint32_t)pData[2] << 16 | (uint32_t)pData[3] << 24;
  Iavailable = getShort(pData, 4);
  (uint16_t) pData[4] | (uint16_t)pData[5] << 8;
  GridPower = (long)getInt(pData, 6);
  long power = (long)getInt(pData, 10);
  CarPower = power / 1000.0;

  if (CarCurrent == 0) {
    CarPowerMode = "Not charging";
  } else {
    switch (phase_count) {
      case 1:
        mode_eco_threshold = charging_mode_eco_mono_threshold;
        break;
      case 2:
        mode_eco_threshold = charging_mode_eco_bi_threshold;
        break;
      case 3:
        mode_eco_threshold = charging_mode_eco_tri_threshold;
        break;
      default:
        mode_eco_threshold = 0;
    }
    if (CarCurrent < mode_eco_threshold) {
      CarPowerMode = "Eco";
    } else {
      CarPowerMode = "Max";
    }
  }
  do_publish_advanced = true;
}



/*
 *
 *
 */
void GenericData_4003(uint8_t* pData, uint8_t len) {
  // Get the epoch time integer from the BLE
  time_t station_epoch = getInt(pData, 0);
  time_t local = local_epoch();
  // Convert epoch time to a human-readable format
  // Serial.print("Station time: ");
  // Serial.println(tm2datetime(station_epoch));
  // Serial.print("Local time: ");
  // Serial.println(tm2datetime(local));

  // compare time and trigger sync if needed
  if (abs(local - station_epoch) > 5) {  // no more than 5 s offset
    do_time_sync = true;
  }
}


/*
 *
 *
 */
void GenericData_5003(uint8_t* pData, uint8_t len) {
  for (uint8_t i = 0; i < len; i++) {
    SetGenData(pData[i], i);  // save data for write back
  }

  Imax = getInt8(pData, 0);
  I_evse_max = getInt8(pData, 1);
  uint8_t value = getInt8(pData, 2);
  switch (value) {
    case 0:
      ChargeModeStr = "Eco Private";
      break;
    case 1:
      ChargeModeStr = "Max Private";
      break;
    case 4:
      ChargeModeStr = "Eco Open";
      break;
    case 5:
      ChargeModeStr = "Max Open";
      break;
    default:
      ChargeModeStr = "unknown";
  }

  Imin = getInt8(pData, 3);
  uint8_t val = (3 & getInt8(pData, 4)) >> 1;  // strange algo, copied from app code analysis
  switch (val) {
    case 0:
      ConnectionType = "Mono/Tri+N";
      break;
    case 1:  // added, as the above val calculation should lead to only 0 or 1
    case 3:
      ConnectionType = "Tri";
      break;
    default:
      ConnectionType = "unknown";
  }

  Week_Start = getTimeString(getShort(pData, 5));
  Week_End = getTimeString(getShort(pData, 7));
  Weekend_Start = getTimeString(getShort(pData, 9));
  Weekend_End = getTimeString(getShort(pData, 11));

  // char week_string[20];
  // sprintf(week_string, "%s - %s", Week_Start, Week_End);
  // char weekend_string[20];
  // sprintf(weekend_string, "%s - %s", Weekend_Start, Weekend_End);
  // Serial.print("Maximum available capacity: ");
  // Serial.print(Imax);
  // Serial.println(" A");
  // Serial.print("Maximum car charging speed: ");
  // Serial.print(I_evse_max);
  // Serial.println(" A");
  // Serial.print("Mode (charge mode): ");
  // Serial.println(ChargeMode);
  // Serial.print("Offloading minimum: ");
  // Serial.print(Imin);
  // Serial.println(" A");
  // Serial.print("Connection type: ");
  // Serial.println(ConnectionType);
  // Serial.print("Week schema: ");
  // Serial.println(week_string);
  // Serial.print("Weekend schema: ");
  // Serial.println(weekend_string);

  // synchronize station time
  do_time_sync = true;
}


/*
 *
 *
 */
void GenericData_5006(uint8_t* pData, uint8_t len) {
  //Flag the config read as true
  size_t index = 0;
  bool found_b2 = false;

  // Declare variables outside the switch-case block
  // Select_call
  //auto select_call = id(select_mode).make_call();
  while (index < len - 1) {
    if (pData[index] == 0xB2) {
      found_b2 = true;
      index++;  // Move to the next byte after B2

      // Process the B2 map x
      while (index < len) {
        uint8_t key = pData[index++];
        uint8_t initial_byte = pData[index++];
        uint8_t major_type = initial_byte >> 5;
        uint8_t additional_info = initial_byte & 0x1F;
        uint64_t value = 0;

        if (additional_info < 24) {  // B2 Map Item
          value = initial_byte;
        } else if (additional_info == 24) {
          value = pData[index];
          index += 1;
        } else if (additional_info == 25) {
          value = (pData[index] << 8) | pData[index + 1];
          index += 2;
        }

        switch (key) {
          case 1:  // Charge Mode
            switch (value) {
              case 0:
                ChargeModeStr = String("Eco Private");
                break;
              case 1:
                ChargeModeStr = String("Max Private");
                break;
              case 4:
                ChargeModeStr = String("Eco Open");
                break;
              case 5:
                ChargeModeStr = String("Max Open");
                break;
              default:
                ChargeModeStr = String("unknown");
            }
            break;
          case 2:  //modbusSlaveAddress(2)
            break;
          case 3:  //cycleRate(3)
            break;
          case 4:  //iMax(4), 16 (max beschikbare capaciteit)
            Imax = value;
            break;
          case 5:  //iEvseMax(5), 16 (maximale laadsnelheid auto)
            I_evse_max = value;
            break;
          case 6:                //iEvseMin(6), 6 (minimale laadsnelheid auto)
            I_evse_min = value;  // in Nexxtender app, this variable is named "safe ="
            break;
          case 7:  //iLevel1(7), 6 (offloading minimum?)
            Imin = value;
            break;
          case 8:  //solarMode(8), 0
            break;
          case 9:  //phaseSeq(9), 0
            switch (value) {
              case 0:
                ConnectionType = String("Mono/Tri+N");
                break;
              case 3:
                ConnectionType = String("Tri");
                break;
              default:
                ConnectionType = String("unknown");
            }
            break;
          case 10:  //chargingPhases(10), 3
            ChargingPhases = value;
            break;
          case 11:  //blePin(11),
            break;
          case 12:  //touWeekStart(12)
            Week_Start = getTimeString(value);
            break;
          case 13:  //touWeekStop(13)
            Week_End = getTimeString(value);
            break;
          case 14:  //touWeekendStart(14), 0
            Weekend_Start = getTimeString(value);
            break;
          case 15:  //touWeekendStop(15), 0
            Weekend_End = getTimeString(value);
            break;
          case 16:  //timezone(16), 0
            break;
          case 17:  //relayOffPeriod(17), 5
            break;
          case 18:  //externalRegulation(18), 0
            break;
          case 19:  //iCapacity(19); 16/15
            Ipeak = value;
          default:
            break;
        }
      }
      break;  // Exit the loop once B2 map is found
    } else {
      index++;  // Move to the next byte
    }

    // char week_string[20];
    // sprintf(week_string, "%s - %s", Week_Start, Week_End);
    // char weekend_string[20];
    // sprintf(weekend_string, "%s - %s", Weekend_Start, Weekend_End);
    // Serial.print("Maximum available capacity: ");
    // Serial.print(Imax);
    // Serial.println(" A");
    // Serial.print("Offloading minimum: ");
    // Serial.print(Imin);
    // Serial.println(" A");
    // Serial.print("Maximum car charging speed: ");
    // Serial.print(I_evse_max);
    // Serial.print("Minimum car charging speed: ");
    // Serial.print(I_evse_min);
    // Serial.println(" A");
    // Serial.print("Peak consumption limit: ");
    // Serial.print(Ipeak);
    // Serial.println(" A");
    // Serial.print("Mode (charge mode): ");
    // Serial.println(ChargeMode);
    // Serial.print("Connection type: ");
    // Serial.println(ConnectionType);
    // Serial.print("Charging Phases: ");
    // Serial.println(ChargingPhases);
    // Serial.print("Week schema: ");
    // Serial.println(week_string);
    // Serial.print("Weekend schema: ");
    // Serial.println(weekend_string);
  }

  if (!found_b2) {
    Serial.println("Generic Data 5006 - B2 map not found in the CBOR data.");
  }
}


/*
 *
 *
 */
void GetGenericStatus(uint8_t* pData) {
  GenStatus_code = (uint32_t)pData[0] | (uint32_t)pData[1] << 8;

  // Switch statement to handle different cases
  switch (GenStatus_code) {
    case 0x0001:
      GenericStatus = "Unlocked";
      break;
    case 0x0002:
      GenericStatus = "Unlocked force max";
      break;
    case 0x0003:
      GenericStatus = "Unlocked force eco";
      break;
    case 0x0005:
      // assumption on the meaning of this code
      GenericStatus = "Start charging - unplugged";
      break;
    case 0x3001:
    case 0x3002:
      GenericStatus = "Badge Wait Add";
      break;
    case 0x3004:
      GenericStatus = "Badge Wait Delete";
      break;
    case 0x3005:
      GenericStatus = "Badge Next";
      break;
    case 0x3007:
      GenericStatus = "Badge Finish";
      break;
    case 0x3008:
      GenericStatus = "Badge Added";
      break;
    case 0x3009:
      GenericStatus = "Badge Exists";
      break;
    case 0x4001:
      GenericStatus = "Time Set READY";
      do_time_write = true;
      break;
    case 0x4002:
      GenericStatus = "Time Set SUCCESS";
      break;
    case 0x4003:
      GenericStatus = "Time read POPPED";
      break;
    case 0x5001:
      GenericStatus = "Config Set READY";
      do_config_write = true;
      break;
    case 0x5004:
      GenericStatus = "Config Set CBOR READY";
      break;
    case 0x5002:
    case 0x5005:
      GenericStatus = "Config write SUCCESS";
      break;
    case 0x5003:
    case 0x5006:
      GenericStatus = "Config read POPPED";
      break;
    default:
      GenericStatus = "UNKNOWN";
      Serial.print("Generic Status -- code : ");
      Serial.println(GenStatus_code, HEX);
  }
  // Serial.print("Generic Status : ");
  // Serial.println(GenericStatus);
}


/*
 *  dispatch data analysis according to callback uuid
 *
 */
void DataAnalyser(uint8_t key, uint8_t* pData, uint8_t len) {
  switch (key) {
    case 0xcf:
      ChargingBasic(pData);
      break;
    case 0xd0:
      ChargingGrid(pData);
      break;
    case 0xda:
      ChargingCar(pData);
      break;
    case 0xdb:
      ChargingAdvanced(pData);
      break;
    case 0xde:
      GetGenericStatus(pData);
      break;
    case 0xdf:
      // due to sync error, do not use Generic Status to discriminate
      // but payload properties
      if (len == 4) {
        GenericData_4003(pData, len);
      } else {
        if (!check_crc(pData, len)) {
          Serial.println("GenericData CRC error");
          break;
        }  // CRC valid for next test
        if (len == 15) {
          GenericData_5003(pData, len);
        } else {
          GenericData_5006(pData, len);
        }
      }
      break;
    default:
      Serial.print("Other key id: ");
      Serial.println(key, HEX);
      Serial.print("data length: ");
      Serial.println(len);
      Serial.print("payload: ");
      for (int i = 0; i < len; i++) {
        Serial.print(pData[i], HEX);
        Serial.print(" ");
      }
      Serial.println();

      break;  // required ta have at least one instruction in the default section
  }
}


/*
 *  Retrieve Device information
 *
 */
void DeviceInformation() {
  NimBLEAttValue value;
  value = ReadCharacteristic(device_information_serviceUUID, model_number_charUUID, false, false);
  Model_Number = value.c_str();
  value = ReadCharacteristic(device_information_serviceUUID, serial_number_charUUID, false, false);
  Serial_Number = value.c_str();
  value = ReadCharacteristic(device_information_serviceUUID, firmware_revision_charUUID, false, false);
  Firmware_Revision = value.c_str();
  value = ReadCharacteristic(device_information_serviceUUID, hardware_revision_charUUID, false, false);
  Hardware_Revision = value.c_str();

  // Serial.print("Model Number: ");
  // Serial.println(Model_Number);
  // Serial.print("Serial Number: ");
  // Serial.println(Serial_Number);
  // Serial.print("Firmware Revision: ");
  // Serial.println(Firmware_Revision);
  // Serial.print("Hardware Revision: ");
  // Serial.println(Hardware_Revision);

  // Serial.print("ModelNr0: ");
  // Serial.println(ModelNr0);
  // Serial.print("ModelNr1: ");
  // Serial.println(ModelNr1);
  // Serial.print("SerialNr1: ");
  // Serial.println(SerialNr1);

  // test if connected to the right device
  // Note : test modified for Serial_Number due to different Charging Station firmware versions
  if ((Model_Number != ModelNr0) || (Hardware_Revision != ModelNr1) || !Serial_Number.endsWith(SerialNr1)) {
    disconnectFromServer();
    Serial.println("Not connected to the right device");
  } else {
    Serial.println("Connected to the right device");
  }
}


/*
 *   
 *  
 *
 */
void PrintAttributeValue(String descr, NimBLEAttValue value) {
  uint8_t* pData = (uint8_t*)value.data();
  uint16_t len = value.length();
  Serial.print(descr);
  Serial.println(value.c_str());
  Serial.print("- Value length: ");
  Serial.print(len);
  Serial.print(" - data: ");
  for (int i = 0; i < len; i++) {
    Serial.print(pData[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
}


#ifdef MQTT
/*
 *   
 *  Publish data on MQTT
 *
 */
void PublishBasic() {
  static char buf[256];
  sprintf(buf, "{\"chsec\":%d,\"discri\":\"%s\",\"status\":\"%s\",\"energy\":%f,\"cumenergy\":%f,\"PhCount\":%d}",
          charging_seconds, discriminator, ChargingStatus, charging_energy, cumulated_energy, phase_count);
  MQTT_publish("basic", buf);
}

/*
 *   
 *  Publish data on MQTT
 *
 */
void PublishGrid() {
  static char buf[256];
  sprintf(buf, "{\"gTs\":%d,\"giL1\":%f,\"giL2\":%f,\"giL3\":%f,\"gConso\":%d,\"gInterval\":%d}",
          grid_ts, grid_L1, grid_L2, grid_L3, grid_consumed, grid_interval);
  MQTT_publish("grid", buf);
}

/*
 *   
 *  Publish data on MQTT
 *
 */
void PublishCharging() {
  static char buf[256];
  sprintf(buf, "{\"cTs\":%d,\"ciL1\":%f,\"ciL2\":%f,\"ciL3\":%f,\"cP1\":%f,\"cP2\":%f,\"cP3\":%f}",
          car_ts, car_L1, car_L2, car_L3, car_P1, car_P2, car_P3);
  MQTT_publish("charging", buf);
}

/*
 *   
 *  Publish data on MQTT
 *
 */
void PublishAdvanced() {
  static char buf[256];
  sprintf(buf, "{\"aTs\":%d,\"Icap\":%d,\"gP\":%d,\"cP\":%f,\"cPmode\":\"%s\"}",
          advanced_ts, Iavailable, GridPower, CarPower, CarPowerMode);
  MQTT_publish("advanced", buf);
}
#endif


#ifdef LOG
/*
 *   
 *  Log data on serial interface
 *
 */
void LogBasic() {
  Serial.printf("log|{\"chsec\":%d,\"discri\":\"%s\",\"status\":\"%s\",\"energy\":%f,\"cumenergy\":%f,\"PhCount\":%d}\n",
                charging_seconds, discriminator, ChargingStatus, charging_energy, cumulated_energy, phase_count);
}

/*
 *   
 *  Log data on serial interface
 *
 */
void LogAdvanced() {
  Serial.printf("log|{\"aTs\":%d,\"Icap\":%d,\"gP\":%d,\"cP\":%f,\"cPmode\":\"%s\"}\n",
                advanced_ts, Iavailable, GridPower, CarPower, CarPowerMode);
}

/*
 *   
 *  Log data on serial interface
 *
 */
void LogGrid() {
  Serial.printf("log|{\"gTs\":%d,\"giL1\":%f,\"giL2\":%f,\"giL3\":%f,\"gConso\":%d,\"gInterval\":%d}\n",
                grid_ts, grid_L1, grid_L2, grid_L3, grid_consumed, grid_interval);
}

/*
 *   
 *  Log data on serial interface
 *
 */
void LogCharging() {
  Serial.printf("log|{\"cTs\":%d,\"ciL1\":%f,\"ciL2\":%f,\"ciL3\":%f,\"cP1\":%f,\"cP2\":%f,\"cP3\":%f}\n",
                car_ts, car_L1, car_L2, car_L3, car_P1, car_P2, car_P3);
}
#endif

//-------------------------- end of file ----------------------------------------------------------