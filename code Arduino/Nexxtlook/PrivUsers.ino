/*
 *  Functions to manage users
 *  in private mode
 *
 *
 */

uint8_t PrivUserCurrentId = 0;  // must be 0 when no charge in progress in private mode

// !!! dimension = max elements + 1 as we count from 1 and not from 0
// User Id 0 is not used
String PrivUserNames[MAX_PRIV_USERS + 1];
String NewUname[MAX_PRIV_USERS + 1];
float PrivUserCounters[MAX_PRIV_USERS + 1];
float UserHistory[MAX_PRIV_USERS + 1][HISTORY];


/*
 *  Restore historical userdata from SPIFFS
 *  
 *  
 */
bool RestoreUserData() {
  PrivUserCurrentId = 0;

  // initialize data arrays
  for (uint8_t i = 0; i <= MAX_PRIV_USERS; i++) {
    NewUname[i] = String("");
    PrivUserNames[i] = String("");
    PrivUserCounters[i] = 0.0;
  }

  if (!SPIFFS.exists(USER_LIST_FILE)) {
    return true;  // at 1st run we don't yet have a log file
  }

  strBuf = "";
  readFile(SPIFFS, USER_LIST_FILE, strBuf);
  uint16_t count = 0;  // file read integrity check
  uint16_t start = 0;
  uint16_t stop = 0;
  for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
    stop = strBuf.indexOf(',', start);
    if (stop > 0) {
      count++;
      PrivUserNames[i] = strBuf.substring(start, stop);
      start = stop + 1;
      stop = strBuf.indexOf(';', start);
      if (stop > 0) {
        count++;
        String val = strBuf.substring(start, stop);
        PrivUserCounters[i] = val.toFloat();
        start = stop + 1;
      }
    }
  }

  if (count != 2 * MAX_PRIV_USERS) {
    Serial.print("count=");
    Serial.println(count);
    return false;  // failed to read all data
  }
  return true;  // success
}


/*
 *  restore history of user energy use
 *  from SPIFFS
 *  
 */
bool RestoreHistoricalUserData() {
  // initialize data array
  for (uint8_t i = 0; i <= MAX_PRIV_USERS; i++) {
    for (uint8_t j = 0; j < HISTORY; j++) {
      UserHistory[i][j] = 0.0;
    }
  }

  if (!SPIFFS.exists(HISTORY_FILE)) {
    return true;  // at 1st run we don't yet have a log file
  }

  strBuf = "";
  readFile(SPIFFS, HISTORY_FILE, strBuf);
  uint16_t count = 0;  // file read integrity check
  uint16_t start = 0;
  uint16_t stop = 0;
  uint16_t monthIdx = 0;
  for (uint8_t j = 0; j < HISTORY; j++) {
    stop = strBuf.indexOf(';', start);
    if (stop > 0) {
      count++;
      String val = strBuf.substring(start, stop);
      monthIdx = val.toInt();
      start = stop + 1;
    } else {
      Serial.println("History file format error");
    }

    for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
      UserHistory[i][j] = 0.0;
      stop = strBuf.indexOf(';', start);
      if (stop > 0) {
        count++;
        String val = strBuf.substring(start, stop);
        UserHistory[i][j] = monthIdx > 0 ? val.toFloat() : 0.0;
        start = stop + 1;
      } else {
        Serial.println("History file format error");
      }
    }
  }
  if (count != (MAX_PRIV_USERS + 1) * HISTORY) {
    Serial.print("count=");
    Serial.println(count);
    return false;  // failed to read all data
  }
  return true;  // success
}



/*
 *  Save user list on file system
 *  
 *
 */
void SaveUserList() {
  static char buf[48 * MAX_PRIV_USERS];
  uint16_t buflen = 0;
  for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
    buflen += sprintf(buf + buflen, "%s,%0.1f;", PrivUserNames[i], PrivUserCounters[i]);
  }
  writeFile(SPIFFS, USER_LIST_FILE, buf);
}



/*
 *  Save history of user energy use on file system
 *  
 *
 */
void SaveUserHistory() {
  static char buf[16 * MAX_PRIV_USERS * HISTORY];
  uint16_t buflen = 0;
  for (uint8_t j = 0; j < HISTORY; j++) {
    buflen += sprintf(buf + buflen, "%d;", monthIdx[j]);
    for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
      buflen += sprintf(buf + buflen, "%0.1f;", UserHistory[i][j]);
    }
  }
  writeFile(SPIFFS, HISTORY_FILE, buf);
}


/*
 *  Manage end of charging sequence for user
 *  Save energy counter in RAM and save data to SPIFFS
 *
 */
void StoreUserEnergy() {
  if (!TimeSyncValid()) return; 
  uint16_t m = (year() - 2000) * 12 + (month() - 1);  // calculate unique month reference
  uint16_t idx = m % HISTORY;                                       // history fifo index
  uint16_t idxnext = (idx + 1) % HISTORY;

  // update counters
  PrivUserCounters[PrivUserCurrentId] += GetPrevChargingEnergy();
  UserHistory[PrivUserCurrentId][idx] += GetPrevChargingEnergy();

  // reset data for next month (rolling FIFO)
  if (UserHistory[PrivUserCurrentId][idxnext] != 0.0) {
    UserHistory[PrivUserCurrentId][idxnext] = 0.0;
  }
  PrivUserCurrentId = 0;  // must be 0 when no charge in progress in private mode
}


/*
 *  Pack User list
 *  
 *
 */
void PackUserList() {
  for (uint8_t i = 1; i < MAX_PRIV_USERS; i++) {
    if (PrivUserNames[i].length() == 0) {
      for (uint8_t j = i + 1; j <= MAX_PRIV_USERS; j++) {
        if (PrivUserNames[j].length() > 0) {  // move data
          PrivUserNames[i] = PrivUserNames[j];
          PrivUserCounters[i] = PrivUserCounters[j];
          PrivUserNames[j] = String("");
          PrivUserCounters[j] = 0.0;
          NewUname[i] = PrivUserNames[i];
          for (uint8_t k = 0; k < HISTORY; k++) {
            UserHistory[i][k] = UserHistory[j][k];
            UserHistory[j][k] = 0.0;
          }
          break;
        }
      }
    }
  }
}


/*
 *  Update User list
 *  - manage addition, deletion and differences
 *
 */
void UpdateUserList() {
  bool DataChanged = false;

  for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
    if (NewUname[i].length() == 0) {
      PrivUserCounters[i] = 0.0;  // always reset counters
      for (uint8_t k = 0; k < HISTORY; k++) {
        UserHistory[i][k] = 0.0;  // always reset counters
      }
      if (PrivUserNames[i].length() != 0) {  // delete entry
        PrivUserNames[i] = String("");
        DataChanged = true;
      }
      // if both have null length, do nothing
    } else {  // new user name defined
      if (PrivUserNames[i].length() != 0) {
        if (PrivUserNames[i] != NewUname[i]) {  // update entry
          PrivUserNames[i] = NewUname[i];
          DataChanged = true;
        }
      } else {  // add entry
        PrivUserNames[i] = NewUname[i];
        PrivUserCounters[i] = 0.0;  // always reset counters
        for (uint8_t k = 0; k < HISTORY; k++) {
          UserHistory[i][k] = 0.0;  // always reset counters
        }
        DataChanged = true;
      }
    }
  }

  if (DataChanged) {  // pack list and update file
    PrivUserCurrentId = 0;  // reset if active 
    PackUserList();
    SaveUserList();
    SaveUserHistory();
  }
}


/*
 *  Helper method to return user 
 *  current id
 *
 */
uint8_t GetUserCurrentId() {
  return PrivUserCurrentId;
}


/*
 *  Helper method to set user 
 *  current id
 *
 */
void SetUserCurrentId(uint8_t val) {
  PrivUserCurrentId = val;
}


/*
 *  Helper method to return user 
 *  energy used in specified month
 *
 */
String GetUserName(uint8_t userId) {
  return PrivUserNames[userId];
}


/*
 *  Helper method to return user 
 *  energy used in specified month
 *
 */
float UserEnergyConsumed(uint8_t user, uint16_t midx) {
  return UserHistory[user][midx];
}


/*
 *  Generate User list and energy counters
 *  to html form
 *
 */
String GenUserData() {
  static char buf[128];
  String data = String("");
  float cumEnergy = 0.0;

  for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
    if (PrivUserNames[i].length() == 0) {
      break;
    }

    cumEnergy = PrivUserCounters[i];
    if (i == PrivUserCurrentId) {
      cumEnergy += GetPrevChargingEnergy();
    }

    sprintf(buf, "{ userid: %d, name: '%s', counter: '%0.2f kWh', active: %d }",
            i, PrivUserNames[i], cumEnergy, PrivUserCurrentId);
    if (i > 1) {
      data += ", ";
    }
    data += String(buf);
    buf[0] = '\0';
  }
  return data;
}


/*
 *  Print User list
 *  
 *
 */
void PrintUserList() {
  for (uint8_t i = 1; i <= MAX_PRIV_USERS; i++) {
    Serial.printf("User name: %s - counter: %f\n", PrivUserNames[i], PrivUserCounters[i]);
  }
}

/*
 *  Test historical data
 *  
 *
 */
// void GenerateTestData() {
//   uint16_t m = 297;  // 10-2024

//   cumulated_energy = 6432.0;
//   prefs.putFloat("CumEnergy", cumulated_energy);

//   for (uint8_t i = 0; i <= MAX_PRIV_USERS; i++) {
//     PrivUserNames[i] = String("");
//     PrivUserCounters[i] = 0.0;
//   }

//   PrivUserNames[1] = String("Toto");
//   PrivUserNames[2] = String("Tutu");
//   PrivUserNames[3] = String("Titi");
//   PrivUserCounters[1] = 1234.0;
//   PrivUserCounters[2] = 1235.0;
//   PrivUserCounters[3] = 1236.0;

//   SaveUserList();

//   for (uint8_t i = 0; i < HISTORY; i++) {
//     uint16_t idx = m % HISTORY;
//     monthIdx[idx] = m;
//     energy_history[idx] = m * 10.0;

//     for (uint8_t j = 0; j <= MAX_PRIV_USERS; j++) {
//       UserHistory[j][idx] = 0.0;
//     }
//     UserHistory[1][idx] = m * 5.0;
//     UserHistory[2][idx] = m * 6.0;
//     UserHistory[3][idx] = m * 7.0;
//     m--;
//   }
//   SaveEnergyHistory();
//   SaveUserHistory();
// }

//-------------------------- end of file ----------------------------------------------------------
