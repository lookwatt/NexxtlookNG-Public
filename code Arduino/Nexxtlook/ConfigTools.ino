/*
 *  Functions to manage update of parameters 
 *  and to configure application settings
 *
 *
 */

// Preferences
Preferences prefs;

// configuration state variables
String compile_date = "";
String locale = "";
String ModelNr0 = _PN0;
String ModelNr1 = _PN1;
String SerialNr0 = _SN0;
String SerialNr1 = _SN1;
String SerialNr2 = _SN2;
String hostname = HOSTNAME;
String ssid = SSID;
String wifiPwd = WIFIPASSWD;
char username[32] = { 0 };
char userPwd[32] = { 0 };
bool IPmode = false;
String IPaddr = IP_ADDRESS;
String GWaddr = GW_ADDRESS;
String Subnet = SUBNET_MASK;
String MQTTbroker = MQTT_BROKER_ADDRESS;
int MQTTport = MQTT_BROKER_PORT;



/*
 *  Helper method to return 
 *  PIN code
 *
 */
uint32_t GetPINcode() {
  return calc_default_pin(ModelNr0, ModelNr1, SerialNr0, SerialNr1);
}




/*
 *  Read state of BOOT button 
 *  to force entering in 
 *  WiFi Access Point (AP) mode
 *
 */
void forceAPmode() {
  int buttonState = 0;
  pinMode(BUTTON_PIN, INPUT);
  int i = 200;
  while ((!APmode) && (--i > 0)) {
    delay(100);
    if (i % 5 == 0) { Serial.print("+"); }
    buttonState = digitalRead(BUTTON_PIN);
    if (buttonState == 0) {
      APmode = true;
    }
  }
  Serial.println("");
}


/*
 *  Get parameter string from Serial interface
 *
 *
 */
String GetParamFromSerial(bool update) {
  String InStr = "";
  // purge any character in input buffer
  while (Serial.available()) {
    char inChar = (char)Serial.read();
  }

  Serial.setTimeout(3000);
  int16_t loop_count = 6;
  while (loop_count > 0) {
    if (WebConfig) return ("");  // abort if config received by web interface
    Serial.println("config?");
    String inbuf = Serial.readStringUntil('\n');
    int start = inbuf.indexOf('{');
    int end = inbuf.indexOf('}');

    if ((start >= 0) && (end > 0)) {
      if (end < inbuf.length()) {  // clean trailing chars
        inbuf.remove(end + 1);
      }
      if (start > 0) {  // clean preceding chars
        InStr = inbuf.substring(start);
      } else {
        InStr = inbuf;
      }
      return (InStr);
    } else {
      InStr = "";  // reset string if incomplete (likely a timeout)
    }
    if (update) loop_count--;  // infinite loop if no recorded parameters
  }
  return ("");  // no valid string received before timeout
}


/*
 *  Check coherence of received
 *  PN/SN
 *
 */
bool Validate_SN_String(String param) {
  bool success = true;
  String val = "";
  String json = jsonRemoveWhiteSpace(param);
  val = jsonExtract(json, "PN0");
  if (val.length() == 0) success = false;
  val = jsonExtract(json, "PN1");
  if (val.length() == 0) success = false;
  val = jsonExtract(json, "SN0");
  if (val.length() == 0) success = false;
  val = jsonExtract(json, "SN1");
  if (val.length() == 0) success = false;
  val = jsonExtract(json, "SN2");
  if (val.length() == 0) success = false;
  return success;
}


/*
 *  Check coherence of received
 *  WiFi credentials
 *
 */
bool Validate_WiFi_ParamString(String param) {
  bool success = true;
  String val = "";
  String json = jsonRemoveWhiteSpace(param);

  val = jsonExtract(json, "ssid");
  if (val.length() == 0) success = false;
  val = jsonExtract(json, "wifi_pass");
  if (val.length() == 0) success = false;
  return success;
}


/*
 *  Extract parameters from JSON string
 *
 *
 */
void JSON2var(String param) {
  String json = jsonRemoveWhiteSpace(param);
  ModelNr0 = jsonExtract(json, "PN0");
  ModelNr1 = jsonExtract(json, "PN1");
  SerialNr0 = jsonExtract(json, "SN0");
  SerialNr1 = jsonExtract(json, "SN1");
  SerialNr2 = jsonExtract(json, "SN2");
  locale = jsonExtract(json, "locale");
  hostname = jsonExtract(json, "hostname");
  ssid = jsonExtract(json, "ssid");
  wifiPwd = jsonExtract(json, "wifi_pass");
  IPmode = (jsonExtract(json, "IPmode").toInt() == 1 ? true : false);
  IPaddr = jsonExtract(json, "IPaddr");
  GWaddr = jsonExtract(json, "GWaddr");
  Subnet = jsonExtract(json, "Subnet");
#ifdef MQTT
  MQTTbroker = jsonExtract(json, "MQTTbroker");
  MQTTport = jsonExtract(json, "MQTTport").toInt();
  if (MQTTport == 0) MQTTport = MQTT_BROKER_PORT;
#endif 

  // convert to char array
  String s;
  s = jsonExtract(json, "username");
  if (s.length() < sizeof(username)) {  // protect against overflow
    s.toCharArray(username, sizeof(username));
  } else {
    username[0] = '\0';
  }
  s = jsonExtract(json, "admin_pass");
  if (s.length() < sizeof(userPwd)) {  // protect against overflow
    s.toCharArray(userPwd, sizeof(userPwd));
  } else {
    userPwd[0] = '\0';
  }

  // set default
  if (hostname.length() == 0) {
    hostname = HOSTNAME; }
}



/*
 *  Save configuration to Preferences in NVS
 *
 *
 */
void SaveConfig() {
  int SNchgCount = prefs.getInt("SN_count", 0);

  prefs.putString("locale", locale);
  prefs.putString("HOSTNAME", hostname);
  prefs.putString("SSID", ssid);
  prefs.putString("WiFiPwd", wifiPwd);
  prefs.putString("USERNAME", username);
  prefs.putString("USERPWD", userPwd);
  prefs.putBool("IPmode", IPmode);
  prefs.putString("IPaddr", IPaddr);
  prefs.putString("GWaddr", GWaddr);
  prefs.putString("SUBNET", Subnet);
#ifdef MQTT
  prefs.putString("MQTTbroker", MQTTbroker);
  prefs.putInt("MQTTport", MQTTport);
#endif

  if (SNchgCount > 0) {
    SNchgCount--;
    prefs.putInt("SN_count", SNchgCount);
    prefs.putString("PN0", ModelNr0);
    prefs.putString("PN1", ModelNr1);
    prefs.putString("SN0", SerialNr0);
    prefs.putString("SN1", SerialNr1);
    prefs.putString("SN2", SerialNr2);
    Serial.printf("remaining SN change %d\n", SNchgCount);
  }
}


/*
 *  Retrieve configuration from Preferences in NVS
 *
 *
 */
void LoadConfig() {
  // unsigned int counter = prefs.getUInt("counter", 0);
  locale = prefs.getString("locale", String("en"));
  ModelNr0 = prefs.getString("PN0", String(_PN0));
  ModelNr1 = prefs.getString("PN1", String(_PN1));
  SerialNr0 = prefs.getString("SN0", String(_SN0));
  SerialNr1 = prefs.getString("SN1", String(_SN1));
  SerialNr2 = prefs.getString("SN2", String(_SN2));
  hostname = prefs.getString("HOSTNAME", String(HOSTNAME));
  ssid = prefs.getString("SSID", String(""));
  wifiPwd = prefs.getString("WiFiPwd", String(""));
  prefs.getString("USERNAME", username, sizeof(username));
  prefs.getString("USERPWD", userPwd, sizeof(userPwd));
  IPmode = prefs.getBool("IPmode", false);
  IPaddr = prefs.getString("IPaddr", String(IP_ADDRESS));
  GWaddr = prefs.getString("GWaddr", String(GW_ADDRESS));
  Subnet = prefs.getString("SUBNET", String(SUBNET_MASK));

#ifdef MQTT
  MQTTbroker = prefs.getString("MQTTbroker", String(MQTT_BROKER_ADDRESS));
  MQTTport = prefs.getInt("MQTTport", MQTT_BROKER_PORT);
#endif
}


/*
 *  Generate key from integer parameter
 *  and secret value
 *
 *
 */
uint16_t GenKey(uint64_t val, uint8_t len1, String secret) {
  uint8_t buf[24] = { 0 };
  uint8_t len2 = 8;  // 2nd block length

  for (uint8_t i = 0; i < len1; i++) {
    buf[i] = (val >> (8 * i)) & 0x00FF;
  }
  uint8_t spos = 0;
  for (uint8_t i = len1; i < len1 + len2; i++) {
    uint8_t pos = secret.indexOf('-', spos);
    String val = secret.substring(spos, pos);
    buf[i] = val.toInt();
    spos = pos + 1;
  }
  uint8_t len3 = len1 + len2 + 2;
  add_crc_to_data(buf, len3);
  uint16_t key = buf[len3 - 1] & 0x00FF;
  key <<= 8;
  key = (buf[len3 - 2] & 0x00FF) | key;
  return key;
}


/*
 *  Initialize preferences in NVS
 *
 */
void InitNVS() {
  prefs.begin("app-prefs", false);         // open NVS namespace in RW mode
  size_t whatsLeft = prefs.freeEntries();  // this method works regardless of the mode in which the namespace is opened.
  Serial.print("NVS namespace table available entries : ");
  Serial.println(whatsLeft);
}


/*
 *  
 *  check if new firmware
 *  lock fw to hw
 *
 */
void CheckFw() {
  // check if new uploaded software to allow defining new parameters
  compile_date = String(F(__DATE__)) + String(" ") + String(F(__TIME__));
  compile_date.replace(" ", "-");
  compile_date.replace("--", "-");
  compile_date.setCharAt(compile_date.lastIndexOf('-'), ' ');
  String prev_compile_date = prefs.getString("fw_ts", String(""));

  if (!compile_date.equals(prev_compile_date)) {
#ifndef DEV_MODE
    prefs.clear();  // Remove all preferences under the opened namespace
    Serial.println("New firmware, preferences cleared");
#endif
    prefs.putString("fw_ts", compile_date);
    prefs.putInt("SN_count", MAX_SN_COUNT);
  }

  // check if firmware is running on the identified hw platform
  uint64_t chipid = ESP.getEfuseMac();
  uint16_t Key1 = prefs.getUShort("Key1", 0);
  bool lockedESP = (Key1 != 0) ? true : false;
  if (lockedESP) {
    uint16_t LockKey = GenKey(chipid, 6, SECRET);
    if (LockKey != Key1) {
      while (1) {  // firmware loaded to another device --- infinite loop
        Serial.print("*");
        delay(60000);
      }
    }
  } else {  // acquire secret string to lock firmware to module
    String msg = GetParamFromSerial(false);
    String json = jsonRemoveWhiteSpace(msg);
    String secret = jsonExtract(json, "key");
    uint16_t RxKey = GenKey(chipid, 6, secret);
    prefs.putUShort("Key1", RxKey);
    Serial.println("Firmware locked to hw");
    APmode = true;  // enter immediately in APmode to get user defined parameters
  }
}


/*
 *  Application parameters setup
 *
 *
 */
void Param_setup() {
  bool newValidConfig = false;
  bool update = false;  // Handle parameter change
  String RxParam;
  WebConfig = false;  // set to true at web form validation

  LoadConfig();  // load configuration from NVS
  int SNchgCount = prefs.getInt("SN_count", 0);

  // check if a parameter set is already defined
  update = ((SerialNr0.length() > 0) && (SerialNr1.length() > 0) && (ssid.length() > 0)) ? true : false;
  if (!update) { APmode = true; }

#ifndef DEV_MODE
  forceAPmode();  // test button to force AP mode
#endif

  if (APmode) {
    WiFi_AP_setup();
  }

  while (!newValidConfig && !WebConfig) {
    RxParam = GetParamFromSerial(update);
    if (RxParam.length() > 2) {
      Serial.print("Param received ");
      Serial.println(RxParam);
      newValidConfig = Validate_WiFi_ParamString(RxParam);
      if (newValidConfig && (SNchgCount > 0)) {  // do not validate if update is not allowed
        newValidConfig = Validate_SN_String(RxParam);
      }
    }
    if (!newValidConfig && update && !APmode) break;  // keep current parameters
  }

  if (newValidConfig || WebConfig) {
    if (!WebConfig) JSON2var(RxParam);
    SaveConfig();
    // uint64_t PIN = calc_default_pin(ModelNr0, ModelNr1, SerialNr0, SerialNr1);
    // uint16_t Key2 = GenKey(PIN, 4, SECRET);
    // prefs.putUShort("Key2", Key2);
  }
  LoadConfig();  // security feature to guarantee data coherence
  Serial.println("config loaded");
}


/*
 *  Dump configuration data
 *
 *
 */
void DumpConfigData() {
  Serial.print("locale: ");
  Serial.println(locale);
  Serial.print("PN: ");
  Serial.print(ModelNr0);
  Serial.print("-");
  Serial.println(ModelNr1);
  Serial.print("SN: ");
  Serial.print(SerialNr0);
  Serial.print("-");
  Serial.print(SerialNr1);
  Serial.print("-");
  Serial.println(SerialNr2);
  Serial.print("Hostname: ");
  Serial.println(hostname);
  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("WiFi pwd: ");
  Serial.println(wifiPwd);
  Serial.print("username: ");
  Serial.println(username);
  Serial.print("userPwd: ");
  Serial.println(userPwd);
  Serial.print("IPmode: ");
  Serial.println(IPmode);
  Serial.print("IPaddr: ");
  Serial.println(IPaddr);
  Serial.print("GWaddr: ");
  Serial.println(GWaddr);
  Serial.print("Subnet: ");
  Serial.println(Subnet);
}

//-------------------------- end of file ----------------------------------------------------------
