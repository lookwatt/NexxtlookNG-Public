/*
 *  Functions to substitue tokens
 *  in HTML page templates
 *
 *
 */

#include "webicons.h"

/*
 * called by the template processors
 * for common replacements
 * 
 *
 */
String CommonStr(const String& var) {
  if (var == "SERVERNAME") {
    return GetServerName();
  } else if (var == "FAVICON") {
    return String(favicon);
  } else if (var == "HOME_ICON") {
    return String(home_icon);
  } else if (var == "COUNTER_ICON") {
    return String(counter_icon);
  } else if (var == "DATA_ICON") {
    return String(data_icon);
  } else if (var == "PREF_ICON") {
    return String(settings_icon);
  } else if (var == "USER_ICON") {
    return String(user_icon);
  } else if (var == "INFO_ICON") {
    return String(info_icon);
  } else if (var == "BTN_OK") {
    return String(Btn_Check_icon);
  }
  return String("");
}


/*
 * template processor for home page
 * 
 * replace placeholders by variables
 *
 */
String processor_home(const String& var) {
  if (var == "CONNECTED") {
    if (connected) {  // connection to the charging station
      return String("connected");
    } else {
      return String("");
    }
  } else if (var == "CONNECTION_ALERT") {
    if (connected) {  // connection to the charging station
      return String("");
    } else {
      return String(R"===(<br><b><font color="#FF0000">No BLE connection with the charging station!</font></b>)===");
    }
  } else if (var == "BEGIN_COMMENT") {
    if (connected) {  // connection to the charging station
      return String("");
    } else {
      return String("<!--");
    }
  } else if (var == "END_COMMENT") {
    if (connected) {  // connection to the charging station
      return String("");
    } else {
      return String("-->");
    }
  } else if (var == "LAST_SEEN_TIME") {
    return tm2datetime(GetGridTs());
  } else if (var == "CAR_POWER_MODE") {
    return CarPowerMode;
  } else if (var == "CHARGING_STATUS") {
    return ChargingStatus;
  } else if (var == "DISCRIMINATOR") {
    return discriminator;
  } else if (var == "CHARGING_SECONDS") {
    return String(charging_seconds);
  } else if (var == "CHARGING_ENERGY") {
    return String(GetChargingEnergy());
  } else if (var == "CUMULATED_ENERGY") {
    return String(cumulated_energy + GetChargingEnergy());
  } else if (var == "BTN_ON_ICON") {
    return String(Btn_ON_icon);
  } else if (var == "BTN_ONB_ICON") {
    return String(Btn_ON_blue_icon);
  } else if (var == "BTN_ONG_ICON") {
    return String(Btn_ON_green_icon);
  } else if (var == "BTN_STOP_ICON") {
    return String(Btn_Cancel_red_icon);
  } else if (var == "USER_DATA") {
    return GenUserData();
  }
  return CommonStr(var);
}


/*
 * template processor for history page
 * 
 * replace placeholders by variables
 *
 */
String processor_history(const String& var) {
  String outTable = String("");
  static char line[48];
  uint16_t thisMonth = (year() - 2000) * 12 + (month() - 1);  // calculate unique month reference
  int idx = thisMonth % HISTORY;                              // history fifo index

  if (var == "UNAME") {
    if (GetUserCurrentId() == 0) {
      return String("Total");
    } else {
      return GetUserName(GetUserCurrentId());
    }
  }

  if (var == "DATA_ROWS") {
    uint8_t userId = GetUserCurrentId();
    if (TimeSyncValid()) {
      // loop over history in descending order
      for (int i = 0; i < HISTORY; i++) {
        if ((monthIdx[idx] > 0) && (monthIdx[idx] <= thisMonth)) {  // protect against spurious record
          uint16_t y = (monthIdx[idx] / 12) + 2000;
          uint16_t m = (monthIdx[idx] % 12) + 1;
          float pwr = 0.0;
          if (userId == 0) {
            pwr = energy_history[idx];
          } else {
            pwr = UserEnergyConsumed(userId, idx);
          }
          sprintf(line, "<TD>%d-%4d</TD><TD>%0.1f</TD>", m, y, pwr);
          outTable += "<TR>" + String(line) + "</TR>";
          line[0] = '\0';
        }
        idx--;
        if (idx < 0) { idx = HISTORY - 1; }
      }
    }
    return outTable;
  }

  return CommonStr(var);
}



/*
 * template processor for data page
 * 
 * replace placeholders by variables
 *
 */
String processor_data(const String& var) {
  if (var == "GRID_POWER") {
    return String(GridPower);
  } else if (var == "GRID_CONSUMED") {
    return String(grid_consumed);
  } else if (var == "GRID_INTERVAL") {
    return String(grid_interval);
  } else if (var == "PHASE_COUNT") {
    return String(phase_count);
  } else if (var == "CAR_POWER") {
    return String(CarPower);
  } else if (var == "L1_CAR_PWR") {
    return String(car_P1);
  } else if (var == "L2_CAR_PWR") {
    return String(car_P2);
  } else if (var == "L3_CAR_PWR") {
    return String(car_P3);
  } else if (var == "L1_GRID_A") {
    return String(grid_L1);
  } else if (var == "L2_GRID_A") {
    return String(grid_L2);
  } else if (var == "L3_GRID_A") {
    return String(grid_L3);
  } else if (var == "CAR_CURRENT") {
    return String(CarCurrent);
  } else if (var == "L1_CAR_A") {
    return String(car_L1);
  } else if (var == "L2_CAR_A") {
    return String(car_L2);
  } else if (var == "L3_CAR_A") {
    return String(car_L3);
  }
  return CommonStr(var);
}


/*
 * template processor for preferences page
 * 
 * replace placeholders by variables
 *
 */
String processor_pref(const String& var) {
  if (var == "SEL_ECO_PRIV") {
    if (ChargeModeStr == "Eco Private") {
      return String(R"===(checked="checked")===");
    } else {
      return String("");
    }
  } else if (var == "SEL_MAX_PRIV") {
    if (ChargeModeStr == "Max Private") {
      return String(R"===(checked="checked")===");
    } else {
      return String("");
    }
  } else if (var == "SEL_ECO_OPEN") {
    if (ChargeModeStr == "Eco Open") {
      return String(R"===(checked="checked")===");
    } else {
      return String("");
    }
  } else if (var == "SEL_MAX_OPEN") {
    if (ChargeModeStr == "Max Open") {
      return String(R"===(checked="checked")===");
    } else {
      return String("");
    }
  } else if (var == "CURRENT_CHARGE_MODE") {
    return ChargeModeStr;
  } else if (var == "Imax") {
    return String(Imax);
  } else if (var == "Imin") {
    return String(Imin);
  } else if (var == "ImaxCar") {
    return String(I_evse_max);
  } else if (var == "IminCar") {
    return String(I_evse_min);
  } else if (var == "MIN_CURRENT") {
    return String(MIN_CHARGING);
  } else if (var == "MAX_GRID_CURRENT") {
    return String(MAX_GRID_CAPACITY);
  } else if (var == "MAX_CAR_CURRENT") {
    return String(MAX_CAR_CHARGING);
    // if (Imax < MAX_CAR_CHARGING) {
    //   return String(Imax);
    // } else {
    //   return String(MAX_CAR_CHARGING);
    // }
  } else if (var == "WEEK_S") {
    return Week_Start;
  } else if (var == "WEEK_E") {
    return Week_End;
  } else if (var == "WEEKEND_S") {
    return Weekend_Start;
  } else if (var == "WEEKEND_E") {
    return Weekend_End;
  } else if (var == "SEL_NET_MONO") {
    if (ConnectionType == "Mono/Tri+N") {
      return String(R"===(checked="checked")===");
    } else {
      return String("");
    }
  } else if (var == "SEL_NET_TRI") {
    if (ConnectionType == "Tri") {
      return String(R"===(checked="checked")===");
    } else {
      return String("");
    }
  }
  return CommonStr(var);
}


/*
 * template processor for user page
 * 
 *
 */
String processor_user(const String& var) {
  String data = "";
  static char buf[48];
  if (var == "USER_TABLE") {
    for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
      data += String(R"===(<TR><TD><input type="text" )===");
      sprintf(buf, "id=\"name%02d\" name=\"name%02d\" ", i, i);
      data += String(buf) + String(R"===(pattern="[^\x22\x2c\x3b']+" )===");
      data += String("value=\"") + GetUserName(i) + String("\" ");
      //data += String(R"===(" minlength="2" maxlength="32" size="32" /></TD></TR>)===");
      data += String(R"===(minlength="2" maxlength="32" size="32" /></TD></TR>)===");
    }
    return data;
  }
  return CommonStr(var);
}


/*
 * template processor for info page
 * 
 * replace placeholders by variables
 *
 */
String processor_info(const String& var) {
  if (var == "DEFHOSTNAME") {
    return hostname;
  } else if (var == "ESPHOSTNAME") {
    return ESP32_hostname;
  } else if (var == "ESP_MAC_ADDRESS") {
    return ESP32_MAC_address;
  } else if (var == "IP_ADDRESS") {
    return WiFi.localIP().toString();
  } else if (var == "VERSION") {
    return compile_date;
  } else if (var == "MODEL_NR") {
    return Model_Number;
  } else if (var == "HW_V") {
    return Hardware_Revision;
  } else if (var == "SERIAL_NR") {
    return Serial_Number;
  } else if (var == "FW_V") {
    return Firmware_Revision;
  } else if (var == "CONNECTION_TYPE") {
    return ConnectionType;
  } else if (var == "I_PEAK") {
    return String(Ipeak);
  } else if (var == "CHARGING_PHASES") {
    return String(ChargingPhases);
  } else if (var == "WEEK_SCHEMA") {
    return Week_Start + String(" - ") + Week_End;
  } else if (var == "WEEKEND_SCHEMA") {
    return Weekend_Start + String(" - ") + Weekend_End;
  } else if (var == "LAST_SEEN_TIME") {
    return tm2datetime(GetGridTs());
  }
  return CommonStr(var);
}


/*
 * template processor for configuration page
 * 
 * replace placeholders by variables
 *
 */
String processor_config(const String& var) {
  int SNchgCount = prefs.getInt("SN_count", 0);
  if (var == "PNSN_EDIT") {
    if (SNchgCount == 0) {
      return String("disabled");
    } else {
      return String("");
    }
  } else if (var == "PN0") {
    return ModelNr0;
  } else if (var == "PN1") {
    return ModelNr1;
  } else if (var == "SN0") {
    return SerialNr0;
  } else if (var == "SN1") {
    return SerialNr1;
  } else if (var == "SN2") {
    return SerialNr2;
  } else if (var == "HOSTNAME") {
    return hostname;
  } else if (var == "ALTHOSTNAME") {
    return ESP32_hostname;
  } else if (var == "SSID") {
    return ssid;
  } else if (var == "WIFIPASS") {
    return wifiPwd;
  } else if (var == "USER") {
    return username;
  } else if (var == "USERPASS") {
    return userPwd;
  } else if (var == "IPMODE") {
    if (IPmode) {
      return String("checked");
    } else {
      return String("");
    }
  } else if (var == "IPADDRESS") {
    return IPaddr;
  } else if (var == "GWADDRESS") {
    return GWaddr;
  } else if (var == "NETMASK") {
    return Subnet;
  }
  return CommonStr(var);
}


/*
 * template processor for reboot page
 * 
 * replace placeholders by variables
 *
 */
String processor_reboot(const String& var) {
  if (var == "STATUS") {
    if ((reboot_counter > 0) && !connected) {
      String msg = "<b>attempting to connect to charging station...</b><br>";
      msg += String(R"===(<p style="text-align: left;">countdown )===");
      msg += String(reboot_counter) + String("</p><br>");
      return msg;
    } else if (connected) {
      return String(R"===(<b><font color="#00f900">connected to charging station!</font></b>)===");
    } else {
      return String(R"===(<b><font color="#FF0000">failed to connect to charging station!</font></b>)===");
    }
  } else if (var == "BEGIN_COMMENT") {
    if ((reboot_counter <= 0) && !connected) {
      return String("");
    } else {
      return String("<!--");
    }
  } else if (var == "END_COMMENT") {
    if ((reboot_counter <= 0) && !connected) {
      return String("");
    } else {
      return String("-->");
    }
  } else if (var == "REBOOT_MSG") {
    if (reboot_counter > 0) {
      return String("");
    } else {
      return String("<b>will reboot shortly...</b><br>");
    }
  }
  return CommonStr(var);
}


//-------------------------- end of file ----------------------------------------------------------
