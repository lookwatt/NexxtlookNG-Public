/*
 *  Commands functions
 *
 *
 *
 *
 */


const uint8_t sync_time[] = { 0x01, 0x40 };
const uint8_t read_time[] = { 0x02, 0x40 };
const uint8_t start_charge_default[] = { 0x01, 0x00 };
const uint8_t start_charge_max[] = { 0x02, 0x00 };
const uint8_t start_charge_auto[] = { 0x03, 0x00 };
const uint8_t start_charge_eco[] = { 0x04, 0x00 };
const uint8_t stop_charging[] = { 0x06, 0x00 };
const uint8_t send_config_old[] = { 0x01, 0x50 };
const uint8_t read_config[] = { 0x04, 0x50 };
const uint8_t read_config_old[] = { 0x02, 0x50 };
const uint8_t dummy_break[] = { 0x07, 0x50 };

uint8_t GenDataBuf[16] = { 0 };  // to keep Rx data before re-writing

/*
 *  Helper method to return  
 *  Generic Data byte
 *
 */
uint8_t GetGenData(uint8_t i) {
  return GenDataBuf[i];
}

/*
 *  Helper method to set  
 *  Generic Data byte
 *
 */
void SetGenData(uint8_t val, uint8_t i) {
  GenDataBuf[i] = val;
}


void cmd_read_config() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, read_config, sizeof(read_config), false);
}

void cmd_read_config_old() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, read_config_old, sizeof(read_config_old), false);
}

// Note : activated by changes in parameters (sliders, selector...)
void cmd_send_config_old() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, send_config_old, sizeof(send_config_old), false);
}

void cmd_read_time() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, read_time, sizeof(read_time), false);
}

void cmd_sync_time() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, sync_time, sizeof(sync_time), false);
}

void cmd_Start_Charge_Default() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, start_charge_default, sizeof(start_charge_default), false);
}

void cmd_Start_Charge_Max() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, start_charge_max, sizeof(start_charge_max), false);
}

void cmd_Start_Charge_Auto() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, start_charge_auto, sizeof(start_charge_auto), false);
}

void cmd_Start_Charge_Eco() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, start_charge_eco, sizeof(start_charge_eco), false);
}

void cmd_Stop_Charging() {
  WriteCharacteristic(receive_serviceUUID, generic_command_charUUID, stop_charging, sizeof(stop_charging), false);
}

// activated by status response to <cmd_sync_time>
void cmd_write_time() {
  time_t local = local_epoch();
  uint8_t t_bytes[8] = { 0 };
  // Convert the integer into a byte array
  for (uint8_t i = 0; i < sizeof(t_bytes); ++i) {
    t_bytes[i] = (local >> (8 * i)) & 0xFF;
  }
  WriteCharacteristic(receive_serviceUUID, generic_data_charUUID, t_bytes, sizeof(t_bytes), false);
}

// activated by status response to <cmd_send_config_old>
void cmd_write_config() {
  uint8_t len = 15;  //
  if (!check_crc(GenDataBuf, len)) {
    Serial.println("Stored GenericData CRC error, abort write config");
    return;
  }

  // update config data
  for (uint8_t i = 0; i < len - 2; i++) {  // copy up to CRC
    if (i == 3) continue;
    GenDataBuf[i] = GetNewGenData(i) ;
  }

  add_crc_to_data(GenDataBuf, len);
  WriteCharacteristic(receive_serviceUUID, generic_data_charUUID, GenDataBuf, len, false);
}


//-------------------------- end of file ----------------------------------------------------------
